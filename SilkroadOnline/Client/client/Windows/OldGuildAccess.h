#pragma once
#include "OldGuildRules.h"
#include "CCharacterDependentData.h"
#include "CICPlayer.h"
#include "SGuildInfo.h"
#include "SGuildMember.h"
#include "CUIWindowSwitch.h"
namespace OldGuild
{
    inline Member Local()
    {
        Member result;
        if(!g_pLocalPlayer || !g_charDependentData.IsGuildByte04Set()) return result;
        const SGuildInfo* guild=g_charDependentData.GetGuild();
        const SGuildMember* me=g_charDependentData.FindGuildMemberByName(g_pLocalPlayer->GetCharName());
        if(!guild || !me) return result;
        result.guild=guild->dwGuildId;
        result.self=me->dwMemberId;
        result.rights=me->dwGrantRights;
        result.master=g_charDependentData.IsGuildMaster(g_pLocalPlayer->GetCharName());
        result.level=guild->byLevel;
        return result;
    }
    inline bool Exists(DWORD id){return id && g_charDependentData.FindGuildMember(id)!=NULL;}
}
