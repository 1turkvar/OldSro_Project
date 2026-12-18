#pragma once

#include <map>
#include <stdlib.h>

// Main game thread only. The SQL worker never accesses the pool or the tickets.
class CTacticsBudget
{
    struct Ticket
    {
        DWORD slots;
        DWORD character;
    };
    typedef std::map<const void*, Ticket> Tickets;
    Tickets m_jobs;
    DWORD m_pending;

public:
    CTacticsBudget() : m_pending(0) {}

    static DWORD ReadCount(const char* text, DWORD fallback, DWORD low, DWORD high)
    {
        if (!text || !*text)
            return fallback;
        char* end = NULL;
        long value = strtol(text, &end, 10);
        if (end == text)
            return fallback;
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
            ++end;
        if (*end)
            return fallback;
        if (value < (long)low)
            return low;
        return (DWORD)value > high ? high : (DWORD)value;
    }

    bool CanSpawn(DWORD available, DWORD reserve, bool player) const
    {
        return available > m_pending && (player || available > reserve);
    }

    bool Hold(const void* job, DWORD character, DWORD slots, DWORD available)
    {
        if (!job || !character || !slots || available < m_pending || slots > available - m_pending)
            return false;
        Ticket ticket = {slots, character};
        if (!m_jobs.insert(Tickets::value_type(job, ticket)).second)
            return false;
        m_pending += slots;
        return true;
    }

    DWORD Release(const void* job)
    {
        Tickets::iterator it = m_jobs.find(job);
        if (it == m_jobs.end())
            return 0;
        DWORD character = it->second.character;
        m_pending -= it->second.slots;
        m_jobs.erase(it);
        return character;
    }
};
