#include "presets.h"
#include <cctype>

namespace presets
{
namespace
{
constexpr const char* kPlugin = "http://gareus.org/oss/lv2/zeroconvolv";
constexpr const char* kGain = "0.25";
constexpr const char* kMonoGain = "0.177";

std::string symbol (const std::string& s)
{
    std::string out;
    for (unsigned char c : s) if (std::isalnum (c) != 0) out += (char) c; else if (out.empty() || out.back() != '_') out += '_';
    while (! out.empty() && out.back() == '_') out.pop_back();
    return out;
}

std::string address (const std::string& s)
{
    constexpr const char* hex = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s)
        if (std::isalnum (c) != 0 || c == '.' || c == '-' || c == '_' || c == '~') out += (char) c;
        else { out += '%'; out += hex[c >> 4]; out += hex[c & 15]; }
    return out;
}

std::string head (const std::string& set, const std::string& program, bool mono)
{
    return "\nzcpset:" + symbol (set + " " + title (program) + (mono ? kMono : "")) + "\n a pset:Preset;\n lv2:appliesTo <" + kPlugin + (mono ? "#MonoToStereo" : "#Stereo") + ">;\n";
}

std::string prefixes()
{
    return std::string ("@prefix lv2: <http://lv2plug.in/ns/lv2core#> .\n@prefix pset: <http://lv2plug.in/ns/ext/presets#> .\n"
                        "@prefix rdfs: <http://www.w3.org/2000/01/rdf-schema#> .\n@prefix state: <http://lv2plug.in/ns/ext/state#> .\n"
                        "@prefix xsd: <http://www.w3.org/2001/XMLSchema#> .\n@prefix zcpset: <") + kPlugin + "/pset#> .\n";
}
}

std::string title (const std::string& program)
{
    const auto slash = program.find ('/');
    std::string bank = program.substr (0, slash), name = program.substr (slash + 1);
    if (! bank.empty() && std::isdigit ((unsigned char) bank.back()) != 0) bank.insert (bank.size() - 1, " ");
    if (name.size() > 3 && name[2] == ' ') name.erase (0, 3);
    return bank + " - " + name;
}

std::string manifest (const std::string& set, const std::vector<std::string>& programs)
{
    std::string out = prefixes();
    for (const auto& p : programs) for (const bool mono : { false, true }) out += head (set, p, mono) + " rdfs:seeAlso <presets.ttl> .\n";
    return out;
}

std::string list (const std::string& set, const std::vector<std::string>& programs, const std::string& extension)
{
    std::string out = prefixes();
    for (const auto& p : programs)
        for (const bool mono : { false, true })
            out += head (set, p, mono) + " rdfs:label \"" + set + " - " + title (p) + "\";\n state:state [\n  <" + kPlugin + "#ir> <" + address (title (p) + (mono ? kMono : "") + extension) + ">;\n  <"
                 + kPlugin + "#predelay> \"0\"^^xsd:int ;\n  <" + kPlugin + "#gain> \"" + (mono ? kMonoGain : kGain) + "\"^^xsd:float ;\n ] .\n";
    return out;
}
}
