#pragma once
#include "vapor.h"
#include <cstdint>
#include <vector>

namespace encode
{
using Bytes = std::vector<uint8_t>;
Bytes flac (const std::vector<const float*>& channels, int frames, int rate, double gain);
Bytes wav (const std::vector<const float*>& channels, int frames, int rate, double gain);
}
