# Vapor

Vapor generates reverb impulse responses from a small data file. Every sample is generated; there are no recordings inside.

The first set, **Vapor7**, has 221 reverbs modelled on the Bricasti M7. The models were fitted to measurements of existing impulse responses.

## What it makes

| Format | For |
|---|---|
| `pack` | One `.irpack` file with eight takes of every reverb, made for **[Sublime7](https://chmaha.github.io/sublime7/)** ([source](https://github.com/chmaha/sublime7)), the free true stereo and surround convolution reverb. Sublime7 moves between the eight takes while it plays. |
| `quad` | True stereo FLAC or WAV files, 4 channels (LL LR RL RR), for any convolution reverb that takes true stereo files |
| `mono` | Mono to stereo FLAC or WAV files, 2 channels, for any convolution reverb |

Support for `.irpack` files is coming to Sublime7; released versions cannot load them yet. The layout is documented in [cli/pack.h](cli/pack.h), so other programs can read them too.

## Build

```
git clone --recurse-submodules https://github.com/chmaha/vapor.git
cd vapor
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target vapor_cli
```

`build/vapor --help` lists every option. The tool needs the data file `Vapor7.irdata`.

## Licence

GPL-3.0. See [LICENSE](LICENSE). FLAC, in `thirdparty/flac`, has its own licence.

Vapor is not affiliated with or endorsed by Bricasti Design. Bricasti and M7 are named only to say what Vapor7 is modelled on.
