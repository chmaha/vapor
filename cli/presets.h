#pragma once
#include <string>
#include <vector>

namespace presets
{
constexpr const char* kMono = " (mono to stereo)";
std::string title (const std::string& program);
std::string manifest (const std::string& set, const std::vector<std::string>& programs);
std::string list (const std::string& set, const std::vector<std::string>& programs, const std::string& extension);
}
