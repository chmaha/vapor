#include "encode.h"
#include <FLAC/stream_encoder.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>

namespace encode
{
namespace
{
int32_t pcm24 (float x, double gain) { return (int32_t) std::clamp (std::nearbyint (x * gain * 8388607.0), -8388608.0, 8388607.0); }

template <typename T> void put (Bytes& out, T v)
{
    for (size_t i = 0; i < sizeof (T); ++i) out.push_back ((uint8_t) ((uint64_t) v >> (8 * i)));
}

void text (Bytes& out, const char* s) { out.insert (out.end(), s, s + std::strlen (s)); }

struct Buffer { Bytes data; size_t at = 0; };
}

// ---- FLAC

Bytes flac (const std::vector<const float*>& channels, int frames, int rate, double gain)
{
    std::unique_ptr<FLAC__StreamEncoder, decltype (&FLAC__stream_encoder_delete)> e (FLAC__stream_encoder_new(), FLAC__stream_encoder_delete);
    const auto count = (unsigned) channels.size();
    Buffer buffer;
    bool ok = e != nullptr && FLAC__stream_encoder_set_channels (e.get(), count) && FLAC__stream_encoder_set_bits_per_sample (e.get(), 24)
              && FLAC__stream_encoder_set_sample_rate (e.get(), (unsigned) rate) && FLAC__stream_encoder_set_compression_level (e.get(), 8)
              && FLAC__stream_encoder_set_total_samples_estimate (e.get(), (FLAC__uint64) frames);
    const auto write = [] (const FLAC__StreamEncoder*, const FLAC__byte* data, size_t n, uint32_t, uint32_t, void* user) {
        auto& b = *(Buffer*) user;
        if (b.data.size() < b.at + n) b.data.resize (b.at + n);
        std::copy (data, data + n, b.data.begin() + (std::ptrdiff_t) b.at);
        b.at += n;
        return FLAC__STREAM_ENCODER_WRITE_STATUS_OK;
    };
    const auto seek = [] (const FLAC__StreamEncoder*, FLAC__uint64 at, void* user) { ((Buffer*) user)->at = (size_t) at; return FLAC__STREAM_ENCODER_SEEK_STATUS_OK; };
    const auto tell = [] (const FLAC__StreamEncoder*, FLAC__uint64* at, void* user) { *at = ((Buffer*) user)->at; return FLAC__STREAM_ENCODER_TELL_STATUS_OK; };
    ok = ok && FLAC__stream_encoder_init_stream (e.get(), write, seek, tell, nullptr, &buffer) == FLAC__STREAM_ENCODER_INIT_STATUS_OK;
    std::vector<FLAC__int32> block;
    for (int at = 0; ok && at < frames; at += 4096)
    {
        const int n = std::min (4096, frames - at);
        block.resize ((size_t) n * count);
        for (unsigned c = 0; c < count; ++c)
            for (int i = 0; i < n; ++i) block[(size_t) i * count + c] = pcm24 (channels[c][at + i], gain);
        ok = FLAC__stream_encoder_process_interleaved (e.get(), block.data(), (unsigned) n);
    }
    ok = ok && FLAC__stream_encoder_finish (e.get());
    if (! ok) throw std::runtime_error ("FLAC encoding failed");
    return std::move (buffer.data);
}

// ---- WAV

Bytes wav (const std::vector<const float*>& channels, int frames, int rate, double gain)
{
    const auto count = (uint32_t) channels.size(), bytes = (uint32_t) frames * count * 3;
    Bytes out;
    out.reserve (44 + bytes + 1);
    text (out, "RIFF");
    put (out, 36 + bytes + (bytes & 1));
    text (out, "WAVEfmt ");
    put (out, (uint32_t) 16);
    put (out, (uint16_t) 1);
    put (out, (uint16_t) count);
    put (out, (uint32_t) rate);
    put (out, (uint32_t) rate * count * 3);
    put (out, (uint16_t) (count * 3));
    put (out, (uint16_t) 24);
    text (out, "data");
    put (out, bytes);
    for (int i = 0; i < frames; ++i)
        for (const auto* c : channels)
        {
            const auto v = (uint32_t) pcm24 (c[i], gain);
            out.push_back ((uint8_t) v);
            out.push_back ((uint8_t) (v >> 8));
            out.push_back ((uint8_t) (v >> 16));
        }
    if ((bytes & 1) != 0) out.push_back (0);
    return out;
}
}
