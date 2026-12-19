// Included from OldGuildPages.inl. All state is owned by frame 23 or its modal child.
class CIFOldGuildDialog : public CIFMainFrame
{
public:
    enum { Rights, Read, Write, DialogId=1700 };
    int kind,offset,mode;
    bool finished,editable,descending;
    DWORD player;
    OldGuild::Member opened;
    OldGuild::LetterKey key;
    LWString sender;
    CIFWnd* pane;
    CIFWnd* rows[OldGuild::GrantRows];
    LVector<DWORD>::Type ids,original,draft,recipients;
    LVector<LWString>::Type addresses;
    CIFOldGuildDialog():kind(Rights),offset(0),mode(0),finished(false),editable(false),descending(false),
        player(g_dwLocalPlayerGID),opened(OldGuild::Local()),pane(NULL)
    {ZeroMemory(rows,sizeof(rows));}
    static CIFOldGuildDialog* CreateObject()
    {
        void* mem=MemCacheAlloc(sizeof(CIFOldGuildDialog));
        return mem?new(mem) CIFOldGuildDialog():NULL;
    }
    static void DestroyObject(CIFOldGuildDialog* p)
    {
        if(p){p->~CIFOldGuildDialog();MemCacheFree(p);}
    }
    virtual void* GetClassMetadataAddress();
    virtual int GetClassMetadataValue(){return (int)&g_CIFMainFrameRuntimeClass;}
    virtual void* GetSharedDispatchMetadata();
    virtual char CloseWindow();
    virtual int OnMouseWheel(int,int delta,int,int);
    int Key(int key,int,int);
    void Click();
    bool BuildRights(CNIFGuildGrantPow* editor);
    void RefreshRights();
    void Apply();
    bool BuildLetter(CNIFLetter* mail,CNIFLetterSlot* slot,bool reply);
    bool CheckRecipients(CNIFLetter* mail,bool capture);
    void Send(CNIFLetter* mail);
    bool Matches(BYTE index) const;
    void Present();
};
static SGWndRuntimeClass s_oldDialog("CIFOldGuildDialog",CIFOldGuildDialog::CreateObject,
    CIFOldGuildDialog::DestroyObject,&g_CIFMainFrameRuntimeClass,sizeof(CIFOldGuildDialog),0);
BEGIN_MSGMAP(CIFOldGuildDialog,CIFMainFrame)
    MSGMAP_ENTRY(0x1,0,2004,2005,MSGSIG_V,CIFOldGuildDialog::Click)
    MSGMAP_ENTRY(0x1,0,2011,2011,MSGSIG_V,CIFOldGuildDialog::Click)
    MSGMAP_ENTRY(0x1,0,2080,2081,MSGSIG_V,CIFOldGuildDialog::Click)
    MSGMAP_ENTRY(0x1,0,2111,2195,MSGSIG_V,CIFOldGuildDialog::Click)
    MSGMAP_ENTRY(0x1,0,3011,3013,MSGSIG_V,CIFOldGuildDialog::Click)
    MSGMAP_ENTRY(0x102,0,0,0,MSGSIG_I_WPARAM_LOWORD_LPARAM,CIFOldGuildDialog::Key)
END_MSGMAP()
void* CIFOldGuildDialog::GetClassMetadataAddress(){return &s_oldDialog;}
void* CIFOldGuildDialog::GetSharedDispatchMetadata(){return &g_CIFOldGuildDialogMessageMap;}

namespace
{
    CIFWnd* ClassicChild(CIFCommunity* frame)
    {
        if(!frame)return NULL;
        const int ids[]={CIFOldGuildDialog::DialogId,1500,1600};
        for(int i=0;i<3;++i)
        {
            CGWnd* child=frame->GetChildById(ids[i]);
            if(child)return static_cast<CIFWnd*>(child);
        }
        return NULL;
    }
    void DismissClassic(CIFCommunity* frame)
    {
        CIFWnd* child=ClassicChild(frame);
        if(!child)return;
        if(child->IsKindOf(&g_CIFGuildPointUpRuntimeClass))
        {
            child->SetVisible(0);
            static_cast<CIFGuildPointUp*>(child)->OnCancelButton();
        }
        else child->CloseWindow();
    }
    CIFOldGuildDialog* NewClassicDialog(int kind)
    {
        CIFCommunity* frame=CIFCommunity::Current();
        if(!frame || !frame->IsVisible() || ClassicChild(frame) || CGWnd::s_windowMap.size()+128>CGWnd::MAX_WINDOWS)return NULL;
        RECT r={0,0,439,271};
        if(kind==CIFOldGuildDialog::Rights)r.bottom=222;
        CIFOldGuildDialog* box=static_cast<CIFOldGuildDialog*>(
            CGWnd::CreateWnd(frame,&s_oldDialog,&r,CIFOldGuildDialog::DialogId,0));
        if(!box)return NULL;
        box->kind=kind;
        box->LoadFrameTextures(LString("interface\\messagebox\\msgbox2_window_"));
        if(kind==CIFOldGuildDialog::Rights){r.left=8;r.top=36;r.right=423;r.bottom=176;}
        box->pane=static_cast<CIFWnd*>(CGWnd::CreateWnd(box,&g_CIFWndRuntimeClass,&r,30,
            kind==CIFOldGuildDialog::Rights?2000:3000));
        if(!box->pane){CGWnd::DestroyWnd(box);return NULL;}
        return box;
    }
    void CaptureKey(OldGuild::LetterKey& k,LWString& name,BYTE index)
    {
        k=OldGuild::LetterKey();
        SStoredEntry* e=g_charDependentData.GetStoredEntry(index);
        if(!e)return;
        k.player=g_dwLocalPlayerGID;k.index=index;k.id=e->dwValue1C;k.time=e->dwPackedTime;
        name=e->strSender;
    }
    bool SameLetter(const OldGuild::LetterKey& k,const LWString& name,BYTE index)
    {
        SStoredEntry* e=g_charDependentData.GetStoredEntry(index);
        return e && k.Matches(g_dwLocalPlayerGID,index,e->dwValue1C,e->dwPackedTime,e->strSender==name);
    }
    void OldDialogError()
    {
        g_pCGInterface->ShowSystemMessageByType(0,L"Guild or mail data changed. Reopen the window.");
    }
}

void CIFOldGuildDialog::Present()
{
    g_pCGInterface->CenterWndOnScreen(this,0);
    AddToTopLevelList();
    SetVisible(1);
    if(kind==Write)OldControl(pane,mode || !sender.empty()?21:20)->SetFocusWindow();
    else SetFocusWindow();
}

char CIFOldGuildDialog::CloseWindow()
{
    if(finished)return 1;
    finished=true;
    SetVisible(0);
    CGWnd::ScheduleWindowDelete(this);
    if(GetParent())GetParent()->SetFocusWindow();
    return 1;
}

int CIFOldGuildDialog::Key(int code,int,int)
{
    if(code==VK_ESCAPE)return CloseWindow();
    if(!finished && kind==Write && (code==VK_TAB || code==VK_RETURN))
    {
        CIFWnd* name=OldControl(pane,20);
        if(GetFocusWindow()==name)OldControl(pane,21)->SetFocusWindow();
        else if(code==VK_TAB && !mode && sender.empty())name->SetFocusWindow();
        else return 0;
        return 1;
    }
    return 0;
}

int CIFOldGuildDialog::OnMouseWheel(int,int delta,int,int)
{
    if(kind!=Rights || finished)return 0;
    offset+=OldGuild::WheelStep(delta);
    RefreshRights();
    return 1;
}

bool CIFOldGuildDialog::BuildRights(CNIFGuildGrantPow* editor)
{
    const char* sections[]={"Create","GrantPowerDivision",NULL};
    if(!OldLayout(pane,"resinfo\\ifguildgrantpower.txt",sections) || !OldControl(pane,4) || !OldControl(pane,5))return false;
    SetText(g_TextStringManager.GetText(L"UIIT_CTL_AUTHORITY_GRANT")->c_str());
    OldShow(pane,6,8,false);
    ids=editor->m_vecMemberIds;original=editor->m_vecRights;draft=original;
    if(ids.size()!=original.size())return false;
    editable=opened.master;
    OldEnable(pane,4,editable);
    const char* rowLayout[]={"Create",NULL};
    for(int i=0;i<OldGuild::GrantRows;++i)
    {
        RECT rc={3,25+i*23,402,23};
        rows[i]=static_cast<CIFWnd*>(CGWnd::CreateWnd(pane,&g_CIFWndRuntimeClass,&rc,50+i,2100+i*20));
        if(!rows[i] || !OldLayout(rows[i],"resinfo\\ifguildgrantpowerslot.txt",rowLayout))return false;
        for(int j=9;j<=15;++j)
        {
            CIFWnd* item=OldControl(rows[i],j);
            if(!item || (j>=11 && !item->IsKindOf(&g_CIFCheckBoxRuntimeClass)))return false;
        }
    }
    if(!GuildButton(pane,2080,405,25,16,20,L"^") || !GuildButton(pane,2081,405,120,16,20,L"v"))return false;
    RefreshRights();
    return true;
}

void CIFOldGuildDialog::RefreshRights()
{
    offset=OldGuild::Scroll(offset,(int)ids.size(),OldGuild::GrantRows);
    for(int i=0;i<OldGuild::GrantRows;++i)
    {
        size_t n=OldGuild::GrantIndex(offset+i,ids.size(),descending);
        SGuildMember* m=n<ids.size()?g_charDependentData.FindGuildMember(ids[n]):NULL;
        CIFWnd* row=rows[i];
        row->SetVisible(m!=NULL);
        if(!m)continue;
        row->m_dwBackColor=i%2?0xFF29251D:0xFF171715;
        OldLabel(row,10,m->strName.c_str());
        CCharacterData* data=g_GlobalDataManager.FindCharacterDataOnDemand(m->dwRefObjId);
        OldIcon(row,9,data && data->GetRecord()?GetKindredIconPath(data->GetRecord()->byCountry,1):LString());
        for(int j=0;j<OldGuild::RightsPerMember;++j)
        {
            CIFCheckBox* check=static_cast<CIFCheckBox*>(OldControl(row,11+j));
            check->SetEnabled(true);
            check->SetChecked((BYTE)((draft[n]>>j)&1));
            check->SetEnabled(editable);
        }
    }
}

void CIFOldGuildDialog::Apply()
{
    const OldGuild::Member me=OldGuild::Local();
    CNIFGuildWnd* owner=CNIFGuildWnd::Controller();
    CNIFGuildGrantPow* editor=owner?owner->GrantEditor():NULL;
    bool valid=editor && editable && me.master && me.Confirm(opened.guild,opened.self,OldGuild::Grant,0,false)
        && ids==editor->m_vecMemberIds && original==editor->m_vecRights;
    for(size_t i=0;valid && i<ids.size();++i)
    {
        SGuildMember* m=g_charDependentData.FindGuildMember(ids[i]);
        valid=m && m->dwGrantRights==original[i] && !g_charDependentData.IsGuildMaster(m->strName);
    }
    if(valid)
    {
        editor->m_vecRights=draft;
        editor->ApplyClassic();
    }
    else OldDialogError();
    CloseWindow();
}

static void OpenClassicRights(CNIFGuildWnd* owner)
{
    CNIFGuildGrantPow* editor=owner->GrantEditor();
    if(!editor || !g_charDependentData.IsGuildByte04Set())return;
    CIFOldGuildDialog* box=NewClassicDialog(CIFOldGuildDialog::Rights);
    if(!box)return;
    editor->RebuildEntryList(owner->m_vecMemberIds);
    editor->SetRowsEditable(OldGuild::Local().master);
    if(editor->m_vecMemberIds.size()>255){CGWnd::DestroyWnd(box);OldDialogError();return;}
    if(!box->BuildRights(editor))
    {
        CGWnd::DestroyWnd(box);
        ClientLog_Write(CLOG_WARN,"OldGuild","Cannot create ifguildgrantpower or its slots.");
        owner->OpenFromClassic(0);
        owner->RunMemberAction(1);
        return;
    }
    box->Present();
}

bool CIFOldGuildDialog::Matches(BYTE index) const
{
    return SameLetter(key,sender,index);
}

bool CIFOldGuildDialog::CheckRecipients(CNIFLetter* mail,bool capture)
{
    if(!mode)return true;
    OldGuild::Member me=OldGuild::Local();
    if(!me.guild || me.guild!=opened.guild || me.self!=opened.self || !mail->m_pMultiLetter)return false;
    mail->UpdateGuildLetterButtons();
    if(!(mode==1?mail->m_pGuildLetterButton:mail->m_pUnionLetterButton)->IsEnabled())return false;
    size_t count=0;
    const LVector<SMultiLetterRecipient>::Type& list=mail->m_pMultiLetter->m_vecRecipients;
    for(size_t i=0;i<list.size();++i)
    {
        if(!list[i].bSelected)continue;
        DWORD id=list[i].dwId;
        SGuildMember* member=mode==1?g_charDependentData.FindGuildMember(id):NULL;
        SAllianceGuild* guild=mode==2?g_charDependentData.FindAllianceGuild(id):NULL;
        if(!member && !guild)return false;
        const LWString& name=member?member->strName:guild->strMasterName;
        if(name.empty())return false;
        if(capture){recipients.push_back(id);addresses.push_back(name);}
        else if(count>=recipients.size() || recipients[count]!=id || addresses[count]!=name)return false;
        ++count;
    }
    return count && count==recipients.size();
}

bool CIFOldGuildDialog::BuildLetter(CNIFLetter* mail,CNIFLetterSlot* slot,bool reply)
{
    const bool read=kind==Read;
    const char* sections[]={"Create",NULL};
    if(!OldLayout(pane,read?"resinfo\\ifletterread.txt":"resinfo\\ifletterwrite.txt",sections))return false;
    CIFWnd* name=OldControl(pane,20);
    CIFWnd* text=OldControl(pane,21);
    if(!OldControl(pane,11) || !OldControl(pane,12) || (read && !OldControl(pane,13)))return false;
    if(!name || !text || !text->IsKindOf(&g_CIFEditRuntimeClass) ||
       (!read && !name->IsKindOf(&g_CIFEditRuntimeClass)))return false;
    SetText(g_TextStringManager.GetText(read?L"UIIT_STT_LETTER_READ":L"UIIT_STT_LETTER_LETTERWRITE")->c_str());
    CIFEdit* message=static_cast<CIFEdit*>(text);
    message->SetMaxLength(1000);
    message->AddEditStyle(CIFEdit::EDIT_STYLE_MULTILINE|CIFEdit::EDIT_STYLE_NOTIFY_KEYS);
    message->SetWidth(408);
    if(slot)
    {
        if(!slot->m_pLetter || g_charDependentData.GetStoredEntry(slot->m_byRowNumber)!=slot->m_pLetter)return false;
        CaptureKey(key,sender,slot->m_byRowNumber);
        if(sender.empty())return false;
        name->SetText(sender.c_str());
    }
    if(read)
    {
        if(!slot)return false;
        if(slot->m_pLetter->strText.size()>1000)return false;
        message->SetText(slot->m_pLetter->strText.c_str());
        message->AddEditStyle(CIFEdit::EDIT_STYLE_READ_ONLY);
        return true;
    }
    CIFEdit* address=static_cast<CIFEdit*>(name);
    address->SetMaxLength(12);
    address->AddEditStyle(CIFEdit::EDIT_STYLE_NOTIFY_KEYS);
    mode=reply?0:mail->m_byComposeMode;
    if(mode>2)return false;
    if(mode)
    {
        bool selected=false;
        for(size_t i=0;i<mail->m_pMultiLetter->m_vecRecipients.size();++i)
            if(mail->m_pMultiLetter->m_vecRecipients[i].bSelected)selected=true;
        if(!selected)mode=0;
        else if(!CheckRecipients(mail,true))return false;
    }
    if(mode)address->SetText(g_TextStringManager.GetText(mode==1?L"UIIT_MSG_LETTERERR_GUILD":L"UIIT_MSG_LETTERERR_UNION")->c_str());
    if(reply || mode)address->AddEditStyle(CIFEdit::EDIT_STYLE_READ_ONLY);
    mail->m_byComposeMode=(BYTE)mode;
    return true;
}

static void OpenClassicMail(ClassicPages& pages,CNIFLetter* mail,CNIFLetterSlot* slot,bool reply)
{
    if(!mail || !mail->m_pMultiLetter)return;
    const bool read=slot && !reply;
    CIFOldGuildDialog* box=NewClassicDialog(read?CIFOldGuildDialog::Read:CIFOldGuildDialog::Write);
    if(!box)return;
    if(!box->BuildLetter(mail,slot,reply))
    {
        CGWnd::DestroyWnd(box);
        OldDialogError();
        return;
    }
    box->Present();
    if(read)
    {
        pages.pending=box->key;
        pages.pendingSender=box->sender;
        pages.reader=box->GetWindowId();
        g_InterfaceNetSender.SendLetterRead(slot->m_byRowNumber);
    }
}

void CIFOldGuildDialog::Send(CNIFLetter* mail)
{
    if(!mail->CanSendClassic())
    {
        g_pCGInterface->ShowSystemMessageByType(0,L"Please wait before sending another letter.");
        return;
    }
    if(!OldGuild::CanCompose(player,g_dwLocalPlayerGID,mode,mail->m_byComposeMode,true,CheckRecipients(mail,false)))
    {
        OldDialogError();
        CloseWindow();
        return;
    }
    LWString address(OldControl(pane,20)->GetText());
    LWString message(OldControl(pane,21)->GetText());
    if(!sender.empty() && address!=sender)return;
    // Reuse validation, target encoding, cooldown and the normal single/multi sender.
    mail->m_pName->SetText(address.c_str());
    mail->m_pText->SetText(message.c_str());
    if(LWString(mail->m_pName->GetText())!=address || LWString(mail->m_pText->GetText())!=message)
    {
        OldDialogError();
        return;
    }
    mail->OnSendClicked();
    if(!address.empty() && !message.empty())CloseWindow();
}

void CIFOldGuildDialog::Click()
{
    if(finished || !g_pCGInterface || !g_pLocalPlayer || player!=g_dwLocalPlayerGID)return;
    int id=GetMessageSenderControlId();
    if(kind==Rights)
    {
        if(id==2004){Apply();return;}
        if(id==2005){CloseWindow();return;}
        if(id==2080 || id==2081){offset+=id==2080?-1:1;RefreshRights();return;}
        if(id==2011)
        {
            descending=!descending;
            offset=0;RefreshRights();return;
        }
        int row=0,bit=0;
        if(!OldGuild::GrantCell(id,row,bit) || (size_t)(offset+row)>=ids.size())return;
        CIFCheckBox* check=static_cast<CIFCheckBox*>(OldControl(rows[row],11+bit));
        int limited=0;
        for(size_t i=0;i<draft.size();++i)if(draft[i]&4)++limited;
        if(!OldGuild::EditGrant(draft[OldGuild::GrantIndex(offset+row,ids.size(),descending)],bit,check->IsChecked()!=0,editable && OldGuild::Local().master,limited))
            RefreshRights();
        return;
    }
    CNIFLetter* mail=OldLetters();
    if(!mail)return;
    if(kind==Write)
    {
        if(id==3011)Send(mail);
        if(id==3012)CloseWindow();
        return;
    }
    if(id==3013){CloseWindow();return;}
    CNIFLetterSlot* slot=mail->m_pSelectedSlot;
    if(!slot || !Matches(slot->m_byRowNumber) || slot->m_pLetter!=g_charDependentData.GetStoredEntry(slot->m_byRowNumber))
    {
        OldDialogError();CloseWindow();return;
    }
    CloseWindow();
    if(id==3011)
    {
        CIFGuild* panel=Panel(CIFCommunity::Current());
        if(panel)OpenClassicMail(panel->classic,mail,slot,true);
    }
    else if(id==3012)mail->OnDeleteClicked();
}

bool CIFCommunity::ReceiveClassicLetter(BYTE index,const LWString& text)
{
    CIFCommunity* frame=Current();
    CIFGuild* p=Panel(frame);
    if(!p || !p->classic.reader)return false;
    ClassicPages& state=p->classic;
    if(state.pending.index!=index || !SameLetter(state.pending,state.pendingSender,index))return true;
    if(!state.pending.player || text.size()>1000)return true;
    state.pending.player=0; // consume once, even if the reader was closed
    g_charDependentData.SetStoredEntryText(index,text);
    CIFWnd* child=ClassicChild(frame);
    if(child && child->IsKindOf(&s_oldDialog))
    {
        CIFOldGuildDialog* box=static_cast<CIFOldGuildDialog*>(child);
        if(OldGuild::DeliverRead(state.reader,box->GetWindowId(),box->kind==CIFOldGuildDialog::Read) && box->Matches(index))
            OldLabel(box->pane,21,text.c_str());
    }
    return true;
}

void CIFCommunity::BeginNativeLetterRead()
{
    CIFGuild* p=Panel(Current());
    if(p)p->classic.reader=0;
}

void CIFCommunity::TrackClassicDelete(DWORD box,BYTE index)
{
    CIFGuild* p=Panel(Current());
    if(!p)return;
    p->classic.deleteBox=box;
    CaptureKey(p->classic.removing,p->classic.removingSender,index);
}

bool CIFCommunity::ConfirmClassicDelete(DWORD box,BYTE index)
{
    CIFGuild* p=Panel(Current());
    if(!p || !box || p->classic.deleteBox!=box)return false;
    p->classic.deleteBox=0;
    return ShowingClassicPage(5) && SameLetter(p->classic.removing,p->classic.removingSender,index);
}

int CIFCommunity::SetVisible(unsigned char visible)
{
    if(!visible && IsVisible() && Current()==this)
    {
        DismissClassic(this);
        CNIFGuildWnd* owner=CNIFGuildWnd::Controller();
        if(owner)owner->CancelClassicBox();
    }
    return CIFMainFrame::SetVisible(visible);
}

char CIFCommunity::CloseWindow()
{
    if(ClassicChild(this)){DismissClassic(this);return 1;}
    return CIFMainFrame::CloseWindow();
}
