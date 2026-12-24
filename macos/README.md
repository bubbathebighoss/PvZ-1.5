# Mac bundle layout

The supplied executable is Apple Silicon/macOS 26.5+. Build the native CMake target first. A bundle contains this launcher and the compiled executable:

```text
PvZ 1.5 Heroes.app/Contents/Info.plist
PvZ 1.5 Heroes.app/Contents/MacOS/PvZ15Heroes
PvZ 1.5 Heroes.app/Contents/MacOS/PvZ15Heroes-bin
```

`PvZ15Heroes` is the launcher source in this folder. `PvZ15Heroes-bin` is the compiled `pvz-portable` target. Place the app beside a `GameData` folder containing your locally owned `main.pak` and `properties/`. Those game assets are not part of the source archive. The launcher uses a separate Heroes save directory and accepts the native game's command-line arguments.

For local development, sign the binary and then the completed bundle ad hoc with `codesign --force --sign -`. Verify with `codesign --verify --deep --strict`. Build the bundle outside a cloud-synced folder if file-provider metadata interferes with signing. Do not launch it as a build verification step.
