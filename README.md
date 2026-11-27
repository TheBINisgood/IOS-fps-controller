# Simple FPS Controller (Geode / iOS)

Standalone Geode mod scaffold targeting Geometry Dash **2.2091 (iOS)** and **Geode 6.0.0**.

## Setting
- FPS limit setting in Geode mod settings.
- Range: 30–240 FPS; default: 60; slider step: 30.
- Geode persists the setting; the mod applies the saved value on load and re-applies it when changed.
- The selected value is a requested frame interval; actual performance/refresh may be limited by the game, OS, and device.

## Source review status
- `mod.json`: JSON syntax validated locally.
- Setting listener uses explicit `int64_t` type, as required by Geode v6 listener API.
- C++ source reviewed for obvious issues, but **not compiled against the Geode SDK** in this environment. No `.geode` binary is included.

## Build

Install a Geode SDK matching Geode 6 and the target game version, and have CMake plus a compatible iOS toolchain available. Set `GEODE_SDK` to the SDK path, then configure/build using the Geode project's supported build workflow (or run `geode build` if the CLI is installed).

Example configure command:

```sh
cmake -S . -B build -DGEODE_SDK="$GEODE_SDK"
cmake --build build
```

If the SDK's packaging step is not invoked by this workflow, use the Geode CLI packaging command documented for your SDK/toolchain.
