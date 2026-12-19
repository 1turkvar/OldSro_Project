// Included by CIFCommunity.cpp. All page windows belong to the classic frame.
// The NIF controllers still own network state and send actions.
namespace
{
    CIFWnd* OldControl(CIFWnd* p,int id){return p->m_resource.FindValueByKey(id,true);}
    void OldShow(CIFWnd* p,int first,int last,bool show)
    {
        for(int i=first;i<=last;++i)
        {
            CIFWnd* c=OldControl(p,i);
            if(c)c->SetVisible(show);
        }
    }
    void OldLabel(CIFWnd* p,int id,const wchar_t* text)
    {
        CIFWnd* c=OldControl(p,id);
        if(c)c->SetText(text);
    }
    void OldNumber(CIFWnd* p,int id,unsigned long value)
    {
        wchar_t text[32];swprintf_s(text,32,L"%lu",value);
        OldLabel(p,id,text);
    }
    void OldEnable(CIFWnd* p,int id,bool enabled)
    {
        CIFWnd* c=OldControl(p,id);
        if(!c || !c->IsKindOf(&g_CIFButtonRuntimeClass))return;
        if(static_cast<CIFButton*>(c)->IsEnabled()==enabled)return;
        c->CGWnd::SetEnabled(enabled);
        static_cast<CIFButton*>(c)->SetEnabled(enabled);
    }
    bool OldLayout(CIFWnd* p,const char* path,const char** sections)
    {
        p->m_resource.SetResourceNameAndHash(path);
        CIRMGroup* group=p->m_resource.m_pGroup;
        if(!group)return false;
        size_t needed=0;
        for(int i=0;sections[i];++i)
        {
            CIRMGroup::iterator it=group->find(LString(sections[i]));
            if(it==group->end() || !it->second)return false;
            needed+=it->second->size();
            for(CIRMResourceList::iterator j=it->second->begin();j!=it->second->end();++j)
            {
                if(!*j)return false;
                SGWndRuntimeClass* type=g_RuntimeClassRegistry.FindClass((*j)->m_strClassName);
                if(!type || !SGWndRuntimeClass::IsDerivedFrom(type,&g_CIFWndRuntimeClass))return false;
            }
        }
        if(CGWnd::s_windowMap.size()+needed>CGWnd::MAX_WINDOWS)return false;
        for(int i=0;sections[i];++i)
            if(!p->m_resource.CreateControlsFromLayout(LString(sections[i]),p))return false;
        return true;
    }
    // Decorative controls never intercept the click belonging to the row.
    bool OldSlot(CIFButton* row,const char* layout,int first)
    {
        const char* sections[]={"Create",NULL};
        if(!OldLayout(row,layout,sections))return false;
        for(int id=first;id<first+3;++id)
        {
            CIFWnd* field=OldControl(row,id);
            if(!field || !field->IsKindOf(&g_CIFStaticRuntimeClass))return false;
            field->CGWnd::SetEnabled(0);
        }
        return true;
    }
    void OldBar(CIFBarWnd* bar,bool selected)
    {
        if(!bar)return;
        const char* left=selected?"interface\\ifcommon\\com_bar01select_left.ddj":"interface\\ifcommon\\com_bar01_left.ddj";
        if(bar->m_astrPartName[0]!=left)
            bar->SetPrimaryTextureName(LString(selected?"interface\\ifcommon\\com_bar01select_":"interface\\ifcommon\\com_bar01_"),0,0);
    }
    void OldIcon(CIFWnd* row,int id,const LString& path)
    {
        CIFWnd* icon=OldControl(row,id);
        icon->SetVisible(!path.empty());
        if(!path.empty() && icon->m_primaryTextureName!=path)
            icon->SetPrimaryTextureName(path,0,0);
    }
    void OldCell(CIFWnd* row,int id,const wchar_t* value,bool selected)
    {
        CIFWnd* field=OldControl(row,id);
        field->m_fontTexture.SetAllColorSlots(selected?0xFFFFD777:0xFFFFFFFF);
        field->SetText(value);
    }
    bool OldContribution(CIFWnd* row)
    {
        // Column edges follow ifguildwar.txt headers 60, 61 and 62.
        const int edges[]={0,175,229,403};
        for(int i=0;i<3;++i)
        {
            RECT rc={edges[i],4,edges[i+1]-edges[i],16};
            CIFWnd* cell=static_cast<CIFWnd*>(CGWnd::CreateWnd(row,&g_CIFStaticRuntimeClass,&rc,10+i,0));
            if(!cell)return false;
            cell->CGWnd::SetEnabled(0);
            cell->SetFontHandle(g_pMainFrame->GetFontHandle(0));
            cell->SetLayoutValue1(1);
            cell->SetLayoutValue2(0);
            row->m_resource.m_interfacemap[10+i]=cell;
        }
        return true;
    }
    bool OldRows(CIFWnd* p,int id,int x,int y,int width,int count,int arrows,const char* layout=NULL,int first=10)
    {
        // A bar owns one label. Reserve room before creating the complete list.
        const int perRow=layout?6:id==1210?4:1;
        if(CGWnd::s_windowMap.size()+count*perRow+2>CGWnd::MAX_WINDOWS)return false;
        for(int i=0;i<count;++i)
        {
            if(layout)
            {
                RECT rc={x,y+i*23,width,24};
                CIFBarWnd* bar=static_cast<CIFBarWnd*>(CGWnd::CreateWnd(p,&g_CIFBarWndRuntimeClass,&rc,1250+i,0));
                if(!bar)return false;
                bar->CGWnd::SetEnabled(0);
                OldBar(bar,false);
            }
            CIFButton* b=GuildButton(p,id+i,x,y+i*23,width,22,L"");
            if(!b)return false;
            if(layout)
            {
                if(!OldSlot(b,layout,first))return false;
                if(first==9)OldControl(b,9)->SetPrimaryTextureName(LString(),0,0);
            }
            if(id==1210 && !OldContribution(b))return false;
            b->m_dwBackColor=0;
        }
        return GuildButton(p,arrows,x+width,y,16,20,L"^") &&
               GuildButton(p,arrows+1,x+width,y+count*23-21,16,20,L"v");
    }
    bool GuildSubTab(CIFWnd* parent,int id,int x,const wchar_t* key)
    {
        RECT rect={x,5,76,28};
        CIFSelectableArea* tab=static_cast<CIFSelectableArea*>(
            CGWnd::CreateWnd(parent,&g_CIFSelectableAreaRuntimeClass,&rect,id,0));
        if(!tab)return false;
        tab->SetFontHandle(g_pMainFrame->GetFontHandle(0));
        tab->SetLayoutValue1(1);
        tab->SetLayoutValue2(0);
        tab->SetStateTextures(LString("interface\\guild\\gil_subj_tab_on.ddj"),
                              LString("interface\\guild\\gil_subj_tab_off.ddj"),LString());
        tab->SetText(g_TextStringManager.GetText(key)->c_str());
        tab->SetSelected(id!=1231);
        return true;
    }
    bool OldSubTab(CIFWnd* p,int id,int x,int y,int w,const wchar_t* key)
    {
        CIFButton* b=GuildButton(p,id,x,y,w,21,g_TextStringManager.GetText(key)->c_str());
        if(!b)return false;
        b->SetPrimaryTextureName(LString("interface\\ifcommon\\com_button.ddj"),0,0);
        b->SetExtent(w,21);
        return true;
    }
    CNIFFriendWnd* OldFriends(){return static_cast<CNIFFriendWnd*>(g_pCGInterface->FindWnd177Child646());}
    CNIFLetter* OldLetters(){return static_cast<CNIFLetter*>(g_pCGInterface->FindWnd177Child700());}
    CNIFBlockWnd* OldBlocks(CNIFGuildWnd* o)
    {
        return o->m_pCommunityView ? static_cast<CNIFBlockWnd*>(o->m_pCommunityView->FindChildById(59)) : NULL;
    }
    void OldModal(DWORD id)
    {
        CGWnd* box=id ? g_pCGInterface->GetSimpleMsgBox(id) : NULL;
        if(box)box->AddToTopLevelList();
    }
}

#include "OldGuildDialogs.inl"

bool ClassicPages::Build(CIFWnd* p,int tab)
{
    const char* ally[]={"Create","AllianceInfo","GuildDetail","AllianceList","CommandButton",NULL};
    const char* enemy[]={"Create","GuildDetail","HostileList","CommandButton",NULL};
    const char* war[]={"Create","HostileGuildList","Contribution","WarStateInfo",NULL};
    const char* social[]={"Create",tab==3?"FriendList":tab==4?"WhisperBlockingList":"LetterList","CommandButton",NULL};
    if(tab==1 || tab==2)
    {
        // Both BR80 headers use the same tile. The relations file also contains
        // two legacy factories which are replaced by the controller-backed panes.
        const char* header[]={"Create",NULL};
        if(!OldLayout(p,"resinfo\\ifwarstate.txt",header))return false;
        RECT rc={6,29,440,285};
        if(tab==2)
        {
            CIFWnd* pane=static_cast<CIFWnd*>(CGWnd::CreateWnd(p,&g_CIFWndRuntimeClass,&rc,9,1000));
            if(!pane || !OldLayout(pane,"resinfo\\ifguildwar.txt",war))return false;
            OldShow(pane,41,46,true);OldShow(pane,70,72,true);
            OldShow(pane,50,50,false);OldShow(pane,80,80,false);
            return GuildSubTab(p,1232,8,L"UIIT_CTL_WARSIT_GUILDWAR") &&
                   OldRows(pane,1200,11,33,144,OldGuild::VisibleRows(2),1220) && OldRows(pane,1210,11,204,403,3,1222);
        }
        for(int i=0;i<2;++i)
        {
            CIFWnd* pane=static_cast<CIFWnd*>(CGWnd::CreateWnd(p,&g_CIFWndRuntimeClass,&rc,9+i,1000));
            if(!pane || !OldLayout(pane,i?"resinfo\\ifhostileguild.txt":"resinfo\\ifallianceguild.txt",i?enemy:ally))return false;
            OldShow(pane,i?32:62,i?32:62,false);
            if(!OldRows(pane,1200,236,35,176,OldGuild::VisibleRows(1),1220,
                i?"resinfo\\ifhostileguildslot.txt":"resinfo\\ifallianceguildslot.txt"))return false;
            relations[i]=pane;
        }
        return GuildSubTab(p,1230,12,L"UIIT_STT_GUILD_RESPECT_ALLY") &&
               GuildSubTab(p,1231,88,L"UIIT_STT_GUILD_RESPECT_WAR");
    }
    const char* path=tab==3?"resinfo\\iffriend.txt":tab==4?"resinfo\\ifwhisperblocking.txt":"resinfo\\ifletter.txt";
    if(!OldLayout(p,path,social))return false;
    OldShow(p,30,30,false);
    if(tab==4)
    {
        OldShow(p,50,60,false);OldShow(p,21,22,false);
        if(!OldSubTab(p,1230,17,21,155,L"UIIT_STT_CHATING_SHUT_SAVE_SERVER") ||
           !OldSubTab(p,1231,173,21,155,L"UIIT_STT_CHATING_SHUT_SAVE_PC"))return false;
    }
    const char* slot=tab==3?"resinfo\\iffriendslot.txt":tab==4?"resinfo\\ifwhisperblockingslot.txt":"resinfo\\ifletterslot.txt";
    return OldRows(p,1200,17,43,312,OldGuild::VisibleRows(tab),1220,slot,tab==5?9:10);
}

bool ClassicPages::Show(CIFWnd* guild,int tab,CNIFGuildWnd* owner)
{
    int id=OldGuild::PageId(tab);
    if(!owner || !guild || id<0 || !g_pCGInterface || !g_pLocalPlayer)return false;
    CIFWnd* frame=static_cast<CIFWnd*>(guild->GetParent());
    pages[0]=guild;
    if((tab==3 && !OldFriends()) || (tab==4 && !OldBlocks(owner)) || (tab==5 && !OldLetters()))return false;
    if(!pages[tab])
    {
        if(frame->m_resource.FindValueByKey(id,false))return false;
        RECT rc={13,61,451,320};
        CIFWnd* p=static_cast<CIFWnd*>(CGWnd::CreateWnd(frame,&g_CIFWndRuntimeClass,&rc,id,1000));
        if(!p)return false;
        p->SetVisible(0);
        if(!Build(p,tab))
        {
            if(tab==1)relations[0]=relations[1]=NULL;
            CGWnd::DestroyWnd(p);
            return false;
        }
        frame->m_resource.m_interfacemap[id]=pages[tab]=p;
    }
    active=tab;
    offset=contribution=mode=0;
    mailSelected=false;
    for(int i=0;i<6;++i)
    {
        if(pages[i])pages[i]->SetVisible(tab==i);
        CIFSelectableArea* area=static_cast<CIFSelectableArea*>(frame->GetChildById(800+i));
        if(area)area->SetSelected(i==tab);
    }
    body=pages[tab];
    if(!tab){static_cast<CIFGuild*>(guild)->Refresh(owner);return true;}
    if(tab==1)
    {
        for(int i=0;i<2;++i)
        {
            relations[i]->SetVisible(i==sub);
            static_cast<CIFSelectableArea*>(pages[1]->GetChildById(1230+i))->SetSelected(i==sub);
        }
        body=relations[sub];
    }
    if(tab==2)body=static_cast<CIFWnd*>(body->GetChildById(9));
    if(tab==3)OldFriends()->RebuildFriendList();
    if(tab==5)
    {
        CNIFLetter* l=OldLetters();
        if(!g_charDependentData.AreStoredEntriesLoaded())g_InterfaceNetSender.SendLetterListRequest();
        if(g_pCGInterface->GetWindow55())g_pCGInterface->ToggleLetterAlarmIcon(0);
        l->UpdateGuildLetterButtons();l->SetComposeMode(0);l->RebuildLetterList();
    }
    Update(owner);
    return true;
}

void ClassicPages::Update(CNIFGuildWnd* owner)
{
    if(!owner || !body || !active || !g_pCGInterface || !g_pLocalPlayer)return;
    refreshAt=GetTickCount()+350;
    CNIFAllianceGuild* a=active==1 && !sub?owner->GetAllianceGuildWnd():NULL;
    CNIFHostileGuild* h=active==1 && sub?owner->GetHostileGuildWnd():NULL;
    CNIFGuildWar* w=active==2?owner->GetGuildWarWnd():NULL;
    if((active==1 && !a && !h) || (active==2 && !w))return;
    CNIFFriendWnd* f=active==3?OldFriends():NULL;
    CNIFBlockWnd* b=active==4?OldBlocks(owner):NULL;
    CNIFLetter* l=active==5?OldLetters():NULL;
    if((active==3 && !f) || (active==4 && !b) || (active==5 && !l))return;
    int count=0,rows=OldGuild::VisibleRows(active);
    if(active==1)
    {
        if(!sub)
        {
            count=(int)a->m_vecSortedGuildIds.size();
            SAllianceGuild* leader=g_charDependentData.FindAllianceMasterGuild();
            SAllianceGuild* selected=g_charDependentData.FindAllianceGuild(a->m_dwSelectedGuildId);
            OldShow(body,21,29,leader!=NULL);OldShow(body,30,30,!leader);
            if(leader)
            {
                OldLabel(body,26,leader->strName.c_str());OldLabel(body,28,leader->strMasterName.c_str());
                OldNumber(body,29,count);
            }
            OldShow(body,42,51,selected!=NULL);OldShow(body,52,52,!selected);
            if(selected)
            {
                OldLabel(body,47,selected->strName.c_str());OldNumber(body,48,selected->byLevel);
                OldLabel(body,50,selected->strMasterName.c_str());OldNumber(body,51,selected->byMemberCount);
            }
            a->UpdateActionButtons();
            OldEnable(body,81,a->m_pInvite->IsEnabled());OldEnable(body,82,a->m_pLeave->IsEnabled());
            OldEnable(body,83,selected && selected->dwGuildId!=OldGuild::Local().guild && a->m_pExpel->IsEnabled());
        }
        else
        {
            count=(int)h->m_vecSortedWarIds.size();
            SHostileGuildInfo* selected=g_charDependentData.FindHostileGuild(h->m_dwSelectedWarId);
            OldShow(body,12,21,selected!=NULL);OldShow(body,22,22,!selected);
            if(selected)
            {
                OldLabel(body,17,selected->strHostileGuildName.c_str());
                const wchar_t* unknown=g_TextStringManager.GetText(L"UIIT_CTL_GUILD_DONOTKNOW")->c_str();
                OldLabel(body,18,unknown);OldLabel(body,20,unknown);OldLabel(body,21,unknown);
            }
            h->UpdateActionButtons();
            OldEnable(body,51,h->m_pDeclareWar->IsEnabled());OldEnable(body,52,selected && h->m_pEndWar->IsEnabled());
        }
    }
    if(active==2)
    {
        count=(int)w->m_vecWarIds.size();
        bool selected=g_charDependentData.FindHostileGuild(w->m_dwSelectedWarId)!=NULL;
        OldShow(body,91,107,selected);OldShow(body,108,108,!selected);
        if(selected)
        {
            w->RefreshSelectedInfoPanel(w->m_dwSelectedWarId);
            const int fields[]={95,96,97,105,106,107};
            for(int i=0;i<6;++i)
            {
                CNIFWnd* field=static_cast<CNIFWnd*>(w->FindChildById(541+i));
                if(field)OldLabel(body,fields[i],field->GetText());
            }
        }
        int total=(int)w->m_vecSortedMemberIds.size();
        contribution=OldGuild::Scroll(contribution,total,3);
        for(int i=0;i<3;++i)
        {
            CIFButton* row=static_cast<CIFButton*>(body->GetChildById(1210+i));
            SGuildMember* m=contribution+i<total?g_charDependentData.FindGuildMember(w->m_vecSortedMemberIds[contribution+i]):NULL;
            row->SetVisible(m!=NULL);
            if(m)
            {
                OldLabel(row,10,m->strName.c_str());
                OldNumber(row,11,m->dwRank);
                OldNumber(row,12,m->dwDonatedPoints);
            }
        }
    }
    if(active==3)
    {
        count=(int)f->m_vecSortedFriendIds.size();
        bool selected=g_charDependentData.FindFriend(f->m_dwSelectedFriendId)!=NULL;
        OldEnable(body,41,selected);OldEnable(body,43,selected);
    }
    if(active==4)
    {
        count=(int)(b->m_byTab?b->m_vecPermanentNames:b->m_vecSessionNames).size();
        OldEnable(body,42,!b->m_strSelectedName.empty());
        for(int i=0;i<2;++i)
            static_cast<CIFButton*>(body->GetChildById(1230+i))->m_fontTexture.SetAllColorSlots(
                i==b->m_byTab?0xFFFFD777:0xFFFFFFFF);
    }
    if(active==5)
    {
        if(mode && l->m_byComposeMode!=mode)mode=0;
        if(mailSelected)
        {
            bool present=false;
            for(size_t i=0;i<l->m_vecSortedLetters.size();++i)
            {
                SStoredEntry* e=l->m_vecSortedLetters[i];
                if(e && e->dwValue1C==selectedMail && e->dwPackedTime==mailTime && e->strSender==mailSender)
                {present=true;break;}
            }
            if(!present)mailSelected=false;
        }
        count=mode?(int)l->m_pMultiLetter->m_vecRecipients.size():(int)l->m_vecSortedLetters.size();
        OldEnable(body,44,l->m_pGuildLetterButton->IsEnabled());OldEnable(body,45,l->m_pUnionLetterButton->IsEnabled());
        OldEnable(body,42,!mode && mailSelected);OldEnable(body,43,!mode && mailSelected);
        OldEnable(body,21,!mode);OldEnable(body,22,!mode);
    }
    if(active>=3)OldNumber(body,12,count);
    offset=OldGuild::Scroll(offset,count,rows);
    for(int i=0;i<rows;++i)
    {
        CIFButton* row=static_cast<CIFButton*>(body->GetChildById(1200+i));
        int n=offset+i;
        keys[i]=times[i]=0;names[i].clear();
        wchar_t detail[64]={0};
        bool selected=false;
        if(n<count)
        {
            if(active==1 && !sub)
            {
                keys[i]=a->m_vecSortedGuildIds[n];
                SAllianceGuild* entry=g_charDependentData.FindAllianceGuild(keys[i]);
                if(entry)
                {
                    names[i]=entry->strName;
                    swprintf_s(detail,64,L"%u",(unsigned)entry->byLevel);
                }
                selected=keys[i]==a->m_dwSelectedGuildId;
            }
            else if(active<=2)
            {
                keys[i]=active==1?h->m_vecSortedWarIds[n]:w->m_vecWarIds[n];
                SHostileGuildInfo* entry=g_charDependentData.FindHostileGuild(keys[i]);
                if(entry)names[i]=entry->strHostileGuildName;
                selected=keys[i]==(active==1?h->m_dwSelectedWarId:w->m_dwSelectedWarId);
            }
            else if(active==3)
            {
                keys[i]=f->m_vecSortedFriendIds[n];
                SFriend* entry=g_charDependentData.FindFriend(keys[i]);
                if(entry)
                {
                    names[i]=entry->strName;
                    OldIcon(row,10,LString(entry->byStatus?"interface\\guild\\gil_contact_off.ddj":"interface\\guild\\gil_contact_on.ddj"));
                    CCharacterData* data=g_GlobalDataManager.FindCharacterDataOnDemand(entry->dwRefObjId);
                    OldIcon(row,11,data && data->GetRecord()?GetKindredIconPath(data->GetRecord()->byCountry,1):LString());
                }
                selected=keys[i]==f->m_dwSelectedFriendId;
            }
            else if(active==4)
            {
                names[i]=(b->m_byTab?b->m_vecPermanentNames:b->m_vecSessionNames)[n];
                selected=names[i]==b->m_strSelectedName;
            }
            else if(mode)
            {
                const SMultiLetterRecipient& r=l->m_pMultiLetter->m_vecRecipients[n];
                keys[i]=r.dwId;selected=r.bSelected!=0;
                if(mode==1)
                {
                    SGuildMember* m=g_charDependentData.FindGuildMember(r.dwId);
                    if(m)names[i]=m->strName;
                }
                else
                {
                    SAllianceGuild* g=g_charDependentData.FindAllianceGuild(r.dwId);
                    if(g)names[i]=g->strName;
                }
            }
            else
            {
                SStoredEntry* e=l->m_vecSortedLetters[n];
                if(e)
                {
                    DWORD t=times[i]=e->dwPackedTime;
                    names[i]=e->strSender;keys[i]=e->dwValue1C;
                    selected=mailSelected && keys[i]==selectedMail && t==mailTime && names[i]==mailSender;
                    swprintf_s(detail,64,L"%02lu/%02lu/%04lu  %02lu:%02lu",
                        (t>>10)&31,(t>>6)&15,2000+(t&63),(t>>15)&31,(t>>20)&63);
                    OldLabel(row,9,e->byReadState?L"":L"*");
                }
            }
        }
        CIFWnd* bar=active==2?OldControl(body,41+i):static_cast<CIFWnd*>(body->GetChildById(1250+i));
        if(bar && bar->IsKindOf(&g_CIFBarWndRuntimeClass))OldBar(static_cast<CIFBarWnd*>(bar),selected && !names[i].empty());
        row->SetVisible(!names[i].empty());
        if(names[i].empty())continue;
        row->m_fontTexture.SetAllColorSlots(selected?0xFFFFD777:0xFFFFFFFF);
        if(active==1)
        {
            OldCell(row,11,names[i].c_str(),selected);
            OldCell(row,12,detail,selected);
        }
        else if(active==2)row->SetText(names[i].c_str());
        else if(active==5)
        {
            // Mail carries no country. Use the icon slot for unread/recipient state.
            if(mode)OldLabel(row,9,selected?L"+":L"");
            OldCell(row,10,names[i].c_str(),selected);
            OldCell(row,11,detail,selected);
        }
        else
        {
            if(active==4)OldShow(row,10,11,false); // Block records only contain a name.
            OldCell(row,12,names[i].c_str(),selected);
        }
    }
}

void ClassicPages::Tick(CNIFGuildWnd* owner)
{
    if((LONG)(GetTickCount()-refreshAt)>=0)Update(owner);
}
void ClassicPages::Wheel(int delta,int y,CNIFGuildWnd* owner)
{
    if(!body || !delta)return;
    POINT pos;body->GetPosition(&pos);
    int& start=active==2 && y>=pos.y+180?contribution:offset;
    start+=OldGuild::WheelStep(delta);
    Update(owner);
}
void ClassicPages::Click(int id,CNIFGuildWnd* owner)
{
    if(!owner || !body || !g_pLocalPlayer || id<1000 || id>1299 || !g_pCGInterface)return;
    id-=1000;
    if(id==220 || id==221)offset+=id==220?-1:1;
    else if(active==2 && (id==222 || id==223))contribution+=id==222?-1:1;
    else Action(id,owner);
    Update(owner);
}

void ClassicPages::Action(int id,CNIFGuildWnd* owner)
{
    int row=OldGuild::RowIndex(active,id);
    bool hit=row>=0;
    DWORD key=hit?keys[row]:0;
    if(active==1)
    {
        if(id==230 || id==231)
        {
            if(sub==id-230)return;
            sub=id-230;
            Show(pages[0],1,owner);
            return;
        }
        if(!sub)
        {
            CNIFAllianceGuild* a=owner->GetAllianceGuildWnd();
            if(!a)return;
            if(hit && key && g_charDependentData.FindAllianceGuild(key))a->SelectGuild(key);
            if(id==63 || id==64)a->SortGuilds((BYTE)(id-63));
            if(id<81 || id>83 || a->m_dwSimpleMsgBoxId)return;
            a->UpdateActionButtons();
            if(id==81 && a->m_pInvite->IsEnabled())g_InterfaceNetSender.SendAllianceInvite();
            if(id==82 && a->m_pLeave->IsEnabled())a->ShowQuestionMsgBox(CNIFAllianceGuild::MSGBOX_LEAVE);
            if(id==83 && a->m_pExpel->IsEnabled() && a->m_dwSelectedGuildId!=OldGuild::Local().guild &&
                g_charDependentData.FindAllianceGuild(a->m_dwSelectedGuildId))a->ShowQuestionMsgBox(CNIFAllianceGuild::MSGBOX_EXPEL);
            OldModal(a->m_dwSimpleMsgBoxId);
        }
        else
        {
            CNIFHostileGuild* h=owner->GetHostileGuildWnd();
            if(!h)return;
            if(hit && key && g_charDependentData.FindHostileGuild(key))h->SelectGuild(key);
            if(id==33 || id==34)h->SortGuilds((BYTE)(id-33));
            if((id!=51 && id!=52) || h->m_dwSimpleMsgBoxId)return;
            h->UpdateActionButtons();
            if(id==51 && h->m_pDeclareWar->IsEnabled())g_pCGInterface->ToggleRequestGuildWarWnd(1,1);
            if(id==52 && h->m_pEndWar->IsEnabled() && g_charDependentData.FindHostileGuild(h->m_dwSelectedWarId))
                h->ShowEndWarConfirmMsgBox(h->m_dwSelectedWarId);
            OldModal(h->m_dwSimpleMsgBoxId);
        }
    }
    else if(active==2)
    {
        CNIFGuildWar* w=owner->GetGuildWarWnd();
        if(!w)return;
        if(hit && key && g_charDependentData.FindHostileGuild(key))w->SelectGuild(key);
        if(id>=60 && id<=62){w->SortContributions((BYTE)(id-60));contribution=0;}
    }
    else if(active==3)
    {
        CNIFFriendWnd* f=OldFriends();
        if(!f)return;
        if(hit && key && g_charDependentData.FindFriend(key))f->SelectFriend(key);
        if(id==22)f->OnSortByNameClicked();
        if(id==42)f->OnAddFriendClicked();
        if(!g_charDependentData.FindFriend(f->m_dwSelectedFriendId))return;
        if(id==41)f->OnWhisperClicked();
        if(id==43)f->OnDeleteFriendClicked();
    }
    else if(active==4)
    {
        CNIFBlockWnd* b=OldBlocks(owner);
        if(!b)return;
        if(id==230 || id==231)
        {
            if(b->m_byTab==id-230)return;
            b->m_byTab=(BYTE)(id-230);
            b->SetSelectedSlot(NULL);b->m_strSelectedName.clear();b->UpdateScrollRange();offset=0;
        }
        if(id==41)b->OnAddClicked();
        const LVector<LWString>::Type& list=b->m_byTab?b->m_vecPermanentNames:b->m_vecSessionNames;
        for(size_t i=0;i<list.size();++i)
        {
            if(hit && names[row]==list[i]){b->m_strSelectedName=list[i];return;}
            if(id==42 && b->m_strSelectedName==list[i]){b->OnDeleteClicked();return;}
        }
    }
    else if(active==5)
    {
        CNIFLetter* l=OldLetters();
        if(!l)return;
        if(id==44 || id==45)
        {
            l->UpdateGuildLetterButtons();
            if(!(id==44?l->m_pGuildLetterButton:l->m_pUnionLetterButton)->IsEnabled())return;
            mode=mode==id-43?0:id-43;
            if(mode==1)l->SelectGuildLetter();
            else if(mode==2)l->SelectUnionLetter();
            else l->SetComposeMode(0);
            offset=0;mailSelected=false;
            return;
        }
        if(id==41){OpenClassicMail(*this,l,NULL,false);return;}
        if(mode)
        {
            if(hit && key)
                for(size_t i=0;i<l->m_pMultiLetter->m_vecRecipients.size();++i)
                {
                    const SMultiLetterRecipient& r=l->m_pMultiLetter->m_vecRecipients[i];
                    if(r.dwId==key){l->m_pMultiLetter->SetRecipientSelected(key,!r.bSelected);break;}
                }
            return;
        }
        if(id==21 || id==22)
        {
            if(id==22)l->m_bDateDescending=!l->m_bDateDescending;
            l->SortLetters((BYTE)(id-21));offset=0;
        }
        if(hit)
        {
            mailSelected=!names[row].empty();selectedMail=key;mailSender=names[row];mailTime=times[row];
        }
        if(!mailSelected || (id!=42 && id!=43))return;
        int found=-1;
        for(size_t i=0;i<l->m_vecSortedLetters.size();++i)
        {
            SStoredEntry* e=l->m_vecSortedLetters[i];
            if(e && e->dwValue1C==selectedMail && e->strSender==mailSender && e->dwPackedTime==mailTime)
            {
                if(found!=-1)return;
                found=(int)i;
            }
        }
        mailSelected=false;
        if(found<0)return;
        l->m_pScrollBar->SetPos(found);l->RefreshLetterRows();
        for(size_t i=0;i<l->m_vecSlots.size();++i)
        {
            CNIFLetterSlot* slot=l->m_vecSlots[i];
            if(slot && slot->m_byRowNumber!=0xFF && slot->m_pLetter==l->m_vecSortedLetters[found])
            {
                l->SelectLetterSlot(slot);
                if(id==42)OpenClassicMail(*this,l,slot,false);else l->OnDeleteClicked();
                return;
            }
        }
    }
}
