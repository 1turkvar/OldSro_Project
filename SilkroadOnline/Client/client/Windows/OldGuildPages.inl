// Included by CIFCommunity.cpp. All page windows belong to the classic frame.
// The hidden NIF controls remain the sole owners of network state and dialogs.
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
        for(int i=0;sections[i];++i)
        {
            CIRMGroup::iterator it=group->find(LString(sections[i]));
            if(it==group->end() || !it->second)return false;
            for(CIRMResourceList::iterator j=it->second->begin();j!=it->second->end();++j)
            {
                if(!*j)return false;
                SGWndRuntimeClass* type=g_RuntimeClassRegistry.FindClass((*j)->m_strClassName);
                if(!type || !SGWndRuntimeClass::IsDerivedFrom(type,&g_CIFWndRuntimeClass))return false;
            }
        }
        for(int i=0;sections[i];++i)
            if(!p->m_resource.CreateControlsFromLayout(LString(sections[i]),p))return false;
        return true;
    }
    bool OldRows(CIFWnd* p,int id,int x,int y,int width,int count,int arrows)
    {
        for(int i=0;i<count;++i)
        {
            CIFButton* b=GuildButton(p,id+i,x,y+i*23,width,22,L"");
            if(!b)return false;
            b->m_dwBackColor=0xFF101010;
        }
        return GuildButton(p,arrows,x+width,y,16,20,L"^") &&
               GuildButton(p,arrows+1,x+width,y+count*23-21,16,20,L"v");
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

bool ClassicPages::Build(CIFWnd* p,int tab)
{
    const char* ally[]={"Create","AllianceInfo","GuildDetail","AllianceList","CommandButton",NULL};
    const char* enemy[]={"Create","GuildDetail","HostileList","CommandButton",NULL};
    const char* war[]={"Create","HostileGuildList","Contribution","WarStateInfo",NULL};
    const char* social[]={"Create",tab==3?"FriendList":tab==4?"WhisperBlockingList":"LetterList","CommandButton",NULL};
    if(tab==1 || tab==2)
    {
        RECT rc={6,29,440,285};
        if(tab==2)
        {
            CIFWnd* pane=static_cast<CIFWnd*>(CGWnd::CreateWnd(p,&g_CIFWndRuntimeClass,&rc,9,1000));
            if(!pane || !OldLayout(pane,"resinfo\\ifguildwar.txt",war))return false;
            OldShow(pane,41,46,false);OldShow(pane,70,72,false);
            OldShow(pane,50,50,false);OldShow(pane,80,80,false);
            return OldSubTab(p,1232,12,7,211,L"UIIT_STT_GUILD_RESPECT_WAR_REPORT") &&
                   OldRows(pane,1200,11,33,144,6,1220) && OldRows(pane,1210,11,204,403,3,1222);
        }
        for(int i=0;i<2;++i)
        {
            CIFWnd* pane=static_cast<CIFWnd*>(CGWnd::CreateWnd(p,&g_CIFWndRuntimeClass,&rc,9+i,1000));
            if(!pane || !OldLayout(pane,i?"resinfo\\ifhostileguild.txt":"resinfo\\ifallianceguild.txt",i?enemy:ally))return false;
            OldShow(pane,i?32:62,i?32:62,false);
            if(!OldRows(pane,1200,236,35,176,9,1220))return false;
            relations[i]=pane;
        }
        return OldSubTab(p,1230,12,7,211,L"UIIT_STT_GUILD_RESPECT_ALLY") &&
               OldSubTab(p,1231,225,7,211,L"UIIT_STT_GUILD_RESPECT_WAR");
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
    return OldRows(p,1200,17,43,312,11,1220);
}

bool ClassicPages::Show(CIFWnd* guild,int tab,CNIFGuildWnd* owner)
{
    int id=OldGuild::PageId(tab);
    if(!owner || !guild || id<0 || !g_pCGInterface)return false;
    CIFWnd* frame=static_cast<CIFWnd*>(guild->GetParent());
    pages[0]=guild;
    if((tab==3 && !OldFriends()) || (tab==4 && !OldBlocks(owner)) || (tab==5 && !OldLetters()))return false;
    if(!pages[tab])
    {
        RECT rc={13,61,451,320};
        CIFWnd* p=static_cast<CIFWnd*>(CGWnd::CreateWnd(frame,&g_CIFWndRuntimeClass,&rc,id,1000));
        if(!p)return false;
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
        relations[0]->SetVisible(!sub);relations[1]->SetVisible(sub);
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
    CNIFAllianceGuild* a=owner->GetAllianceGuildWnd();
    CNIFHostileGuild* h=owner->GetHostileGuildWnd();
    CNIFGuildWar* w=owner->GetGuildWarWnd();
    CNIFFriendWnd* f=active==3?OldFriends():NULL;
    CNIFBlockWnd* b=active==4?OldBlocks(owner):NULL;
    CNIFLetter* l=active==5?OldLetters():NULL;
    if((active==3 && !f) || (active==4 && !b) || (active==5 && !l))return;
    int count=0,rows=active==1?9:active==2?6:11;
    if(active==1)
    {
        for(int i=0;i<2;++i)pages[1]->GetChildById(1230+i)->SetEnabled(i!=sub);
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
            if(m)row->SetTextFormatted(L"%s                %lu                %lu",m->strName.c_str(),m->dwRank,m->dwDonatedPoints);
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
        for(int i=0;i<2;++i)body->GetChildById(1230+i)->SetEnabled(i!=b->m_byTab);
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
        wchar_t text[256]={0};
        bool selected=false;
        if(n<count)
        {
            if(active==1 && !sub)
            {
                keys[i]=a->m_vecSortedGuildIds[n];
                SAllianceGuild* entry=g_charDependentData.FindAllianceGuild(keys[i]);
                if(entry)swprintf_s(text,256,L"%s      %u",entry->strName.c_str(),(unsigned)entry->byLevel);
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
                if(entry)swprintf_s(text,256,L"%s  %s",entry->byStatus?L"-":L"+",entry->strName.c_str());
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
                    swprintf_s(text,256,L"%s %.32s      %02u/%02u/%04u  %02u:%02u",e->byReadState?L" ":L"*",
                        names[i].c_str(),(t>>10)&31,(t>>6)&15,2000+(t&63),(t>>15)&31,(t>>20)&63);
                }
            }
        }
        row->SetVisible(text[0] || !names[i].empty());
        row->m_dwBackColor=selected?0xFF594524:0xFF101010;
        row->m_fontTexture.SetAllColorSlots(selected?0xFFFFD777:0xFFFFFFFF);
        row->SetText(text[0]?text:names[i].c_str());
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
    start+=delta>0?-1:1;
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
    int row=id-200;
    bool hit=row>=0 && row<(active==1?9:active==2?6:11);
    DWORD key=hit?keys[row]:0;
    if(active==1)
    {
        if(id==230 || id==231)
        {
            sub=id-230;
            Show(pages[0],1,owner);
            return;
        }
        if(!sub)
        {
            CNIFAllianceGuild* a=owner->GetAllianceGuildWnd();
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
        if(id==41){l->OnWriteClicked();return;}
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
                if(id==42)l->OpenSelectedLetter();else l->OnDeleteClicked();
                return;
            }
        }
    }
}
