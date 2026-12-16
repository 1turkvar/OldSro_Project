// Extra records arrive before the ordinary profile sync acknowledgement.
// Existing rows always win over local files, including deleted area slots.
void CNIFMacroWnd::ImportSettings()
{
    using namespace SroMacro;
    if(!dbSettings.present[MapSettings])
    {
        HuntProfileV5 p;
        EncodePreferences(m_preferences,&p);
        SubmitSetting(MapSettings,&p,sizeof(p),true);
    }
    if(!dbSettings.present[FilterSettings] && CurrentFilterOwner())
        SubmitSetting(FilterSettings,&filterSettings,sizeof(filterSettings),true);
    wchar_t path[MAX_PATH];
    if(!m_huntOwnerName.empty() && MacroProfilePath(path,_countof(path),false,L"MacroHunt.ini"))
        for(int slot=0;slot<HUNT_AREA_LIMIT;++slot)
        {
            NamedHuntArea area;
            if(!dbSettings.present[FirstArea+slot] &&
               HuntAreaLibrary::Read(path,m_huntOwnerName.c_str(),slot,area)==HuntAreaLibrary::VALID)
                SubmitSetting(BYTE(FirstArea+slot),&area,sizeof(area),true);
        }
    RefreshAreaList(-1);
}

void CNIFMacroWnd::ReceiveSetting(BYTE op,BYTE key,bool ok,CMsgStreamBuffer& msg)
{
    using namespace SroMacro;
    dbSettings.busy[key]=false;
    if(!ok)
    {
        g_pCGInterface->ShowSystemMessageByType(4,L"Macro settings could not be saved.");
        return;
    }
    dbSettings.present[key]=true;
    int n=msg.m_nWritten-msg.m_nRead;
    if(key==MapSettings && n==sizeof(HuntProfileV5))
    {
        HuntProfileV5 p;
        msg.ReadBytes(&p,sizeof(p));
        HuntPolygon shape={0};
        DWORD* d=p.map.options;
        if(!p.map.ReadArea(shape) || !p.rules.Valid() || p.pickup<1 || p.pickup>5 ||
           d[0]>=CICMonster::FILTER_COUNT || d[1]>=SEARCH_COUNT || d[2]>MAX_RANGE_TENS ||
           d[3]>=0x8000 || d[4]>=192000 || d[5]>=192000 || (!d[3] && (d[4] || d[5]))) return;
        m_preferences.rules=p.rules;
        m_preferences.pickup=p.pickup;
        m_preferences.polygon=shape;
        m_preferences.usePolygon=p.map.enabled!=0;
        m_preferences.filter=d[0];m_preferences.search=d[1];m_preferences.chase=d[2];
        m_preferences.point.region=(WORD)d[3];
        m_preferences.point.x=d[4]/100.0f;
        m_preferences.point.z=d[5]/100.0f;
        if(m_synced) ApplyHuntSettings();
    }
    else if(key==FilterSettings && n==sizeof(PetFilter::Settings) && CurrentFilterOwner())
    {
        PetFilter::Settings data;
        msg.ReadBytes(&data,sizeof(data));
        if(!data.Valid()) return;
        filterSettings=data;
        PetFilter::Install(filterOwner,data);
        RefreshFilterSwitch();
        CNIFPetFilterWnd* wnd=GetFilterWindow();
        if(wnd && wnd->IsVisible()) wnd->UpdateSwitch();
    }
    else if(key>=FirstArea && key<EndArea && (!n || n==sizeof(NamedHuntArea)))
    {
        NamedHuntArea area;
        ZeroMemory(&area,sizeof(area));
        if(n)
        {
            msg.ReadBytes(&area,sizeof(area));
            HuntPolygon shape;
            if(!area.Decode(shape) || (area.hasProfile && !area.ValidProfile())) return;
        }
        int slot=key-FirstArea;
        dbSettings.area[slot]=area;
        if(m_synced) RefreshAreaList(n?slot:-1);
        if(op==StoreSetting)
        {
            if(m_areaName) m_areaName->SetText(area.name);
            SetMacroStatus(PAGE_HUNTING,n?L"Alan kaydedildi.":L"Alan silindi.");
        }
    }
}
