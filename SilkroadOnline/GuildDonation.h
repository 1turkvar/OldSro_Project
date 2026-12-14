#ifndef SRO_GUILD_DONATION_H
#define SRO_GUILD_DONATION_H
#include <limits.h>

namespace GuildDonation {
enum Result { Accepted, Invalid, NotEnoughSP, GuildFull, MemberFull, AboveLimit };

inline int Capacity(int sp, int guild, int member)
{
    if (sp < 0 || guild < 0 || member < 0) return 0;
    int room = INT_MAX - guild;
    if (room > INT_MAX - member) room = INT_MAX - member;
    return sp < room ? sp : room;
}

// Parse the complete input before narrowing it to the four-byte wire field.
inline bool Parse(const wchar_t* text, int& value)
{
    value = 0;
    if (!text || !*text) return false;
    int n = 0;
    for (; *text; ++text) {
        if (*text < L'0' || *text > L'9') return false;
        int digit = *text - L'0';
        if (n > (INT_MAX - digit) / 10) return false;
        n = n * 10 + digit;
    }
    value = n;
    return n > 0;
}

inline Result Check(unsigned int amount, int sp, int guild, int member)
{
    if (!amount || amount > INT_MAX || sp < 0 || guild < 0 || member < 0) return Invalid;
    if (guild == INT_MAX) return GuildFull;
    if (member == INT_MAX) return MemberFull;
    if (amount > (unsigned int)sp) return NotEnoughSP;
    if (amount > (unsigned int)Capacity(sp, guild, member)) return AboveLimit;
    return Accepted;
}
}
#endif
