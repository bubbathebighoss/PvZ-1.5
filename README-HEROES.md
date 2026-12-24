# PvZ 1.5 Heroes — native port 0.1.1

The third plant tab is **HEROES PAGE**, directly next to **PAGE 2**. It is shared by the plant chooser, Almanac, and Imitater picker. Existing PvZ 1.5 plants remain available on the other pages.

This source tree contains the supplied PvZ 1.5 C++ project and its mod artwork, the native Heroes code, editable default Heroes PNG/WAV assets, and the generated embedded resource data. It contains no GOTY `main.pak`, `properties` folder, Windows game executable, or game DLLs.

There are 28 Heroes, including Toadette. Each uses one default single-player appearance. Hero skin switching, alternate palettes, and color cycling are absent. Artwork is read from the executable and cached in memory; Heroes do not use save-folder image overrides.

The port imports 415 move definitions and adds the 21 shared spin attacks used by the Fusion controllers. Combat is adapted to the native PvZ engine. DeMille and Alesa cost 350 sun, detect zombies anywhere on the lawn, and choose attacks automatically at unlimited range. Other Heroes retain lane targeting. Planting and actual round changes trigger MUGEN introductions; reopening menus does not. Existing death frames, character sounds, rise/fall motion and fading are included.

## Editing the assets

- `heroes-assets/graphics/`: 747 editable default sprite PNGs, arranged by their original character/frame paths.
- `heroes-assets/sounds/`: 339 existing sound effects and voices as PCM WAV files.
- `heroes-assets/catalogue.json`: character definitions, frame timing, geometry, moves, intros and death sequences.
- `heroes-assets/manifest.json`: asset paths and baseline checksums.
- `src/Lawn/Heroes*.cpp`, `Heroes*.h`, `HeroRoundGate.h`: native controllers and embedded data.

After editing PNGs, WAVs or the catalogue, regenerate the embedded resources:

```sh
python3 tools/heroes/build_assets.py
```

The script uses the editable assets in this tree. It does not require the Fusion DLL, Unity, a connected library, or game execution. Keep a sprite's canvas size/origin consistent, or update its `frameGeometry` entry. New characters also require a native `SeedType` and plant-definition registration; generated registration snippets are provided in `tools/heroes/`.

## Building

Install CMake, a C++20 compiler, SDL3, SDL3_mixer, libopenmpt, libpng, libjpeg and zlib. The project uses the native engine, so BepInEx is not part of this build.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
```

On this Mac, the working SDK is `/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk`. If the default toolchain points to the incompatible 27.0 SDK, select 26.5 explicitly with `-DCMAKE_OSX_SYSROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk` when configuring CMake.

Generated C++ resource files are already included, so asset regeneration is optional for an unchanged build. The one-time generated metadata initializer is compiled without optimization; gameplay code retains the normal release optimization settings.

The supplied Mac binary targets Apple Silicon and macOS 26.5 or newer. It was compiled with SDL 3.4.22, SDL_mixer 3.2.4 and libopenmpt 0.8.10, plus PNG/JPEG/zlib. Dependency versions and the private-symbol adjustment used for static linking are recorded in `HeroesBuildInfo.json`.

## Playing

Use the separate playable package. Its launcher reads `GameData/main.pak` and `GameData/properties/` and keeps saves under `~/Library/Application Support/PvZ 1.5 Heroes`. Those GOTY assets are deliberately outside this source tree/archive.

## Validation

Production page-routing and animation-timing code was exercised in standalone fixtures. The checks cover all 28 Heroes, original plant/Gods entries, Imitater paging, full/compact layouts, menu reopening and frame timing. All 123 original native plant IDs remain unchanged.

All 747 default image payloads and all 339 PCM sound payloads were compared with the supplied local Fusion resources. Editable assets regenerate the embedded resource files identically. The native Mac build compiles and links successfully.

The game and audio playback have not been launched. Rendering, gameplay behavior and performance still need a manual play test.

## 0.1.1 packet portrait correction

Hero artwork fits inside each packet picture area, centered using visible pixels rather than lawn foot origins. The shared packet path preserves price clearance, tint and clipping at every packet scale. Run `python3 tests/heroes/check_packets.py` for the standalone production-renderer regression fixture; it does not start the game.
