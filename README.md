# Vapor

Vapor generates reverb impulse responses from a small data file. Every sample is generated; there are no recordings inside.

The first set, **Vapor7**, has 221 reverbs modelled on the Bricasti M7. The models were fitted to measurements of existing impulse responses.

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
