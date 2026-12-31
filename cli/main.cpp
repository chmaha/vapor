#include "vapor.h"
#include "setinfo.h"
#include "pack.h"
#include "presets.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <csignal>
#include <cstdio>
#include <iostream>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <thread>
#ifdef _WIN32
 #define NOMINMAX
 #include <io.h>
 #include <windows.h>
#else
 #include <unistd.h>
#endif

namespace fs = std::filesystem;
using encode::Bytes;

namespace
{
enum class Kind { pack, quad, mono, x42 };
struct Format { const char* id; const char* title; Kind kind; };
constexpr Format kFormats[] = {
    { "pack", "IR pack, all eight takes in one .irpack file", Kind::pack },
    { "quad", "True stereo files for other convolvers (4 channels: LL LR RL RR)", Kind::quad },
    { "mono", "Mono-to-stereo files for other convolvers (2 channels)", Kind::mono },
    { "x42", "Presets for the x42 convolver (one LV2 folder)", Kind::x42 },
};
constexpr double kPackPeak = 0.966;

struct Options
{
    std::string data, set, format, out, container = "flac";
    std::vector<std::string> banks, programs;
    int rate = 48000, jobs = 0;
    bool all = false, restart = false, yes = false, list = false, help = false, scan = false;
    std::string check;
};

std::atomic<int> stopping { 0 };
void onSignal (int) { if (++stopping > 1) std::_Exit (130); }

// ---- terminal

struct Terminal
{
    bool live = false, colour = false;
    Terminal()
    {
#ifdef _WIN32
        SetConsoleOutputCP (CP_UTF8);
        live = _isatty (_fileno (stdout)) != 0;
        DWORD mode = 0;
        const HANDLE h = GetStdHandle (STD_OUTPUT_HANDLE);
        if (live) live = GetConsoleMode (h, &mode) && SetConsoleMode (h, mode | 0x0004);
#else
        const char* term = std::getenv ("TERM");
        live = isatty (STDOUT_FILENO) != 0 && term != nullptr && std::string (term) != "dumb";
#endif
        colour = live && std::getenv ("NO_COLOR") == nullptr;
    }
    std::string paint (const char* code, const std::string& s) const { return colour ? std::string ("\x1b[") + code + "m" + s + "\x1b[0m" : s; }
    std::string strong (const std::string& s) const { return paint ("1", s); }
    std::string accent (const std::string& s) const { return paint ("36", s); }
    std::string faint (const std::string& s) const { return paint ("2", s); }
    std::string good (const std::string& s) const { return paint ("32", s); }
    std::string bad (const std::string& s) const { return paint ("31", s); }
} terminal;

std::string sizeText (double bytes)
{
    char t[32];
    if (bytes >= 1e9) std::snprintf (t, sizeof t, "%.1f GB", bytes / 1e9);
    else std::snprintf (t, sizeof t, "%.0f MB", std::max (bytes / 1e6, 1.0));
    return t;
}

std::string timeText (double seconds)
{
    const int s = (int) std::lround (seconds);
    char t[32];
    if (s >= 3600) std::snprintf (t, sizeof t, "%d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
    else std::snprintf (t, sizeof t, "%d:%02d", s / 60, s % 60);
    return t;
}

std::string bankOf (const std::string& name) { return name.substr (0, name.find ('/')); }

std::string spaced (const std::string& bank)
{
    std::string out;
    for (char c : bank) { if (c >= '0' && c <= '9' && ! out.empty() && out.back() != ' ') out += ' '; out += c; }
    return out;
}

std::string shown (const std::string& name)
{
    const auto slash = name.find ('/');
    const auto title = name.substr (slash + 1);
    return spaced (name.substr (0, slash)) + " · " + (title.size() > 3 && title[2] == ' ' ? title.substr (3) : title);
}

std::string lower (std::string s) { for (auto& c : s) c = (char) std::tolower ((unsigned char) c); return s; }

class Progress
{
public:
    Progress (int programCount, double totalWork, int finishedBefore) : count (programCount), done (finishedBefore), total (std::max (totalWork, 1e-9)) {}

    void begin (const std::string& name)
    {
        std::lock_guard<std::mutex> lk (lock);
        current = name;
        draw (false);
    }
    void step (double work, uint64_t bytes)
    {
        std::lock_guard<std::mutex> lk (lock);
        worked += work; size = bytes;
        draw (false);
    }
    void finished (const std::string& name, uint64_t bytes)
    {
        std::lock_guard<std::mutex> lk (lock);
        ++done; size = bytes;
        if (! terminal.live) { std::printf ("%d / %d  %s\n", done, count, shown (name).c_str()); std::fflush (stdout); }
        draw (true);
    }
    void clear()
    {
        std::lock_guard<std::mutex> lk (lock);
        if (terminal.live && drawn) std::printf ("\x1b[5A\x1b[J");
        drawn = false;
        std::fflush (stdout);
    }
    double seconds() const { return std::chrono::duration<double> (std::chrono::steady_clock::now() - start).count(); }
    int programsDone() const { return done; }

private:
    void draw (bool now)
    {
        if (! terminal.live || stopping > 1) return;
        const double t = seconds();
        if (! now && drawn && t - last < 0.1) return;
        last = t;
        const double share = std::min (worked / total, 1.0);
        constexpr int width = 32;
        const int full = (int) std::lround (share * width);
        std::string bar, rest;
        for (int i = 0; i < width; ++i) (i < full ? bar : rest) += i < full ? "█" : "░";
        if (drawn) std::printf ("\x1b[5A\x1b[J");
        std::printf ("\n  %s%s  %s  %d / %d programs\n", terminal.accent (bar).c_str(), terminal.faint (rest).c_str(), terminal.strong (std::to_string ((int) std::floor (share * 100)) + "%").c_str(), done, count);
        std::printf ("  Now   %s\n", shown (current).c_str());
        const std::string left = stopping ? "stopping after the current work ..." : t < 3 || share < 0.005 ? "working out how long is left ..." : "about " + timeText (t / share * (1 - share)) + " left";
        std::printf ("  Time  %s so far, %s\n", timeText (t).c_str(), left.c_str());
        std::printf ("  Size  %s   %s\n", sizeText ((double) size).c_str(), terminal.faint ("Ctrl+C stops; run the same again to carry on").c_str());
        std::fflush (stdout);
        drawn = true;
    }

    std::mutex lock;
    int count, done;
    double total, worked = 0, last = -1;
    uint64_t size = 0;
    std::string current;
    bool drawn = false;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
};

// ---- options

const char* kHelp = R"(Vapor generates reverb impulse responses from its own data files.
Vapor7 is modelled on the Bricasti M7, Vapor480 on the Lexicon 480L and Vapor960 on the
Lexicon 960L. Vapor6000 is in the vein of the TC Electronic System 6000, and VaporVelvet is
inspired by the sound of classic Lexicon hardware. VaporImpossible holds spaces that could not
exist, designed from scratch. VaporHalls is built from published measurements of real buildings.
VaporPlaces is modelled on recordings from OpenAIR, www.openairlib.net (CC BY 4.0; credits in the
manual). Vapor is not affiliated with or endorsed by
Bricasti Design, Lexicon, Harman, TC Electronic or Music Tribe.

  vapor                                  asks what to make
  vapor --set Vapor480 --format quad --all                   a whole set, no questions
  vapor --set Vapor7 --format mono --bank Halls1             one bank
  vapor --format quad --program "West Church"                one program
  vapor --set Vapor7 --format quad --bank Halls1 --program "Large Hall"
                                                             one program of one bank
  vapor --list                           list the programs
  vapor --check Vapor7.irpack            check a finished pack

  --format F      pack   one .irpack file (FLAC inside), all 8 takes; VaporVisor plays them all,
                         Sublime7 plays Vapor7's
                  quad   true stereo, 4 channels (LL LR RL RR)
                  mono   mono to stereo, 2 channels
                  x42    an LV2 folder of presets for the x42 Zero Config Convolver
  --all           every program
  --bank B        every program of a bank (repeat for more)
  --program P     programs whose name contains P (repeat for more); with --bank, only from that bank
  --out FOLDER    where to write (default: "Vapor" in this folder)
  --files F       flac or wav, for quad, mono and x42 (default: flac)
  --rate R        44100, 48000, 88200 or 96000 (default: 48000)
  --jobs N        reverbs to generate at once (default: a quarter of the processor's
                  threads; more is usually slower, as memory becomes the limit)
  --set NAME      which set, such as Vapor7, or all; without it, --bank and --program look in
                  every set, and --all asks
  --data FILE     data file (default: the .irdata files beside this program)
  --restart       start again instead of carrying on
  --yes           do not ask before starting
)";

bool parse (int argc, char** argv, Options& o, std::string& problem)
{
    for (int i = 1; i < argc; ++i)
    {
        const std::string a = argv[i];
        const auto value = [&] (std::string& to) { if (i + 1 >= argc) { problem = a + " needs a value after it."; return false; } to = argv[++i]; return true; };
        const auto number = [&] (int& to) {
            std::string v;
            if (! value (v)) return false;
            try { size_t used = 0; to = std::stoi (v, &used); if (used == v.size()) return true; } catch (const std::exception&) {}
            problem = a + " needs a number, not \"" + v + "\".";
            return false;
        };
        std::string v;
        if (a == "--help" || a == "-h") o.help = true;
        else if (a == "--list") o.list = true;
        else if (a == "--all") o.all = true;
        else if (a == "--restart") o.restart = true;
        else if (a == "--yes" || a == "-y") o.yes = true;
        else if (a == "--scan-peak") o.scan = true;
        else if (a == "--format") { if (! value (o.format)) return false; }
        else if (a == "--out") { if (! value (o.out)) return false; }
        else if (a == "--files") { if (! value (o.container)) return false; }
        else if (a == "--set") { if (! value (o.set)) return false; }
        else if (a == "--data") { if (! value (o.data)) return false; }
        else if (a == "--check") { if (! value (o.check)) return false; }
        else if (a == "--bank") { if (! value (v)) return false; o.banks.push_back (v); }
        else if (a == "--program") { if (! value (v)) return false; o.programs.push_back (v); }
        else if (a == "--rate") { if (! number (o.rate)) return false; }
        else if (a == "--jobs") { if (! number (o.jobs)) return false; }
        else { problem = "Unknown option " + a + ". Try --help."; return false; }
    }
    if (o.rate != 44100 && o.rate != 48000 && o.rate != 88200 && o.rate != 96000) { problem = "--rate must be 44100, 48000, 88200 or 96000."; return false; }
    if (o.container != "wav" && o.container != "flac") { problem = "--files must be flac or wav."; return false; }
    if (! o.format.empty() && std::none_of (std::begin (kFormats), std::end (kFormats), [&] (const Format& f) { return o.format == f.id; }))
    { problem = "--format must be pack, quad, mono or x42."; return false; }
    return true;
}

Bytes readFile (const fs::path& p)
{
    std::ifstream in (p, std::ios::binary);
    return Bytes (std::istreambuf_iterator<char> (in), {});
}

std::vector<fs::path> findData (const Options& o, const char* self, std::string& problem)
{
    if (! o.data.empty()) return { o.data };
    std::error_code error;
    auto exe = fs::canonical ("/proc/self/exe", error);
    if (error) exe = fs::absolute (self, error);
    std::map<std::string, fs::path> sets;
    for (const auto& folder : { exe.parent_path(), exe.parent_path() / "data", fs::current_path() })
        for (fs::directory_iterator it (folder, error), end; ! error && it != end; it.increment (error))
            if (lower (it->path().extension().string()) == ".irdata") sets.emplace (lower (it->path().stem().string()), it->path());
    if (sets.empty()) problem = "No data file, such as Vapor7.irdata, was found. Keep it beside this program, or name it with --data.";
    if (! o.set.empty() && lower (o.set) != "all")
    {
        const auto found = sets.find (lower (o.set));
        if (found != sets.end()) return { found->second };
        problem = "The data file " + o.set + ".irdata was not found. Keep it beside this program.";
        return {};
    }
    std::vector<fs::path> out;
    for (const auto& [name, path] : sets) out.push_back (path);
    return out;
}

std::vector<int> choose (const vapor::Generator& g, const Options& o, std::string& problem)
{
    const auto bare = [] (std::string s) { s = lower (s); s.erase (std::remove (s.begin(), s.end(), ' '), s.end()); return s; };
    std::set<int> inBanks, picked;
    for (const auto& b : o.banks)
    {
        const size_t before = inBanks.size();
        for (int i = 0; i < g.size(); ++i) if (bare (bankOf (g.program (i).name)) == bare (b)) inBanks.insert (i);
        if (inBanks.size() == before) { problem = "There is no bank called \"" + b + "\". Use --list to see them."; return {}; }
    }
    if (o.banks.empty()) for (int i = 0; i < g.size(); ++i) inBanks.insert (i);
    for (const auto& p : o.programs)
    {
        const size_t before = picked.size();
        for (int i : inBanks) if (bare (g.program (i).name).find (bare (p)) != std::string::npos) picked.insert (i);
        if (picked.size() == before) { problem = "No program" + std::string (o.banks.empty() ? "" : " in that bank") + " has \"" + p + "\" in its name. Use --list to see them."; return {}; }
    }
    if (o.programs.empty()) picked = inBanks;
    return { picked.begin(), picked.end() };
}

// ---- menu

bool ask (const std::string& question, std::string& answer)
{
    std::cout << question << std::flush;
    if (! std::getline (std::cin, answer) || stopping) return false;
    while (! answer.empty() && std::isspace ((unsigned char) answer.back())) answer.pop_back();
    while (! answer.empty() && std::isspace ((unsigned char) answer.front())) answer.erase (answer.begin());
    return true;
}

struct Loaded
{
    std::string name;
    vapor::Generator g;
    uint32_t sum = 0;
    Bytes description;
    std::vector<int> chosen;
    std::vector<std::string> banks;
};
using Sets = std::vector<std::unique_ptr<Loaded>>;

bool person()
{
#ifdef _WIN32
    return _isatty (_fileno (stdin)) != 0;
#else
    return isatty (STDIN_FILENO) != 0;
#endif
}

bool pickSets (std::vector<fs::path>& sets)
{
    std::string a;
    std::cout << "\n" << terminal.strong ("Which set?") << "\n\n  " << terminal.accent ("0") << (sets.size() == 2 ? "  Both sets\n" : "  All " + std::to_string (sets.size()) + " sets\n");
    for (size_t i = 0; i < sets.size(); ++i) std::cout << "  " << terminal.accent (std::to_string (i + 1)) << "  " << sets[i].stem().string() << "\n";
    while (true)
    {
        if (! ask ("\nNumber [0]: ", a)) return false;
        if (a.empty() || a == "0") return true;
        if (a.find_first_not_of ("0123456789") == std::string::npos && a.size() < 4 && std::stoi (a) >= 1 && std::stoi (a) <= (int) sets.size())
        {
            sets = { sets[(size_t) std::stoi (a) - 1] };
            return true;
        }
        std::cout << "Please type a number from 0 to " << sets.size() << ".\n";
    }
}

std::string titleOf (const Format& format, bool several)
{
    if (! several) return format.title;
    return format.kind == Kind::pack ? "IR packs (one .irpack file for each set)" : format.kind == Kind::x42 ? "Presets for the x42 convolver (one LV2 folder for each set)" : format.title;
}

bool chooseAll (Sets& sets, const Options& o, std::string& problem)
{
    bool any = false;
    for (auto& set : sets) { set->chosen = choose (set->g, o, problem); any = any || ! set->chosen.empty(); }
    return any;
}

bool menu (Sets& sets, Options& o)
{
    const bool several = sets.size() > 1;
    std::string a;
    std::cout << "\n" << terminal.strong ("What would you like to make?") << "\n\n";
    for (size_t i = 0; i < std::size (kFormats); ++i) std::cout << "  " << terminal.accent (std::to_string (i + 1)) << "  " << titleOf (kFormats[i], several) << "\n";
    while (o.format.empty())
    {
        if (! ask ("\nNumber [1]: ", a)) return false;
        if (a.empty()) a = "1";
        if (a.size() == 1 && a[0] >= '1' && a[0] < '1' + (int) std::size (kFormats)) o.format = kFormats[a[0] - '1'].id;
        else std::cout << "Please type a number from 1 to " << std::size (kFormats) << ".\n";
    }
    struct Bank { Loaded* set; std::string name; int size; };
    std::vector<Bank> banks;
    int total = 0;
    for (auto& set : sets)
    {
        const size_t first = banks.size();
        for (int i = 0; i < set->g.size(); ++i)
        {
            const auto b = bankOf (set->g.program (i).name);
            const auto found = std::find_if (banks.begin() + (std::ptrdiff_t) first, banks.end(), [&] (const Bank& x) { return x.name == b; });
            if (found == banks.end()) banks.push_back ({ set.get(), b, 1 }); else ++found->size;
        }
        total += set->g.size();
    }
    std::cout << "\n" << terminal.strong ("Which programs?") << "\n\n  " << terminal.accent (" 0") << "  All " << total << " programs" << (several ? (sets.size() == 2 ? std::string (" in both sets") : " in " + std::to_string (sets.size()) + " sets") : "") << "\n";
    for (size_t i = 0; i < banks.size(); ++i)
    {
        if (several && (i == 0 || banks[i].set != banks[i - 1].set)) std::cout << "\n  " << terminal.strong (banks[i].set->name) << "\n";
        std::cout << "  " << terminal.accent ((i < 9 ? " " : "") + std::to_string (i + 1)) << "  " << spaced (banks[i].name) << terminal.faint (" (" + std::to_string (banks[i].size) + ")") << "\n";
    }
    while (true)
    {
        if (! ask ("\nNumbers with spaces between them, or part of a program's name [0]: ", a)) return false;
        Options pick;
        std::string problem;
        for (auto& set : sets) { set->banks.clear(); set->chosen.clear(); }
        std::istringstream words (a);
        bool numbers = true;
        if (a.empty() || a == "0") { chooseAll (sets, pick, problem); break; }
        for (std::string w; words >> w;)
        {
            if (w.find_first_not_of ("0123456789") != std::string::npos || w.size() > 3) { numbers = false; break; }
            const int n = std::stoi (w);
            if (n < 1 || n > (int) banks.size()) { numbers = false; break; }
            banks[(size_t) n - 1].set->banks.push_back (banks[(size_t) n - 1].name);
        }
        if (numbers)
        {
            for (auto& set : sets) if (! set->banks.empty()) { pick.banks = set->banks; set->chosen = choose (set->g, pick, problem); }
            break;
        }
        pick.programs = { a };
        if (chooseAll (sets, pick, problem)) break;
        std::cout << "Nothing matches \"" << a << "\". Try again.\n";
    }
    return ! o.out.empty() || ask ("\nFolder to write to [Vapor]: ", o.out);
}

// ---- rendering

struct Job { int program = 0, take = 1; double work = 0; };

struct Store
{
    std::vector<vapor::Pair> takes;
    int missing = 0;
    Bytes ready, second;
    bool done = false;
};

int defaultJobs() { return std::max (2, (int) std::thread::hardware_concurrency() / 4); }

double seconds (const vapor::Program& p)
{
    const auto part = [] (const auto& x) { return x.fs > 0 ? (double) x.frames / x.fs : 0.0; };
    return part (p.head) + part (p.tail);
}

std::vector<const float*> pointers (const vapor::Impulse& x) { return { x.path[0].data(), x.path[1].data(), x.path[2].data(), x.path[3].data() }; }

float peakOf (const vapor::Impulse& x) { float m = 0; for (const auto& p : x.path) for (float v : p) m = std::max (m, std::abs (v)); return m; }

vapor::Impulse toMono (const vapor::Impulse& x)
{
    vapor::Impulse y = x;
    for (size_t c = 0; c < 2; ++c) for (size_t i = 0; i < x.path[c].size(); ++i) y.path[c][i] += x.path[c + 2][i];
    return y;
}

Bytes packEntry (const vapor::Program& p, const std::vector<vapor::Pair>& takes, int rate)
{
    float peak = 0;
    for (const auto& t : takes) peak = std::max ({ peak, peakOf (t.head), peakOf (t.tail) });
    const double trim = std::min (1.0, kPackPeak / std::max (peak, 1e-9f));
    pack::Entry e { p.name, (float) (20 * std::log10 ((double) p.tail.fs / rate / trim)), p.earlyDb, p.lateDb, p.masterDb, {} };
    for (const auto& t : takes)
    {
        pack::Take k { t.head.frames, t.tail.frames, {}, {} };
        for (int part = 0; part < 2; ++part)
        {
            const auto& x = part == 0 ? t.head : t.tail;
            auto& to = part == 0 ? k.head : k.tail;
            to = encode::flac (pointers (x), x.frames, rate, trim);
        }
        e.takes.push_back (std::move (k));
    }
    return e.bytes();
}

void save (const fs::path& to, const Bytes& bytes)
{
    auto temporary = to;
    temporary += ".part";
    fs::create_directories (to.parent_path());
    std::ofstream file (temporary, std::ios::binary);
    file.write ((const char*) bytes.data(), (std::streamsize) bytes.size());
    file.close();
    if (! file) throw std::runtime_error ("Writing failed. Is the disk full?\n  " + to.string());
    fs::rename (temporary, to);
}

const Format& formatOf (const Options& o) { return *std::find_if (std::begin (kFormats), std::end (kFormats), [&] (const Format& f) { return o.format == f.id; }); }

fs::path folderOf (const Options& o) { return o.out.empty() ? fs::path ("Vapor") : fs::path (o.out); }

bool confirm (const Sets& sets, const Options& o, int& result)
{
    const auto& format = formatOf (o);
    const bool packed = format.kind == Kind::pack, x42 = format.kind == Kind::x42;
    const fs::path folder = folderOf (o);
    std::error_code error;
    fs::create_directories (folder, error);
    if (error) { std::cerr << terminal.bad ("Cannot make the folder ") << folder.string() << "\n"; result = 1; return false; }
    double bytes = 0;
    size_t count = 0;
    std::string each;
    for (const auto& set : sets)
    {
        for (int i : set->chosen) bytes += seconds (set->g.program (i)) * (packed ? vapor::kTakes : 1) * o.rate * (packed || o.container == "flac" ? 7.5 : 12.0) * (format.kind == Kind::mono ? 0.5 : x42 ? 1.5 : 1.0);
        count += set->chosen.size();
        each += (each.empty() ? "" : ", ") + set->name + " " + std::to_string (set->chosen.size());
    }
    const auto room = fs::space (folder, error);
    std::cout << "\n  Make      " << titleOf (format, sets.size() > 1) << "\n  Programs  " << count << (sets.size() > 1 ? " (" + each + ")" : "") << "\n  Folder    " << fs::absolute (folder).string() << "\n  Size      about " << sizeText (bytes);
    if (! error) std::cout << terminal.faint (" (" + sizeText ((double) room.available) + " free)");
    std::cout << "\n";
    if (! error && (double) room.available < bytes * 1.1) { std::cerr << terminal.bad ("\nThere is not enough free space there.") << " Choose another folder with --out.\n"; result = 1; return false; }
    std::string a;
    if (o.yes || (ask ("\nStart? [Y/n] ", a) && (a.empty() || lower (a)[0] == 'y'))) return true;
    std::cout << "Nothing was made.\n";
    result = 0;
    return false;
}

int run (const vapor::Generator& g, const Options& o, const std::vector<int>& chosen, uint32_t dataSum, const Bytes& description, const std::string& set)
{
    const auto& format = formatOf (o);
    const bool packed = format.kind == Kind::pack, x42 = format.kind == Kind::x42;
    const int rate = o.rate, takes = packed ? vapor::kTakes : 1;
    const fs::path folder = folderOf (o);
    std::unique_ptr<pack::Writer> writer;
    const fs::path target = folder / (set + ".irpack");
    const fs::path sets = x42 ? folder / (lower (set) + "-ir.lv2") : folder / set / (format.kind == Kind::mono ? "Mono to stereo" : "True stereo"), note = sets / ".vapor";
    const std::string extension = "." + o.container, signature = std::to_string (dataSum) + " " + format.id + " " + std::to_string (rate) + " " + o.container + "\n";
    std::set<int> finished;
    const auto fileFor = [&] (int i) { return sets / fs::u8path (x42 ? presets::title (g.program (i).name) + extension : g.program (i).name + extension); };
    const auto secondFor = [&] (int i) { return sets / fs::u8path (presets::title (g.program (i).name) + presets::kMono + extension); };
    if (packed)
    {
        if (fs::exists (target) && ! o.restart) { std::cerr << "\n" << target.string() << " already exists. Add --restart to make it again.\n"; return 1; }
        uint32_t sum = dataSum;
        for (int i : chosen) sum = pack::crc32 ((const uint8_t*) g.program (i).name.data(), g.program (i).name.size(), sum);
        writer = std::make_unique<pack::Writer> (target, pack::Settings { sum, (uint8_t) 1, (uint32_t) rate, (uint8_t) takes, (uint16_t) chosen.size() });
        std::string problem;
        if (! writer->open (o.restart, problem)) { std::cerr << "\n" << terminal.bad (problem) << "\n"; return 1; }
        for (int i : chosen) if (writer->has (g.program (i).name)) finished.insert (i);
    }
    else
    {
        fs::create_directories (sets);
        const auto old = readFile (note);
        const bool same = std::string (old.begin(), old.end()) == signature;
        if (same && ! o.restart) for (int i : chosen) if (fs::exists (fileFor (i)) && (! x42 || fs::exists (secondFor (i)))) finished.insert (i);
        if (! same) std::ofstream (note, std::ios::binary) << signature;
    }
    if (! finished.empty()) std::cout << "  Carrying on: " << finished.size() << " of " << chosen.size() << " were finished before.\n";

    std::vector<Job> queue;
    std::vector<int> order;
    std::map<int, Store> stores;
    double total = 0;
    for (int i : chosen)
    {
        if (finished.count (i) != 0) continue;
        order.push_back (i);
        auto& s = stores[i];
        s.takes.resize ((size_t) takes);
        s.missing = takes;
        for (int k = 1; k <= takes; ++k) { queue.push_back ({ i, k, seconds (g.program (i)) }); total += queue.back().work; }
    }
    Progress progress ((int) chosen.size(), total, (int) finished.size());
    const int threads = std::max (1, o.jobs > 0 ? o.jobs : defaultJobs());
    std::mutex lock;
    size_t next = 0, written = 0;
    std::atomic<uint64_t> size { packed ? writer->size() : 0 };
    std::string failure;
    int clipped = 0;
    const double setGain = std::pow (10.0, g.setGainDb() / 20.0);

    const auto work = [&] {
        while (true)
        {
            Job job;
            {
                std::lock_guard<std::mutex> lk (lock);
                if (stopping || ! failure.empty() || next == queue.size()) return;
                job = queue[next++];
            }
            try
            {
                const auto& p = g.program (job.program);
                progress.begin (p.name);
                auto pair = g.render (job.program, job.take, rate, 1);
                progress.step (job.work, size);
                auto& store = stores.at (job.program);
                bool last = false;
                {
                    std::lock_guard<std::mutex> lk (lock);
                    store.takes[(size_t) job.take - 1] = std::move (pair);
                    last = --store.missing == 0;
                }
                if (last)
                {
                    Bytes made, second;
                    if (packed) made = packEntry (p, store.takes, rate);
                    else
                    {
                        auto x = g.mixed (job.program, store.takes[0]);
                        const auto encoded = [&] (const vapor::Impulse& y, size_t count) {
                            auto channels = pointers (y);
                            channels.resize (count);
                            float peak = 0;
                            for (const auto* c : channels) for (int i = 0; i < y.frames; ++i) peak = std::max (peak, std::abs (c[i]));
                            if (peak * setGain > 1.0) { std::lock_guard<std::mutex> lk (lock); ++clipped; }
                            return o.container == "flac" ? encode::flac (channels, y.frames, rate, setGain) : encode::wav (channels, y.frames, rate, setGain);
                        };
                        if (format.kind != Kind::mono) made = encoded (x, 4);
                        if (format.kind == Kind::mono) made = encoded (toMono (x), 2);
                        if (x42) second = encoded (toMono (x), 2);
                    }
                    store.takes.clear();
                    store.takes.shrink_to_fit();
                    std::lock_guard<std::mutex> lk (lock);
                    store.ready = std::move (made);
                    store.second = std::move (second);
                    store.done = true;
                    while (written < order.size() && stores.at (order[written]).done)
                    {
                        const int i = order[written++];
                        auto& s = stores.at (i);
                        if (packed) { writer->add (g.program (i).name, s.ready); size = writer->size(); }
                        else
                        {
                            if (x42) save (secondFor (i), s.second);
                            save (fileFor (i), s.ready);
                            size += s.ready.size() + s.second.size();
                        }
                        s.ready = {};
                        s.second = {};
                        progress.finished (g.program (i).name, size);
                    }
                }
            }
            catch (const std::exception& e)
            {
                std::lock_guard<std::mutex> lk (lock);
                if (failure.empty()) failure = e.what();
                return;
            }
        }
    };
    std::vector<std::thread> pool;
    for (int i = 1; i < threads; ++i) pool.emplace_back (work);
    work();
    for (auto& t : pool) t.join();
    progress.clear();
    if (! failure.empty()) { std::cerr << terminal.bad ("\nStopped: ") << failure << "\nEverything finished so far is kept.\n"; return 1; }
    if (stopping) { std::cout << "\nStopped with " << progress.programsDone() << " of " << chosen.size() << " programs finished. Run the same again to carry on.\n"; return 130; }
    if (packed) { std::cout << "\n  Checking the finished pack ...\n"; writer->finish ((int) chosen.size() == g.size() ? description : Bytes()); }
    if (x42)
    {
        std::vector<std::string> names;
        for (int i = 0; i < g.size(); ++i) if (fs::exists (fileFor (i)) && fs::exists (secondFor (i))) names.push_back (g.program (i).name);
        const auto text = [] (const std::string& t) { return Bytes (t.begin(), t.end()); };
        save (sets / "presets.ttl", text (presets::list (set, names, extension)));
        save (sets / "manifest.ttl", text (presets::manifest (set, names)));
    }
    std::cout << "\n" << terminal.good ("Done.") << " " << chosen.size() << (chosen.size() == 1 ? " program, " : " programs, ") << sizeText ((double) size.load()) << ", in " << timeText (progress.seconds()) << ".\n  " << fs::absolute (packed ? target : sets).string() << "\n";
    if (x42) std::cout << "  Move this folder to your LV2 folder: ~/.lv2 on Linux, ~/Library/Audio/Plug-Ins/LV2 on macOS, %APPDATA%\\LV2 on Windows.\n";
    if (clipped > 0) std::cout << terminal.bad ("Warning: ") << clipped << " programs were louder than the files can hold and were clipped.\n";
    return 0;
}

int scanPeak (const vapor::Generator& g, const std::vector<int>& chosen, const Options& o)
{
    std::atomic<size_t> next { 0 };
    std::mutex lock;
    float peak = 0;
    std::string loudest;
    const auto work = [&] {
        for (size_t n; (n = next++) < chosen.size() && ! stopping;)
        {
            const auto x = g.mixed (chosen[n], g.render (chosen[n], 1, o.rate, 1));
            const auto y = toMono (x);
            float m = peakOf (x);
            for (size_t c = 0; c < 2; ++c) for (float v : y.path[c]) m = std::max (m, std::abs (v));
            std::lock_guard<std::mutex> lk (lock);
            if (m > peak) { peak = m; loudest = g.program (chosen[n]).name; }
        }
    };
    std::vector<std::thread> pool;
    for (int i = 0; i < std::max (1, o.jobs > 0 ? o.jobs : defaultJobs()); ++i) pool.emplace_back (work);
    for (auto& t : pool) t.join();
    std::printf ("%.3f dB  %s\n", 20 * std::log10 (peak), loudest.c_str());
    return 0;
}
}

int main (int argc, char** argv)
{
    Options o;
    std::string problem;
    if (! parse (argc, argv, o, problem)) { std::cerr << terminal.bad (problem) << "\n"; return 2; }
    if (o.help) { std::cout << kHelp; return 0; }
    std::signal (SIGINT, onSignal);
    std::signal (SIGTERM, onSignal);
    if (! o.check.empty())
    {
        const auto r = pack::check (o.check);
        if (! r.ok) { std::cerr << terminal.bad ("Not a good pack: ") << r.problem << "\n"; return 1; }
        std::cout << terminal.good ("The pack is complete and undamaged.") << "\n  " << r.programs << " programs, " << r.takes << " takes each, " << r.codec << ", " << r.rate << " Hz, " << sizeText ((double) r.size) << (r.described ? ", with a description" : "") << "\n";
        return 0;
    }
    auto paths = findData (o, argv[0], problem);
    if (paths.empty()) { std::cerr << terminal.bad (problem) << "\n"; return 1; }
    const bool asking = o.format.empty() && ! o.scan && ! o.list;
    if (asking && ! person() && ! terminal.live) { std::cerr << "Say what to make with --format. Try --help.\n"; return 2; }
    if (! o.scan && ! o.list) std::cout << "\n" << terminal.strong ("Vapor") << terminal.faint ("  Reverb impulse responses from small data files. No audio is stored in them.") << "\n";
    if (paths.size() > 1 && o.set.empty() && ! o.list && o.banks.empty() && o.programs.empty())
    {
        if (o.yes || o.scan || ! person())
        {
            std::cerr << terminal.bad ("There are several sets.") << " Choose one with --set, or --set all:";
            for (const auto& p : paths) std::cerr << " " << p.stem().string();
            std::cerr << "\n";
            return 2;
        }
        if (! pickSets (paths)) { std::cout << "\nNothing was made.\n"; return 130; }
    }
    Sets sets;
    for (const auto& path : paths)
    {
        std::error_code error;
        if (! fs::is_regular_file (path, error)) { std::cerr << terminal.bad ("There is no data file at ") << path.string() << "\n"; return 1; }
        auto data = readFile (path);
        const auto about = vapor::SetInfo::find (data.data(), data.size());
        auto set = std::make_unique<Loaded>();
        if (data.empty() || about.damaged || ! set->g.loadFile (data.data(), about.soundBytes)) { std::cerr << terminal.bad ("The data file is damaged or from another version: ") << path.string() << "\n"; return 1; }
        set->name = path.stem().string();
        set->sum = pack::crc32 (data.data(), about.soundBytes);
        if (about.soundBytes < data.size())
        {
            const auto length = (ptrdiff_t) data.size() - (ptrdiff_t) vapor::SetInfo::kTail;
            set->description.assign (data.begin() + length + 4, data.begin() + length + 8);
            set->description.insert (set->description.end(), data.begin() + (ptrdiff_t) about.soundBytes, data.begin() + length);
        }
        sets.push_back (std::move (set));
    }
    if (o.list)
    {
        for (const auto& set : sets)
        {
            std::string bank;
            if (sets.size() > 1) std::cout << "\n" << terminal.accent (set->name) << "\n";
            for (int i = 0; i < set->g.size(); ++i) { const auto& n = set->g.program (i).name; if (bankOf (n) != bank) { bank = bankOf (n); std::cout << "\n" << terminal.strong (spaced (bank)) << "\n"; } std::cout << "  " << n.substr (n.find ('/') + 1) << "\n"; }
        }
        return 0;
    }
    if (asking && ! menu (sets, o)) { std::cout << "\nNothing was made.\n"; return 130; }
    if (! asking) chooseAll (sets, o, problem);
    sets.erase (std::remove_if (sets.begin(), sets.end(), [] (const auto& set) { return set->chosen.empty(); }), sets.end());
    if (sets.empty()) { std::cerr << terminal.bad (problem) << "\n"; return 2; }
    try
    {
        if (o.scan) return scanPeak (sets[0]->g, sets[0]->chosen, o);
        int result = 0;
        if (! confirm (sets, o, result)) return result;
        int worst = 0;
        for (const auto& set : sets)
        {
            if (sets.size() > 1) std::cout << "\n" << terminal.strong (set->name) << "\n";
            const int code = run (set->g, o, set->chosen, set->sum, set->description, set->name);
            if (code == 130) return code;
            worst = std::max (worst, code);
        }
        return worst;
    }
    catch (const std::exception& e) { std::cerr << terminal.bad ("\nStopped: ") << e.what() << "\n"; return 1; }
}
