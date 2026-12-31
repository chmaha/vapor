#include "pack.h"
#include <array>
#include <cstring>
#include <stdexcept>

namespace pack
{
namespace
{
constexpr char kMagic[] = "IRPACK01";

template <typename T> void put (Bytes& out, T v)
{
    uint64_t u = 0;
    std::memcpy (&u, &v, sizeof (T));
    for (size_t i = 0; i < sizeof (T); ++i) out.push_back ((uint8_t) (u >> (8 * i)));
}

void text (Bytes& out, const std::string& s) { put (out, (uint16_t) s.size()); out.insert (out.end(), s.begin(), s.end()); }

struct Reader
{
    const uint8_t* p;
    size_t left;
    bool ok = true;
    template <typename T> T get()
    {
        T v {};
        if (left < sizeof (T)) { ok = false; left = 0; return v; }
        std::memcpy (&v, p, sizeof (T));
        skip (sizeof (T));
        return v;
    }
    void skip (size_t n) { if (n > left) { ok = false; n = left; } p += n; left -= n; }
    std::string text() { const size_t n = get<uint16_t>(); if (n > left) { ok = false; return {}; } std::string s ((const char*) p, n); skip (n); return s; }
};

struct Block { std::string kind; Bytes content; bool ok = false; };

Block readBlock (std::istream& in, uint64_t left)
{
    Block b;
    uint8_t head[16];
    if (left < 16 || ! in.read ((char*) head, 16)) return b;
    b.kind.assign ((const char*) head, 4);
    Reader r { head + 4, 12 };
    const auto length = r.get<uint64_t>();
    const auto sum = r.get<uint32_t>();
    if (length > left - 16 || length > (1ull << 32)) return b;
    b.content.resize ((size_t) length);
    if (! in.read ((char*) b.content.data(), (std::streamsize) length)) return b;
    b.ok = crc32 (b.content.data(), b.content.size()) == sum;
    return b;
}
}

uint32_t crc32 (const uint8_t* p, size_t n, uint32_t c)
{
    static const auto table = [] {
        std::array<uint32_t, 256> t {};
        for (uint32_t i = 0; i < 256; ++i) { uint32_t v = i; for (int b = 0; b < 8; ++b) v = (v >> 1) ^ ((v & 1) != 0 ? 0xedb88320u : 0u); t[i] = v; }
        return t;
    }();
    c = ~c;
    for (size_t i = 0; i < n; ++i) c = table[(c ^ p[i]) & 255] ^ (c >> 8);
    return ~c;
}

Bytes Settings::bytes() const
{
    Bytes b;
    put (b, data); put (b, codec); put (b, rate); put (b, takes); put (b, (uint8_t) 4); put (b, programs);
    return b;
}

Bytes Entry::bytes() const
{
    Bytes b;
    text (b, name);
    for (float v : { gain, early, late, master }) put (b, v);
    for (const auto& t : takes)
        for (const auto* part : { &t.head, &t.tail })
        {
            put (b, (uint32_t) (part == &t.head ? t.headFrames : t.tailFrames));
            put (b, (uint32_t) part->size());
            b.insert (b.end(), part->begin(), part->end());
        }
    return b;
}

// ---- writing

Writer::Writer (std::filesystem::path to, const Settings& s) : target (std::move (to)), part (target), settings (s) { part += ".part"; }

bool Writer::open (bool restart, std::string& problem)
{
    namespace fs = std::filesystem;
    std::error_code error;
    if (restart || (fs::exists (part, error) && fs::file_size (part, error) < 24 + settings.bytes().size())) fs::remove (part, error);
    if (fs::exists (part))
    {
        const uint64_t size = fs::file_size (part);
        {
            std::ifstream in (part, std::ios::binary);
            char magic[8] {};
            in.read (magic, 8);
            auto head = readBlock (in, size < 8 ? 0 : size - 8);
            if (std::memcmp (magic, kMagic, 8) != 0 || ! head.ok || head.kind != "HEAD" || head.content != settings.bytes())
            {
                problem = "An unfinished pack made with different settings is in the way:\n  " + part.string() + "\nAdd --restart to replace it, or choose another folder.";
                return false;
            }
            position = 8 + 16 + head.content.size();
            while (true)
            {
                auto b = readBlock (in, size - position);
                if (! b.ok || b.kind != "PROG") break;
                Reader r { b.content.data(), b.content.size() };
                index.emplace_back (r.text(), position);
                position += 16 + b.content.size();
            }
        }
        fs::resize_file (part, position);
        file.open (part, std::ios::binary | std::ios::in | std::ios::out);
        file.seekp ((std::streamoff) position);
    }
    else
    {
        file.open (part, std::ios::binary | std::ios::out | std::ios::trunc);
        file.write (kMagic, 8);
        position = 8;
        if (file) block ("HEAD", settings.bytes());
    }
    if (! file) { problem = "Cannot write to " + part.string(); return false; }
    return true;
}

bool Writer::has (const std::string& name) const
{
    for (const auto& e : index) if (e.first == name) return true;
    return false;
}

void Writer::block (const char* kind, const Bytes& content)
{
    Bytes head (kind, kind + 4);
    put (head, (uint64_t) content.size());
    put (head, crc32 (content.data(), content.size()));
    file.write ((const char*) head.data(), (std::streamsize) head.size());
    file.write ((const char*) content.data(), (std::streamsize) content.size());
    file.flush();
    if (! file) throw std::runtime_error ("Writing failed. Is the disk full?\n  " + part.string());
    position += head.size() + content.size();
}

void Writer::add (const std::string& name, const Bytes& content)
{
    index.emplace_back (name, position);
    block ("PROG", content);
}

void Writer::finish (const Bytes& description)
{
    Bytes list;
    for (const auto& e : index) { put (list, e.second); text (list, e.first); }
    const uint64_t at = position;
    block ("INDX", list);
    if (! description.empty()) block ("META", description);
    Bytes foot;
    put (foot, at);
    foot.insert (foot.end(), kMagic, kMagic + 8);
    file.write ((const char*) foot.data(), (std::streamsize) foot.size());
    file.close();
    if (! file) throw std::runtime_error ("Writing failed. Is the disk full?\n  " + part.string());
    const auto result = check (part);
    if (! result.ok) throw std::runtime_error ("The finished pack did not pass its check: " + result.problem);
    std::filesystem::rename (part, target);
}

// ---- checking

Report check (const std::filesystem::path& path)
{
    Report out;
    std::error_code error;
    out.size = std::filesystem::file_size (path, error);
    std::ifstream in (path, std::ios::binary);
    const auto fail = [&] (const std::string& why) { out.problem = why; return out; };
    if (error || ! in) return fail ("the file cannot be opened");
    char magic[8] {};
    if (out.size < 56 || ! in.read (magic, 8) || std::memcmp (magic, kMagic, 8) != 0) return fail ("this is not an .irpack file");
    uint64_t at = 8;
    const uint64_t end = out.size - 16;
    auto head = readBlock (in, end - at);
    if (! head.ok || head.kind != "HEAD") return fail ("the header is damaged");
    Reader h { head.content.data(), head.content.size() };
    h.get<uint32_t>();
    if (h.get<uint8_t>() != 1) return fail ("it needs a newer version of vapor");
    out.codec = "FLAC";
    out.rate = (int) h.get<uint32_t>();
    out.takes = h.get<uint8_t>();
    h.get<uint8_t>();
    const int expected = h.get<uint16_t>();
    at += 16 + head.content.size();
    std::vector<std::pair<std::string, uint64_t>> found;
    while (true)
    {
        auto b = readBlock (in, end - at);
        if (! b.ok) return fail ("damaged after program " + std::to_string (out.programs));
        if (b.kind == "INDX")
        {
            Reader r { b.content.data(), b.content.size() };
            for (const auto& f : found) { const auto p = r.get<uint64_t>(); if (p != f.second || r.text() != f.first) return fail ("the index does not match"); }
            if (! r.ok || r.left != 0 || out.programs != expected) return fail ("programs are missing");
            uint8_t foot[16];
            uint64_t last = at + 16 + b.content.size();
            if (last < end)
            {
                const auto about = readBlock (in, end - last);
                if (! about.ok || about.kind != "META") return fail ("the description is damaged");
                last += 16 + about.content.size();
                out.described = true;
            }
            if (last != end || ! in.read ((char*) foot, 16) || std::memcmp (foot + 8, kMagic, 8) != 0) return fail ("the ending is damaged");
            Reader f { foot, 8 };
            if (f.get<uint64_t>() != at) return fail ("the ending is damaged");
            out.ok = true;
            return out;
        }
        Reader r { b.content.data(), b.content.size() };
        found.emplace_back (r.text(), at);
        r.skip (16);
        for (int i = 0; i < 2 * out.takes; ++i) { r.get<uint32_t>(); r.skip (r.get<uint32_t>()); }
        if (b.kind != "PROG" || ! r.ok || r.left != 0) return fail ("damaged at program " + found.back().first);
        ++out.programs;
        at += 16 + b.content.size();
    }
}
}
