#pragma once

#include <string>
#include "SilkroadOnline/ItemLinkCommon.h"

namespace GlobalItemLink
{
    using namespace ItemLinkCommon;
    const int MaxBody = 1 + MaxLinksPerMessage * (11 + MaxSnapshotBytes) + 5 + 64 + MaxChatBytes;

    // The existing shard relay copies two zero-terminated strings. Carry the binary
    // B504 body in the second string using consistent overhead byte stuffing (COBS).
    inline std::string Encode(const unsigned char* data, size_t size)
    {
        std::string out("\036IL1");
        size_t code = out.size();
        out += char(1);
        for (size_t i = 0; i < size; ++i)
        {
            if (data[i])
                out += char(data[i]);
            if (!data[i] || out.size() - code == 255)
            {
                out[code] = char(out.size() - code);
                code = out.size();
                out += char(1);
            }
        }
        out[code] = char(out.size() - code);
        return out;
    }

    inline bool Decode(const std::string& encoded, std::string& out)
    {
        out.clear();
        if (encoded.compare(0, 4, "\036IL1") != 0)
            return false;
        for (size_t i = 4; i < encoded.size(); )
        {
            const unsigned int code = (unsigned char)encoded[i++];
            if (!code || code - 1 > encoded.size() - i)
                return false;
            out.append(encoded, i, code - 1);
            i += code - 1;
            if (code != 255 && i < encoded.size())
                out += char(0);
            if (out.size() > MaxBody)
                return false;
        }
        return !out.empty();
    }

    template<class Owner, class Cache>
    bool Validate(Owner* owner, Cache& cache, const std::string& text, Serial* ids, unsigned char& count)
    {
        count = 0;
        if (text.empty() || text.size() > MaxChatBytes)
            return false;
        const char* p = text.c_str();
        const char* end = p + text.size();
        bool content = false;
        while (p < end)
        {
            if (*p != TokenDelimiterA)
            {
                if ((unsigned char)*p < 32)
                    return false;
                if (*p++ != ' ')
                    content = true;
                continue;
            }
            ++p;
            Serial id, ref;
            if (!Enabled || count == MaxLinksPerMessage || !ReadNumber(p, end, ':', id) ||
                !ReadNumber(p, end, TokenDelimiterA, ref) || ref > 0xffffffffui64 ||
                !cache.OwnsLink(owner, id, (unsigned long)ref))
                return false;
            ids[count++] = id;
        }
        return content || count != 0;
    }
}
