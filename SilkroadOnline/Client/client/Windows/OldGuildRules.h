#pragma once
namespace OldGuild
{
    enum { Invite=101, Grant=102, Expel=103, Leave=104, Nickname=105, Position=106,
           Notice=62, Points=45, Rows=6 };
    inline int PageId(int tab)
    {
        const int ids[]={10,11,12,13,15,14};
        return tab>=0 && tab<6 ? ids[tab] : -1;
    }
    inline int WheelStep(int delta)
    {
        // CGWndBase forwards HIWORD(wParam) without sign extension.
        const int word=delta & 0xffff;
        return word==0 ? 0 : word>=0x8000 ? 1 : -1;
    }
    inline int VisibleRows(int tab)
    {
        return tab==1 ? 9 : tab==2 ? 6 : tab>=3 && tab<=5 ? 11 : 0;
    }
    inline int RowIndex(int tab,int command)
    {
        return command>=200 && command<200+VisibleRows(tab) ? command-200 : -1;
    }
    inline int Scroll(int pos,int count,int rows)
    {
        if(pos<0 || count<=rows) return 0;
        return pos>count-rows ? count-rows : pos;
    }
    struct Member
    {
        unsigned long guild,self,rights;
        bool master;
        int level;
        Member():guild(0),self(0),rights(0),master(false),level(0){}
        bool Allows(int command,unsigned long target,bool exists) const
        {
            if(!guild || !self) return false;
            switch(command)
            {
            case Invite: return (rights&1)!=0;
            case Grant: case Points: return true;
            case Notice: return (rights&16)!=0;
            case Leave: return !master;
            case Expel: return target && exists && target!=self && (rights&2)!=0;
            case Nickname: return target && exists && master && level>=4;
            case Position: return target && exists && (master || (rights & 0x10000000UL) != 0);
            default: return false;
            }
        }
        bool Confirm(unsigned long originalGuild,unsigned long originalSelf,int command,
                     unsigned long target,bool exists) const
        {
            return guild==originalGuild && self==originalSelf && Allows(command,target,exists);
        }
    };
    struct Approval
    {
        unsigned long window,guild,self;
        Approval():window(0),guild(0),self(0){}
        void Open(unsigned long id,const Member& member)
        {
            window=id; guild=member.guild; self=member.self;
        }
        bool Take(unsigned long id,const Member& member,int command,unsigned long target,bool exists)
        {
            if(!id || id!=window) return false;
            window=0;
            return member.Confirm(guild,self,command,target,exists);
        }
    };
    enum { GrantRows=5, RightsPerMember=5 };
    inline unsigned int GrantIndex(unsigned int row,unsigned int count,bool descending)
    {
        return row>=count?count:descending?count-1-row:row;
    }
    inline bool GrantCell(int control,int& row,int& bit)
    {
        if(control<2111 || control>2195)return false;
        row=(control-2111)/20;
        bit=(control-2111)%20;
        return row<GrantRows && bit<RightsPerMember;
    }
    inline bool EditGrant(unsigned long& flags,int bit,bool checked,bool master,int limited)
    {
        if(!master || bit<0 || bit>=RightsPerMember)return false;
        unsigned long mask=1UL<<bit;
        if(mask==4 && checked && !(flags&mask) && limited>12)return false;
        if(checked)flags|=mask;else flags&=~mask;
        return true;
    }
    struct LetterKey
    {
        unsigned long player,id,time;
        int index;
        LetterKey():player(0),id(0),time(0),index(-1){}
        bool Matches(unsigned long who,int slot,unsigned long value,unsigned long stamp,bool sameSender) const
        {
            return player && player==who && index>=0 && index<255 && index==slot &&
                   id==value && time==stamp && sameSender;
        }
    };
    inline bool DeliverRead(unsigned long reader,unsigned long window,bool readView)
    {
        return reader && reader==window && readView;
    }
    inline bool CanCompose(unsigned long player,unsigned long current,int mode,int liveMode,
                           bool enabled,bool sameRecipients)
    {
        return player && player==current && mode>=0 && mode<=2 && mode==liveMode &&
               enabled && (mode==0 || sameRecipients);
    }
    inline int Page(int first,int count)
    {
        if(first<=0 || count<=Rows) return 0;
        int last=((count-1)/Rows)*Rows;
        return first>last?last:first;
    }
}
