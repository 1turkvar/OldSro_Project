#pragma once

#include "../../../Server/ServerCommon/LevelProfileFile.h"
#include "../Data/LevelData.h"
#include "ClientLog.h"

// Client display and local checks. The server owns progression and the wire profile.
// Load before building skill indexes, validate after loading Media leveldata.
class CClientLevelLimits
{
    CClientLevelLimits();
    // Replace FromProfile with a number for a local override, then rebuild client.
    // FromProfile reads LevelLimits.dat, or the shared default if no file exists.
    enum { FromProfile=-1 };
    static void SetLocal(LevelLimits::Profile& p,LevelLimits::Key key,int value)
    {
        if (value!=FromProfile) p.value[key]=value;
    }
    // Skill <= Mastery <= Player, Pet <= Player. These values never change server rules.
    static void ApplySourceLimits(LevelLimits::Profile& p)
    {
        SetLocal(p, LevelLimits::Player, FromProfile);     // PlayerLevelCap (1..120), default 110
        SetLocal(p, LevelLimits::Mastery, FromProfile);    // MasteryLevelCap (1..120), default 110
        SetLocal(p, LevelLimits::Skill, FromProfile);      // SkillLearnCap (1..120), default 110
        SetLocal(p, LevelLimits::Pet, FromProfile);        // PetLevelCap (1..110), default 110
        SetLocal(p, LevelLimits::China, FromProfile);      // ChineseMasteryTotal (1..360), default 330
        SetLocal(p, LevelLimits::Europe, FromProfile);     // EuropeanMasteryTotal (1..240), default 240
        SetLocal(p, LevelLimits::Factor, FromProfile);     // EuropeanFactor (1..3), default 2
        SetLocal(p, LevelLimits::Job, FromProfile);        // JobLevelCap (1..7), default 7
        SetLocal(p, LevelLimits::Guild, FromProfile);      // GuildLevelCap (4..5), default 5
        SetLocal(p, LevelLimits::Party, FromProfile);      // PartyMinLevel (1..120), default 5
        SetLocal(p, LevelLimits::CreateGuild, FromProfile);// GuildCreateMinLevel (1..120), default 20
        SetLocal(p, LevelLimits::JoinJob, FromProfile);    // JobJoinMinLevel (20..120), default 20
        SetLocal(p, LevelLimits::Graduate, FromProfile);   // StudentGraduation (31..119), default 40
        SetLocal(p, LevelLimits::Mentor, FromProfile);     // AssistantGraduation / founder (32..120), default 60
        SetLocal(p, LevelLimits::Pvp, FromProfile);        // PvpMinLevel (1..120), default 20
        SetLocal(p, LevelLimits::Death, FromProfile);      // DeathPenaltyAbove (1..120), default 10
        SetLocal(p, LevelLimits::Revive, FromProfile);     // FreeReviveThrough (1..120), default 10
        SetLocal(p, LevelLimits::Teleport, FromProfile);   // TeleportUpperThreshold (1..120), default 20
        SetLocal(p, LevelLimits::Free, FromProfile);       // TeleportLowerThreshold (1..120), default 10
        SetLocal(p, LevelLimits::Arena, FromProfile);      // BattleArenaMinLevel (20..120), default 20
        SetLocal(p, LevelLimits::Flag, FromProfile);       // FlagWorldMinLevel (20..120), default 20
        SetLocal(p, LevelLimits::Association, FromProfile);// AssociationMinLevel (1..120), default 105
    }

    static LevelLimits::Profile& Local() { static LevelLimits::Profile local; return local; }
    static const LevelLimits::Profile& Profile() { return Local(); }
    static const LevelLimits::Profile& Wire() { return LevelLimits::Current(); }
    static int& ReportedCap() { static int cap=0; return cap; }

public:
    static int Revision() { return Profile().revision; }
    static bool IsCustom() { return Wire().Custom(); } // published wire profile
    static bool IsValid() { return Wire().Valid() && Profile().Valid(); }
    static unsigned int Digest() { return Wire().Digest(); }
    static int ServerLevelCap() { return ReportedCap(); } // 0 = no cap received

    // Received EXP must follow server rules even if a display setting differs.
    static int ExperienceCap() { return Wire().value[LevelLimits::Player]; }
    static int PetExperienceCap() { return Wire().value[LevelLimits::Pet]; }
    static int PlayerLevelCap() { return Profile().value[LevelLimits::Player]; }
    static int MasteryLevelCap() { return Profile().value[LevelLimits::Mastery]; }
    static int SkillLearnCap() { return Profile().value[LevelLimits::Skill]; }
    static int PetLevelCap() { return Profile().value[LevelLimits::Pet]; }
    static int ChineseMasteryTotal() { return Profile().value[LevelLimits::China]; }
    static int EuropeanMasteryTotal() { return Profile().value[LevelLimits::Europe]; }
    static int EuropeanFactor() { return Profile().value[LevelLimits::Factor]; }
    static int JobLevelCap() { return Profile().value[LevelLimits::Job]; }
    static int GuildLevelCap() { return Profile().value[LevelLimits::Guild]; }
    static int PartyMinLevel() { return Profile().value[LevelLimits::Party]; }
    static int GuildCreateMinLevel() { return Profile().value[LevelLimits::CreateGuild]; }
    static int JobJoinMinLevel() { return Profile().value[LevelLimits::JoinJob]; }
    static int StudentGraduation() { return Profile().value[LevelLimits::Graduate]; }
    static int AssistantGraduation() { return Profile().value[LevelLimits::Mentor]; }
    static int PvpMinLevel() { return Profile().value[LevelLimits::Pvp]; }
    static int DeathPenaltyAbove() { return Profile().value[LevelLimits::Death]; }
    static int FreeReviveThrough() { return Profile().value[LevelLimits::Revive]; }
    static int TeleportUpperThreshold() { return Profile().value[LevelLimits::Teleport]; }
    static int TeleportLowerThreshold() { return Profile().value[LevelLimits::Free]; }
    static int BattleArenaMinLevel() { return Profile().value[LevelLimits::Arena]; }
    static int FlagWorldMinLevel() { return Profile().value[LevelLimits::Flag]; }
    static int AssociationMinLevel() { return Profile().value[LevelLimits::Association]; }

    // Effective rules may differ from the configured numbers in the legacy profile.
    static int MasteryLimit(int level) { return Profile().MasteryLimit(level); }
    static int EuropeanLimit(int level) { return Profile().EuropeanLimit(level); }
    static bool LegacySkill() { return Profile().LegacySkill(); }
    static bool AllowsSkill(int id,int required) { return Profile().AllowsSkill(id,required); }

    static void Load()
    {
        ReportedCap()=0;
        LevelLimits::Profile next;
        const std::string dir=LevelLimits::Directory();
        if (!LevelLimits::Read(dir,next))
        {
            next.revision=-1;
            ClientLog_Write(CLOG_ERR,"LevelLimits","Cannot read or validate %sLevelLimits.dat",dir.c_str());
        }
        LevelLimits::Current()=next;
        if (next.revision>=0)
        {
            ApplySourceLimits(next);
            if (!next.Valid())
            {
                ClientLog_Write(CLOG_ERR,"LevelLimits","Invalid source limits in CClientLevelLimits.h");
                next=LevelLimits::Profile();
                next.revision=-1;
            }
        }
        Local()=next;
    }

    template<class Manager>
    static bool ValidateMedia(Manager& data)
    {
        if (!IsValid()) return false;
        if (IsCustom())
        {
            int hash=0;
            for (int i=1;i<=ExperienceCap();++i)
            {
                const SLevelRecord* row=data.GetLevelData((BYTE)i);
                if (!row || row->byLvl!=i || row->nExp_C<=0 || row->nExp_M<0)
                {
                    ClientLog_Write(CLOG_ERR,"LevelLimits","Invalid Media leveldata row %d, revision=%d",i,Revision());
                    Local().revision=-1;
                    return false;
                }
                hash=LevelLimits::AddReference(hash,row->nExp_C,row->nExp_M);
            }
            if (hash!=Profile().reference)
            {
                ClientLog_Write(CLOG_ERR,"LevelLimits","Media mismatch revision=%d expected=%d actual=%d",
                                Revision(),Profile().reference,hash);
                Local().revision=-1;
                return false;
            }
        }
        LogProfile();
        return true;
    }

    static void LogProfile()
    {
        ClientLog_Write(CLOG_INFO,"LevelLimits","source=%s revision=%d custom=%d valid=%d digest=%08X EUatCap=%d",
                        Revision()==0?"defaults":"LevelLimits.dat",
                        Revision(),IsCustom(),IsValid(),Digest(),EuropeanLimit(PlayerLevelCap()));
        for (int i=0;i<LevelLimits::Count;++i)
            ClientLog_Write(CLOG_INFO,"LevelLimits","%s=%d (default=%d profile=%d)%s",
                            LevelLimits::specs[i].label,Profile().value[i],LevelLimits::specs[i].initial,
                            Wire().value[i],Profile().value[i]!=Wire().value[i]?" source override":"");
    }

    static void ObserveServerCap(BYTE cap)
    {
        ReportedCap()=cap;
        ClientLog_Write(cap && cap!=PlayerLevelCap()?CLOG_WARN:CLOG_INFO,"LevelLimits",
                        "0x34A6 server=%d client=%d revision=%d status=%s",cap,PlayerLevelCap(),Revision(),
                        !cap?"unknown":cap==PlayerLevelCap()?"match":"mismatch");
    }

    template<class Stream>
    static void WriteJoinProfile(Stream& msg)
    {
        if (IsCustom() && IsValid())
            msg << (DWORD)LevelLimits::Format << (DWORD)Revision() << (DWORD)Digest();
    }
};
