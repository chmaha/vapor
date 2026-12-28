![Vapor: reverb made from numbers](docs/img/banner.png)

# Vapor

**[Website](https://chmaha.github.io/vapor/)** · **[PDF manual](https://chmaha.github.io/vapor/Vapor-Manual.pdf)** · **[Downloads](https://github.com/chmaha/vapor/releases)**

Vapor generates true stereo impulse responses for convolution reverbs from small data files. There are three sets:

| Set | Programs | Modelled on | Data file |
|---|---|---|---|
| **Vapor7** | 221 halls, plates, rooms, chambers and spaces | Bricasti M7 | 12.8 MB |
| **Vapor480** | 94 halls, plates, rooms, ambiences and wild spaces | Lexicon 480L | 9.2 MB |
| **Vapor960** | 115 halls, chambers, plates, ambiences, real places and effect spaces | Lexicon 960L | 10.5 MB |

No audio is stored in any of them. Vapor7 is made from fresh noise shaped by measurements. Vapor480 and Vapor960 are rebuilt from measured echoes, with noise underneath.

## Which download?

### Vapor7

**Easiest: install [Sublime7](https://chmaha.github.io/sublime7/) or [VaporVisor](https://chmaha.github.io/vaporvisor/), whichever you prefer.** Both play all eight takes, with Weave. Sublime7 has Vapor7 built in. For VaporVisor, drop [`Vapor7.irdata`](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7.irdata) (12.8 MB) on its window; it can hold the other sets too.

Both are free true stereo and surround convolution reverbs with the same controls (source: [Sublime7](https://github.com/chmaha/sublime7), [VaporVisor](https://github.com/chmaha/vaporvisor)). **Weave** crossfades to another take every second, picked at random, so the reverb is never exactly the same twice. Other reverbs play one take, which stays the same.

| Your reverb | Takes | What to get | What is inside |
|---|---|---|---|
| ⭐ **[Sublime7](https://chmaha.github.io/sublime7/)**, recommended | **8, with Weave** | [Just Sublime7](https://chmaha.github.io/sublime7/), 1.9.0 or newer | All 221 programs, built in |
| ⭐ **[VaporVisor](https://chmaha.github.io/vaporvisor/)**, recommended | **8, with Weave** | [VaporVisor](https://chmaha.github.io/vaporvisor/) and [`Vapor7.irdata`](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7.irdata), 12.8 MB | All 221 programs |
| [x42 Zero Config Convolver](https://x42-plugins.com/x42/x42-zconvolver) | 1 | [Make it yourself](#make-your-own-files) with `./vapor --set Vapor7 --format x42 --all`, about 180 MB | One LV2 folder with a true stereo and a mono to stereo preset for every program |
| [Convology XT](https://wavearts.com/products/plugins/convology), [KlangFalter](https://github.com/HiFi-LoFi/KlangFalter) and others that take true stereo files | 1 | True stereo set: [FLAC, 116 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-True-stereo-FLAC.zip) or [WAV, 229 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-True-stereo-WAV.zip) | 221 files with four channels (LL LR RL RR) |
| Any other convolution reverb | 1 | Mono to stereo set: [FLAC, 62 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-Mono-to-stereo-FLAC.zip) or [WAV, 118 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-Mono-to-stereo-WAV.zip) | 221 files with two channels |

**Optional extra for Sublime7 and VaporVisor:** they generate each program when you choose it. Drop the ready-made pack, [`Vapor7.irpack`](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7.irpack) (1.4 GB), on the window and they read finished programs instead, which is faster. VaporVisor uses it at every sample rate, Sublime7 in 44.1 and 48 kHz projects. At higher rates Sublime7 still makes each program itself, at full quality.

### Vapor480

**Easiest: install [VaporVisor](https://chmaha.github.io/vaporvisor/), then drop [`Vapor480.irdata`](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480.irdata) (9.2 MB) on its window.** You get all eight takes and Weave.

VaporVisor is a free true stereo and surround convolution reverb ([source](https://github.com/chmaha/vaporvisor)) that plays every Vapor set, with the same controls as Sublime7. It plays all eight takes of a Vapor480 program: **Weave** crossfades to another take every second, picked at random, so the reverb is never exactly the same twice. Other reverbs play one take, which stays the same.

| Your reverb | Takes | What to get | What is inside |
|---|---|---|---|
| ⭐ **[VaporVisor](https://chmaha.github.io/vaporvisor/)**, recommended | **8, with Weave** | [VaporVisor](https://chmaha.github.io/vaporvisor/) and [`Vapor480.irdata`](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480.irdata), 9.2 MB | All 94 programs |
| [x42 Zero Config Convolver](https://x42-plugins.com/x42/x42-zconvolver) | 1 | [Make it yourself](#make-your-own-files) with `./vapor --set Vapor480 --format x42 --all`, 104 MB | One LV2 folder with a true stereo and a mono to stereo preset for every program |
| [Convology XT](https://wavearts.com/products/plugins/convology), [KlangFalter](https://github.com/HiFi-LoFi/KlangFalter) and others that take true stereo files | 1 | True stereo set: [FLAC, 67 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-True-stereo-FLAC.zip) or [WAV, 99 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-True-stereo-WAV.zip) | 94 files with four channels (LL LR RL RR) |
| Any other convolution reverb | 1 | Mono to stereo set: [FLAC, 36 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-Mono-to-stereo-FLAC.zip) or [WAV, 52 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-Mono-to-stereo-WAV.zip) | 94 files with two channels |

**Optional extra for VaporVisor:** it generates each program when you choose it. Drop the ready-made pack, [`Vapor480.irpack`](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480.irpack) (683 MB), on its window and it reads finished programs instead, which is faster. This works at every sample rate. VaporVisor can also write the same pack itself: choose IR Pack in its gear menu.

### Vapor960

**Easiest: install [VaporVisor](https://chmaha.github.io/vaporvisor/), then drop [`Vapor960.irdata`](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960.irdata) (10.5 MB) on its window.** You get all eight takes and Weave.

VaporVisor is a free true stereo and surround convolution reverb ([source](https://github.com/chmaha/vaporvisor)) that plays every Vapor set, with the same controls as Sublime7. It plays all eight takes of a Vapor960 program: **Weave** crossfades to another take every second, picked at random, so the reverb is never exactly the same twice. Other reverbs play one take, which stays the same.

| Your reverb | Takes | What to get | What is inside |
|---|---|---|---|
| ⭐ **[VaporVisor](https://chmaha.github.io/vaporvisor/)**, recommended | **8, with Weave** | [VaporVisor](https://chmaha.github.io/vaporvisor/) and [`Vapor960.irdata`](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960.irdata), 10.5 MB | All 115 programs |
| [x42 Zero Config Convolver](https://x42-plugins.com/x42/x42-zconvolver) | 1 | [Make it yourself](#make-your-own-files) with `./vapor --set Vapor960 --format x42 --all`, 77 MB | One LV2 folder with a true stereo and a mono to stereo preset for every program |
| [Convology XT](https://wavearts.com/products/plugins/convology), [KlangFalter](https://github.com/HiFi-LoFi/KlangFalter) and others that take true stereo files | 1 | True stereo set: [FLAC, 49 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-True-stereo-FLAC.zip) or [WAV, 91 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-True-stereo-WAV.zip) | 115 files with four channels (LL LR RL RR) |
| Any other convolution reverb | 1 | Mono to stereo set: [FLAC, 26 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-Mono-to-stereo-FLAC.zip) or [WAV, 47 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-Mono-to-stereo-WAV.zip) | 115 files with two channels |

**Optional extra for VaporVisor:** it generates each program when you choose it. Drop the ready-made pack, [`Vapor960.irpack`](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960.irpack) (519 MB), on its window and it reads finished programs instead, which is faster. VaporVisor can also write the same pack itself: choose IR Pack in its gear menu.

### Notes for all sets

Convology XT (free, Windows and macOS) opens WAV but not FLAC. KlangFalter (free) is available for Linux from [DISTRHO Ports](https://github.com/DISTRHO/DISTRHO-Ports). The x42 convolver (free, Linux, macOS and Windows) also opens the true stereo files directly.

The ready-made files are at 48 kHz. To choose the programs, the sample rate or the format, use the `vapor` program.

## Make your own files

Download the zip for Windows, macOS or Linux, unpack it and open a terminal in the folder. On Windows, type `.\vapor` instead of `./vapor`.

```sh
./vapor
```

On its own, it asks what you want:

<img src="docs/img/screen.png" width="700" alt="The vapor program in a terminal: it asks for the format, the programs and the folder, then shows a progress bar with the time left">

You can also say it all in one line:

```sh
# One program in true stereo: Vapor/Vapor7/True stereo/Spaces1/04 West Church.flac
./vapor --format quad --program "West Church"

# Everything with "plate" in its name, mono to stereo
./vapor --format mono --program plate

# One program of one bank, where several banks use the same name
./vapor --set Vapor7 --format quad --bank Halls1 --program "Large Hall"

# Two whole banks as 96 kHz WAV files
./vapor --set Vapor7 --format quad --bank Plates1 --bank Plates2 --files wav --rate 96000

# All 94 programs of Vapor480, in a folder you choose
./vapor --set Vapor480 --format quad --all --out "My reverbs"

# All 115 programs of Vapor960, mono to stereo
./vapor --set Vapor960 --format mono --all

# The complete Vapor7 pack for Sublime7
./vapor --set Vapor7 --format pack --all

# The complete Vapor480 pack for VaporVisor
./vapor --set Vapor480 --format pack --all

# The complete Vapor960 pack for VaporVisor
./vapor --set Vapor960 --format pack --all

# Presets for the x42 convolver, one LV2 folder for each set
./vapor --set all --format x42 --all

# List the programs; check a pack
./vapor --list
./vapor --check Vapor7.irpack
```

Without `--set`, `--bank` and `--program` look in every set.

`--format x42` makes presets for the free [x42 Zero Config Convolver](https://x42-plugins.com/x42/x42-zconvolver) on Linux, macOS and Windows: a true stereo and a mono to stereo one for every program. Move the finished `vapor7-ir.lv2`, `vapor480-ir.lv2` and `vapor960-ir.lv2` folders to your LV2 folder, and they appear in the plugin's preset list.

Stopped with Ctrl+C? Run the same command again and it carries on. The [manual](https://chmaha.github.io/vapor/Vapor-Manual.pdf) covers every option, loading the files into a reverb, and what to do about the security warnings on macOS and Windows.

## How it works

### Vapor7: shaped noise

A late reverb is close to noise that fades in a particular way. Vapor stores the way it fades and makes the noise fresh.

1. **Start with noise**, split into bands a third of an octave wide.
2. **Shape every band** to its stored loudness over time, separately for the four paths of a true stereo reverb and for early reflections and tail.
3. **Check and correct**: add the bands together, measure the result and put each band back on its curve, three times over.

The models were fitted to measurements of existing M7 impulse responses. The data file, 12.8 MB for all 221 programs, holds loudness, decay rates, arrival times and how the channels relate. It holds no recorded samples.

### Vapor480: measured echoes

The 480L sounds different because it is a network of delays, and you hear its separate echoes. So Vapor480 starts with those:

1. **Place the echoes**, a few hundred for each path, each with its measured time, level, polarity and tone.
2. **Fill in the rest with noise**, shaped in bands as in Vapor7 and coloured by the delay loops of the original.

The numbers were measured from existing 480L impulse responses, and the result follows them closely. A few programs, mostly very short rooms, have so many echoes that they come close to copies of those responses. The data file holds numbers, not audio.

### Vapor960: measured echoes, borrowed movement

Vapor960 is made the same way as Vapor480, from measurements of existing 960L impulse responses: one for each program, which stands still. To give the eight takes of every program some movement, as in the other sets, they were made to differ. How much each echo moves, and how alike the takes stay from moment to moment, was measured in moving impulse responses of other reverbs of the same kind (halls, chambers, plates, ambiences and very small rooms) and borrowed from them. The true stereo paths were rebuilt from the stereo responses, with each echo given to the left or the right input.

### How close is it?

On the room-acoustic measures of ISO 3382 (decay time, clarity, loudness and width, in eight octaves), this is the share of results that differ by less than a listener is expected to notice:

| All 221 programs | Average | Lowest program |
|---|---|---|
| Vapor7 against the M7 responses | <!--VAPOR-->91<!----> % | <!--LOWEST-->78<!----> % |
| Takes of the M7 responses against each other | <!--REF-->93<!----> % | <!--REFLOWEST-->73<!----> % |

| Vapor480 | Average | Lowest program |
|---|---|---|
| All 94 programs, each take against the 480L response it was modelled on | <!--LEX-->89<!----> % | <!--LEXLOWEST-->69<!----> % |
| The 480L responses of one program against each other (46 programs with several) | <!--LEXREF-->83<!----> % | <!--LEXREFLOWEST-->54<!----> % |

| Vapor960 | Average | Lowest program |
|---|---|---|
| All 115 programs, each take against the 960L response it was modelled on | <!--L960-->93<!----> % | <!--L960LOWEST-->71<!----> % |

Some programs, mostly small rooms, differ noticeably from one M7 response to the next, so the lowest scores have a natural limit. For every Vapor7 program we compared four new takes, not used for fitting or choosing, with all eight M7 responses, and those eight with each other. Vapor480 and Vapor960 had the easier test: their takes are compared with the very responses they were modelled on, so do not rank the sets by these figures. Vapor960 has one response for each program, and seven of its eight takes move away from it on purpose. Measures are not ears, so please judge by listening.

## Build from source

You need CMake 3.16 or newer and a C++17 compiler.

```sh
git clone --recurse-submodules https://github.com/chmaha/vapor.git
cd vapor
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target vapor_cli
```

Then put `Vapor7.irdata`, `Vapor480.irdata`, `Vapor960.irdata` or any of them from the [releases page](https://github.com/chmaha/vapor/releases) beside the program.

| Folder | What is in it |
|---|---|
| `generator/` | The generator, C++17 without dependencies, for use in other programs. [vapor.h](generator/vapor.h) is the interface and [capi.cpp](generator/capi.cpp) the C one. |
| `cli/` | The `vapor` program. [pack.h](cli/pack.h) describes the `.irpack` layout. |
| `docs/` | The website and the manual, filled in by `tools/docs.py` |

To use the generator in your own program:

```cpp
#include "vapor.h"

vapor::Generator g;
if (g.loadFile (data, size))
{
    const int hall = g.find ("Halls1/01 Large Hall");
    const vapor::Pair pair = g.render (hall, 1, 48000);
    const vapor::Impulse ir = g.mixed (hall, pair);
}
```

`ir.path` holds the four channels LL, LR, RL and RR. The ready-made files are also turned up or down by the set's own gain, `g.setGainDb()`, in decibels.

## Licence

Vapor is free software under the [GNU General Public License, version 3](LICENSE). You may use the impulse responses in any music, free or paid, without credit. FLAC files are written with [libFLAC](https://github.com/xiph/flac), which has its own licence.

Vapor is not affiliated with or endorsed by Bricasti Design, Lexicon or Harman. These names and their products are mentioned only to say what the sets are modelled on.
