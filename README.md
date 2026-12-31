![Vapor: reverb made from numbers](docs/img/banner.png)

# Vapor

**[Website](https://chmaha.github.io/vapor/)** · **[PDF manual](https://chmaha.github.io/vapor/Vapor-Manual.pdf)** · **[Downloads](https://github.com/chmaha/vapor/releases)**

Vapor generates true stereo impulse responses for convolution reverbs from small data files. There are eight sets:

| Set | Programs | Sound | Data file |
|---|---|---|---|
| **Vapor7** | 221 halls, plates, rooms, chambers and spaces | Modelled on the Bricasti M7 | 12.8 MB |
| **Vapor480** | 94 halls, plates, rooms, ambiences and wild spaces | Modelled on the Lexicon 480L | 9.2 MB |
| **Vapor960** | 115 halls, chambers, plates, ambiences, real places and effect spaces | Modelled on the Lexicon 960L | 10.5 MB |
| **Vapor6000** | 105 halls, rooms, live rooms, clubs, small spaces, plates, springs and effects | Clear, natural reverbs in the vein of the TC Electronic System 6000 | 10.6 MB |
| **VaporVelvet** | 105 halls, chambers, plates and rooms | Lush reverbs inspired by the sound of classic Lexicon hardware | 10.2 MB |
| **VaporImpossible** | 105 blooms, reversed rooms, moving walls, broken time, strange materials and endless tails | Spaces that could not exist, designed from scratch | 0.8 MB |
| **VaporHalls** | 70 concert halls, opera houses, churches and cathedrals | Real buildings, built from their published measurements | 4.7 MB |
| **VaporPlaces** | 42 halls, churches, tombs, tunnels, factories and outdoor places | Real places, modelled on open recordings | 1.4 MB |

No audio is stored in any of them. Vapor7 is made from fresh noise shaped by measurements. VaporImpossible is designed from scratch in the generator, with nothing measured, and VaporHalls is built from published figures. The others are rebuilt from measured echoes, with noise underneath.

## Which download?

**Easiest: install a free plugin that plays all eight takes.**

- **Vapor7:** [Sublime7](https://chmaha.github.io/sublime7/) or [VaporVisor](https://chmaha.github.io/vaporvisor/), whichever you prefer. Each downloads it for you when you first open it. VaporVisor can hold the other sets too.
- **Every other set:** [VaporVisor](https://chmaha.github.io/vaporvisor/). Choose the set in its window and it downloads it.

Both are true stereo and surround convolution reverbs with the same controls (source: [Sublime7](https://github.com/chmaha/sublime7), [VaporVisor](https://github.com/chmaha/vaporvisor)). **Weave** crossfades to another take every second, picked at random, so the reverb is never exactly the same twice. Other reverbs play one take, which stays the same.

| Your reverb | Plays | Takes | What to get |
|---|---|---|---|
| ⭐ **[Sublime7](https://chmaha.github.io/sublime7/)** | Vapor7 | **8, with Weave** | Just Sublime7: it downloads the programs |
| ⭐ **[VaporVisor](https://chmaha.github.io/vaporvisor/)** | Every set | **8, with Weave** | Just VaporVisor: choose your sets in its window |
| [Convology XT](https://wavearts.com/products/plugins/convology), [KlangFalter](https://github.com/HiFi-LoFi/KlangFalter) and others that take true stereo files | Every set | 1 | True stereo set: one file with four channels (LL LR RL RR) for each program |
| [x42 Zero Config Convolver](https://x42-plugins.com/x42/x42-zconvolver) | Every set | 1 | Presets you [make yourself](#make-your-own-files), 37 to 300 MB for each set |
| Any other convolution reverb | Every set | 1 | Mono to stereo set: one file with two channels for each program |

| Set | Data file | True stereo set | Mono to stereo set |
|---|---|---|---|
| **Vapor7** | [12.8 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7.irdata) | [FLAC, 116 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-True-stereo-FLAC.zip) or [WAV, 229 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-True-stereo-WAV.zip) | [FLAC, 62 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-Mono-to-stereo-FLAC.zip) or [WAV, 118 MB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7-Mono-to-stereo-WAV.zip) |
| **Vapor480** | [9.2 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480.irdata) | [FLAC, 67 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-True-stereo-FLAC.zip) or [WAV, 99 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-True-stereo-WAV.zip) | [FLAC, 36 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-Mono-to-stereo-FLAC.zip) or [WAV, 52 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480-Mono-to-stereo-WAV.zip) |
| **Vapor960** | [10.5 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960.irdata) | [FLAC, 49 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-True-stereo-FLAC.zip) or [WAV, 91 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-True-stereo-WAV.zip) | [FLAC, 26 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-Mono-to-stereo-FLAC.zip) or [WAV, 47 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960-Mono-to-stereo-WAV.zip) |
| **Vapor6000** | [10.6 MB](https://github.com/chmaha/vapor/releases/download/vapor6000-1.0/Vapor6000.irdata) | [FLAC, 65 MB](https://github.com/chmaha/vapor/releases/download/vapor6000-1.0/Vapor6000-True-stereo-FLAC.zip) or [WAV, 132 MB](https://github.com/chmaha/vapor/releases/download/vapor6000-1.0/Vapor6000-True-stereo-WAV.zip) | [FLAC, 35 MB](https://github.com/chmaha/vapor/releases/download/vapor6000-1.0/Vapor6000-Mono-to-stereo-FLAC.zip) or [WAV, 69 MB](https://github.com/chmaha/vapor/releases/download/vapor6000-1.0/Vapor6000-Mono-to-stereo-WAV.zip) |
| **VaporVelvet** | [10.2 MB](https://github.com/chmaha/vapor/releases/download/vaporvelvet-1.0/VaporVelvet.irdata) | [FLAC, 58 MB](https://github.com/chmaha/vapor/releases/download/vaporvelvet-1.0/VaporVelvet-True-stereo-FLAC.zip) or [WAV, 112 MB](https://github.com/chmaha/vapor/releases/download/vaporvelvet-1.0/VaporVelvet-True-stereo-WAV.zip) | [FLAC, 31 MB](https://github.com/chmaha/vapor/releases/download/vaporvelvet-1.0/VaporVelvet-Mono-to-stereo-FLAC.zip) or [WAV, 58 MB](https://github.com/chmaha/vapor/releases/download/vaporvelvet-1.0/VaporVelvet-Mono-to-stereo-WAV.zip) |
| **VaporImpossible** | [0.8 MB](https://github.com/chmaha/vapor/releases/download/vaporimpossible-1.0/VaporImpossible.irdata) | [FLAC, 195 MB](https://github.com/chmaha/vapor/releases/download/vaporimpossible-1.0/VaporImpossible-True-stereo-FLAC.zip) or [WAV, 326 MB](https://github.com/chmaha/vapor/releases/download/vaporimpossible-1.0/VaporImpossible-True-stereo-WAV.zip) | [FLAC, 102 MB](https://github.com/chmaha/vapor/releases/download/vaporimpossible-1.0/VaporImpossible-Mono-to-stereo-FLAC.zip) or [WAV, 168 MB](https://github.com/chmaha/vapor/releases/download/vaporimpossible-1.0/VaporImpossible-Mono-to-stereo-WAV.zip) |
| **VaporHalls** | [4.7 MB](https://github.com/chmaha/vapor/releases/download/vaporhalls-1.0/VaporHalls.irdata) | [FLAC, 64 MB](https://github.com/chmaha/vapor/releases/download/vaporhalls-1.0/VaporHalls-True-stereo-FLAC.zip) or [WAV, 141 MB](https://github.com/chmaha/vapor/releases/download/vaporhalls-1.0/VaporHalls-True-stereo-WAV.zip) | [FLAC, 34 MB](https://github.com/chmaha/vapor/releases/download/vaporhalls-1.0/VaporHalls-Mono-to-stereo-FLAC.zip) or [WAV, 73 MB](https://github.com/chmaha/vapor/releases/download/vaporhalls-1.0/VaporHalls-Mono-to-stereo-WAV.zip) |
| **VaporPlaces** | [1.4 MB](https://github.com/chmaha/vapor/releases/download/vaporplaces-1.0/VaporPlaces.irdata) | [FLAC, 24 MB](https://github.com/chmaha/vapor/releases/download/vaporplaces-1.0/VaporPlaces-True-stereo-FLAC.zip) or [WAV, 58 MB](https://github.com/chmaha/vapor/releases/download/vaporplaces-1.0/VaporPlaces-True-stereo-WAV.zip) | [FLAC, 13 MB](https://github.com/chmaha/vapor/releases/download/vaporplaces-1.0/VaporPlaces-Mono-to-stereo-FLAC.zip) or [WAV, 30 MB](https://github.com/chmaha/vapor/releases/download/vaporplaces-1.0/VaporPlaces-Mono-to-stereo-WAV.zip) |

The plugins play IR packs, `.irpack` files with all eight takes of every program ready made. Versions before Sublime7 2.1 and VaporVisor 1.1 used the small `.irdata` files. Those still play, with the same sound, but load more slowly. The `vapor` program uses them too.

To download a pack in your browser and drop it on the window instead: [Vapor7, 1.4 GB](https://github.com/chmaha/vapor/releases/download/vapor7-1.0/Vapor7.irpack), [Vapor480, 683 MB](https://github.com/chmaha/vapor/releases/download/vapor480-1.0/Vapor480.irpack), [Vapor960, 519 MB](https://github.com/chmaha/vapor/releases/download/vapor960-1.0/Vapor960.irpack), [Vapor6000, 672 MB](https://github.com/chmaha/vapor/releases/download/vapor6000-1.0/Vapor6000.irpack), [VaporVelvet, 557 MB](https://github.com/chmaha/vapor/releases/download/vaporvelvet-1.0/VaporVelvet.irpack), [VaporImpossible, 2.1 GB](https://github.com/chmaha/vapor/releases/download/vaporimpossible-1.0/VaporImpossible.irpack), [VaporHalls, 562 MB](https://github.com/chmaha/vapor/releases/download/vaporhalls-1.0/VaporHalls.irpack) or [VaporPlaces, 255 MB](https://github.com/chmaha/vapor/releases/download/vaporplaces-1.0/VaporPlaces.irpack).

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

# All 105 programs of Vapor6000 in true stereo
./vapor --set Vapor6000 --format quad --all

# One bank of VaporVelvet
./vapor --set VaporVelvet --format quad --bank "Drifting Halls"

# One bank of VaporImpossible
./vapor --set VaporImpossible --format quad --bank Blooms

# One hall of VaporHalls, one bank of VaporPlaces
./vapor --set VaporHalls --format quad --program Musikverein
./vapor --set VaporPlaces --format quad --bank "Stone and Earth"

# A complete pack for VaporVisor (Sublime7 also plays the Vapor7 one)
./vapor --set Vapor7 --format pack --all

# Presets for the x42 convolver, one LV2 folder for each set
./vapor --set all --format x42 --all

# List the programs; check a pack
./vapor --list
./vapor --check Vapor7.irpack
```

Without `--set`, `--bank` and `--program` look in every set.

`--format x42` makes presets for the free [x42 Zero Config Convolver](https://x42-plugins.com/x42/x42-zconvolver) on Linux, macOS and Windows: a true stereo and a mono to stereo one for every program. Move the finished folders, such as `vapor7-ir.lv2`, to your LV2 folder, and they appear in the plugin's preset list.

Stopped with Ctrl+C? Run the same command again and it carries on. The [manual](https://chmaha.github.io/vapor/Vapor-Manual.pdf) covers every option, loading the files into a reverb, and what to do about the security warnings on macOS and Windows.

## How it works

### Vapor7: shaped noise

A late reverb is close to noise that fades in a particular way. Vapor stores the way it fades and makes the noise fresh.

1. **Start with noise**, split into bands a third of an octave wide.
2. **Shape every band** to its stored loudness over time, separately for the four paths of a true stereo reverb and for early reflections and tail.
3. **Check and correct**: add the bands together, measure the result and put each band back on its curve, three times over.

The models were fitted to measurements of existing M7 impulse responses. The data file, 12.8 MB for all 221 programs, holds loudness, decay rates, arrival times and how the channels relate. It holds no recorded samples.

### VaporImpossible: drawn by hand

VaporImpossible uses the same generator, but nothing was measured. The loudness of every band over time was drawn for each program, separately for the four paths, so a tail can swell, stop, step or move across the room. Some programs add echoes that fall differently in every take, or delay loops that ring in fixed notes.

### VaporHalls: from published figures

VaporHalls starts from published measurements of 70 real buildings: how long each octave lasts, the balance of early and late sound, the gap before the first reflection and the volume. Vapor builds a hall that closely matches them. The shape of each room is estimated, and a few churches publish only an average decay, so these are likenesses made from figures, not recordings.

### VaporPlaces: from open recordings

VaporPlaces starts from 41 recordings of real places and one computer model of a ruined abbey, from the open library [OpenAIR](https://www.openairlib.net). The direct sound and background noise were removed, and the rest was modelled like the other sets, with slight movement added so that the eight takes differ.

### The other sets: measured echoes

The 480L sounds different because it is a network of delays, and you hear its separate echoes. So Vapor480 starts with those, and Vapor960, Vapor6000 and VaporVelvet are made the same way:

1. **Place the echoes**, a few hundred for each path, each with its measured time, level, polarity and tone.
2. **Fill in the rest with noise**, shaped in bands as in Vapor7 and coloured by the delay loops of the original.

The numbers were measured from existing impulse responses, and the result follows them closely. A few programs, mostly very short rooms, have so many echoes that they come close to copies of those responses. The data files hold numbers, not audio.

What was measured differs from set to set:

- **Vapor480:** 480L impulse responses.
- **Vapor960:** one 960L impulse response for each program, which stands still. To give its eight takes some movement, they were made to differ. How much each echo moves, and how alike the takes stay from moment to moment, was measured in moving impulse responses of other reverbs of the same kind (halls, chambers, plates, ambiences and very small rooms) and borrowed from them. The true stereo paths were rebuilt from the stereo responses, with each echo given to the left or the right input.
- **Vapor6000 and VaporVelvet:** every program was measured eight times, so each take has its own echoes. The names describe a style of sound: neither set was measured from the hardware.

### How close is it?

On the room-acoustic measures of ISO 3382 (decay time, clarity, loudness and width, in eight octaves), this is the share of results that differ by less than a listener is expected to notice:

| Compared | Average | Lowest program |
|---|---|---|
| Vapor7 against the M7 responses | <!--VAPOR-->91<!----> % | <!--LOWEST-->78<!----> % |
| Takes of the M7 responses against each other | <!--REF-->93<!----> % | <!--REFLOWEST-->73<!----> % |
| Vapor480, each take against the 480L response it was modelled on | <!--LEX-->89<!----> % | <!--LEXLOWEST-->69<!----> % |
| The 480L responses of one program against each other (46 programs with several) | <!--LEXREF-->83<!----> % | <!--LEXREFLOWEST-->54<!----> % |
| Vapor960, each take against the 960L response it was modelled on | <!--L960-->93<!----> % | <!--L960LOWEST-->71<!----> % |

Some programs, mostly small rooms, differ noticeably from one M7 response to the next, so the lowest scores have a natural limit. For every Vapor7 program we compared four new takes, not used for fitting or choosing, with all eight M7 responses, and those eight with each other. Vapor480 and Vapor960 had the easier test: their takes are compared with the very responses they were modelled on, so do not rank the sets by these figures. Vapor960 has one response for each program, and seven of its eight takes move away from it on purpose. Vapor6000, VaporVelvet, VaporImpossible, VaporHalls and VaporPlaces are not part of this comparison. Measures are not ears, so please judge by listening.

## Build from source

You need CMake 3.16 or newer and a C++17 compiler.

```sh
git clone --recurse-submodules https://github.com/chmaha/vapor.git
cd vapor
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target vapor_cli
```

Then put `Vapor7.irdata`, `Vapor480.irdata`, `Vapor960.irdata`, `Vapor6000.irdata`, `VaporVelvet.irdata`, `VaporImpossible.irdata`, `VaporHalls.irdata`, `VaporPlaces.irdata` or any of them from the [releases page](https://github.com/chmaha/vapor/releases) beside the program.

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

Vapor is free software under the [GNU General Public License, version 3](LICENSE). You may use the impulse responses in any music, free or paid. No credit is needed for that. FLAC files are written with [libFLAC](https://github.com/xiph/flac), which has its own licence.

VaporPlaces is based on recordings from [OpenAIR](https://www.openairlib.net), University of York, under the [Creative Commons Attribution 4.0 licence](https://creativecommons.org/licenses/by/4.0/). They were changed: cleaned, modelled and generated again. If you share the files of this set, keep its credits with them.

Alex Duffell, Aishwarya Sridhar, Zhong Li: Jack Lyons Concert Hall, York; Leandro Rodiño, Alejandro Bidondo, Nahuel Cacavelos: Usina del Arte, Buenos Aires; Alexander Vilkaitis, Ilias Antonopoulos, Joska De Langen, Xuan Liu: Central Hall, York; Ben Lavin, Darren Robinson, Ya-Hsin Chou: Dixon Studio Theatre, York; Oliver McIntyre, Benjamin Tsui, Elizabeth Wilson: Guildhall Council Chamber, York; James Cadwallader: Woman's Club, Spokane; Pierce Hening, Georgios Stamou, David Rivas Méndez: Rymer Auditorium, York; Matt Rogalsky: Marble Hall, Elveden, Smoking Room, Elveden; OpenAIR: Genesis Live Room, York, Cave, Creswell Crags, Creswell Gorge; Damian T. Murphy: York Minster, St Andrew's, Lyddington, Hamilton Mausoleum, Tyndall Bruce Monument, Maes Howe Tomb, Orkney, Bottle Dungeon, Falkland, Reactor Hall, Stockholm, Chocolate Factory Warehouse, Factory Typing Room, Royal Tennis Court, Falkland; Marcin Gorzel, Gavin Kearney, Aglaia Foteinou, Sorrel Hoare, Simon Shelley: Lady Chapel, St Albans; Adam Townsell: First Baptist, Nashville, St George's Episcopal; Aglaia Foteinou, Simon Shelley: St Margaret's, York, St Margaret's Near, York, Sports Hall, York; Aglaia Foteinou, Damian T. Murphy: St Patrick's, Patrington; Marc Ciufo Green, Michael Lovedee-Turner, Yuchen Gong: Heslington Church, York; Gerardo de J. Cabrera Morán, Shuang Feng, Li Yin: All Saints, York; Steve Oxnard, Damian Murphy: St Mary's Abbey (Model); Francis Stevens: Newgrange Tomb; Jack Smith, Juan García, Hashim Riaz, Pau Rosell: Hoffmann Lime Kiln; Andrew Chadwick, Simon Shelley: Gill Heads Mine, Railway Tunnel Middle, Railway Tunnel Entrance, Troller's Gill, Koli Forest, Summer, Koli Forest, Winter; Gavin Davies, Ignacio Gomez-Lanzaco, James Geary, Thomas Wood: Spring Lane Stairwell; Francis Stevens, Simon Shelley: Alcuin Courtyard, York.

Vapor is not affiliated with or endorsed by Bricasti Design, Lexicon, Harman, TC Electronic or Music Tribe, nor with any building, venue or person named in the sets. These names and their products are mentioned only to say what the sets are modelled on or whose sound they are in the style of.
