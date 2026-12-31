#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "inflate.h"

namespace vapor
{
struct SetInfo
{
    static constexpr size_t kTail = 24;
    static constexpr uint32_t kLargest = 1u << 26;

    size_t soundBytes = 0;
    bool damaged = false;
    std::string json;

    static uint32_t checksum (const uint8_t* p, size_t n)
    {
        static const auto table = [] {
            std::array<uint32_t, 256> t {};
            for (uint32_t i = 0; i < 256; ++i)
            {
                uint32_t v = i;
                for (int b = 0; b < 8; ++b) v = (v >> 1) ^ ((v & 1) != 0 ? 0xedb88320u : 0u);
                t[i] = v;
            }
            return t;
        }();
        uint32_t c = ~0u;
        for (size_t i = 0; i < n; ++i) c = table[(c ^ p[i]) & 255] ^ (c >> 8);
        return ~c;
    }

    static uint32_t number (const uint8_t* p) { return (uint32_t) p[0] | (uint32_t) p[1] << 8 | (uint32_t) p[2] << 16 | (uint32_t) p[3] << 24; }

    static size_t packedBytes (const uint8_t* tail)
    {
        return std::memcmp (tail + 12, "VSETINFO", 8) == 0 ? (size_t) number (tail) : 0;
    }

    static bool unpack (const uint8_t* packed, size_t size, uint32_t length, std::string& text)
    {
        std::vector<uint8_t> raw;
        if (length == 0 || length > kLargest || ! Inflate::zlib (packed, size, raw, length)) return false;
        text.assign ((const char*) raw.data(), raw.size());
        return true;
    }

    static SetInfo find (const uint8_t* data, size_t size)
    {
        SetInfo found;
        found.soundBytes = size;
        if (size < kTail + 14) return found;
        const uint8_t* tail = data + size - kTail;
        const size_t packed = packedBytes (tail);
        if (packed == 0) return found;
        found.damaged = true;
        if (packed > size - kTail - 14) return found;
        const uint8_t* from = tail - packed;
        if (checksum (data, size - 16) != number (tail + 8)) return found;
        found.soundBytes = size - kTail - packed;
        found.damaged = ! unpack (from, packed, number (tail + 4), found.json);
        return found;
    }
};
}
