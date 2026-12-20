#include "vapor.h"
#include <algorithm>

extern "C"
{
void* vapor_load (const void* raw, size_t size) { auto* g = new vapor::Generator; if (g->loadRaw (raw, size)) return g; delete g; return nullptr; }
void vapor_free (void* g) { delete (vapor::Generator*) g; }
int vapor_find (void* g, const char* name) { return ((vapor::Generator*) g)->find (name); }
int vapor_frames (void* g, int program, int part, int rate)
{
    const auto& p = ((vapor::Generator*) g)->program (program);
    return part == 0 ? vapor::Generator::headFrames (p, rate) : vapor::Generator::framesAt (p.tail, rate);
}
int vapor_fft_size (void* g, int program, int part, int rate)
{
    const auto& p = ((vapor::Generator*) g)->program (program);
    return part == 0 && p.split ? 0 : vapor::Generator::fftSize (part == 0 ? p.head : p.tail, rate);
}
int vapor_mixed (void* g, int program, int take, int rate, int threads, float* to)
{
    auto& gen = *(vapor::Generator*) g;
    const auto x = gen.mixed (program, gen.render (program, take, rate, threads));
    for (const auto& p : x.path) to = std::copy (p.begin(), p.end(), to);
    return x.frames;
}
void vapor_render (void* g, int program, int take, int rate, int threads, int variant, vapor::NoiseSource noise, float* head, float* tail)
{
    auto copy = [] (const vapor::Impulse& x, float* to) { for (const auto& p : x.path) to = std::copy (p.begin(), p.end(), to); };
    auto& gen = *(vapor::Generator*) g;
    gen.noise = noise;
    const auto out = gen.render (program, take, rate, threads, variant);
    copy (out.head, head);
    copy (out.tail, tail);
}
}
