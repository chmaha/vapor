#pragma once
#include "encode.h"
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

// ---- .irpack, little-endian
// "IRPACK01"
// blocks: 4 letters, u64 length, u32 CRC-32 of the content, content
//   HEAD  u32 CRC-32 of the data file, u8 codec (1 FLAC), u32 rate, u8 takes, u8 channels (LL LR RL RR), u16 programs
//   PROG  u16 length + name "Bank/NN Name", f32 gain, f32 early, f32 late, f32 master (dB), then per take: head, tail;
//         each u32 frames, u32 bytes, FLAC stream
//   INDX  per program: u64 position of its PROG block, u16 length + name
//   META  optional: the description of the set, u32 JSON length + zlib JSON
// u64 position of INDX, "IRPACK01"
// gain turns the stored samples into filter coefficients at the file's rate (stored x 10^(gain / 20)).
// early and late at -20 dB mean off.

namespace pack
{
using encode::Bytes;

struct Settings { uint32_t data = 0; uint8_t codec = 1; uint32_t rate = 48000; uint8_t takes = 8; uint16_t programs = 0; Bytes bytes() const; };

struct Take { int headFrames = 0, tailFrames = 0; Bytes head, tail; };

struct Entry { std::string name; float gain = 0, early = 0, late = 0, master = 0; std::vector<Take> takes; Bytes bytes() const; };

uint32_t crc32 (const uint8_t* p, size_t n, uint32_t c = 0);

class Writer
{
public:
    Writer (std::filesystem::path target, const Settings& settings);
    bool open (bool restart, std::string& problem);
    bool has (const std::string& name) const;
    void add (const std::string& name, const Bytes& content);
    void finish (const Bytes& description = {});
    uint64_t size() const { return position; }

private:
    void block (const char* kind, const Bytes& content);
    std::filesystem::path target, part;
    Settings settings;
    std::fstream file;
    uint64_t position = 0;
    std::vector<std::pair<std::string, uint64_t>> index;
};

struct Report { bool ok = false; std::string problem, codec; int programs = 0, takes = 0, rate = 0; bool described = false; uint64_t size = 0; };
Report check (const std::filesystem::path& file);
}
