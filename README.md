# Bridgenautica

Open-source C++ SDK for high-performance **Subnautica** (IL2CPP) mods without relying on C#/BepInEx.

## What it is

Bridgenautica is an injectable DLL that:

1. Locates `GameAssembly.dll` in the game's memory
2. Attaches to the IL2CPP runtime
3. Installs hooks via [MinHook](https://github.com/TsudaKageyu/minhook)
4. Exposes a simple API for modders, e.g. `Subnautica::Player::GetOxygen()`

## Prerequisites

- Windows x64
- Visual Studio 2022 (Desktop development with C++)
- CMake 3.20+
- Python 3 (for `tools/trim_functions.py`)
- A legal copy of Subnautica
- [Il2CppInspectorRedux](https://github.com/LukeFZ/Il2CppInspectorRedux) (for IL2CPP scaffolding)

## Quick build (stub mode, without the game)

The repository includes `generated/stub/` so you can compile and test the structure without Subnautica installed:

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

The DLL is output to `build/bin/Release/BridgenauticaCore.dll`.

## Generate real Subnautica headers

Required files from your game installation:

```
Subnautica/GameAssembly.dll
Subnautica/Subnautica_Data/il2cpp_data/Metadata/global-metadata.dat
```

1. Download Il2CppInspectorRedux and extract it to `tools/Il2CppInspectorRedux/`
2. Run:

```powershell
.\tools\generate_scaffolding.ps1 `
  -GameAssembly "C:\path\Subnautica\GameAssembly.dll" `
  -Metadata "C:\path\Subnautica\Subnautica_Data\il2cpp_data\Metadata\global-metadata.dat" `
  -UnityVersion "2017.4.40f1" `
  -BuildId "71288"
```

3. Rebuild pointing at the generated folder:

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64 `
  -DBRIDGENAUTICA_GENERATED_DIR="D:/Bridgenautica/generated/subnautica_71288"
cmake --build build --config Release
```

The `trim_functions.py` script trims `il2cpp-functions.h` to the methods used by the SDK (compile in minutes, not hours).

## Inject into the game

1. Launch Subnautica and load a save
2. Use Cheat Engine (or another injector): attach to the process → Memory View → Tools → Inject DLL
3. Select `BridgenauticaCore.dll`
4. A debug console should appear with oxygen/health logs every 2 seconds

## API for modders

```cpp
#include <bridgenautica/bridgenautica.hpp>

float o2 = Subnautica::Player::GetOxygen();
float hp = Subnautica::Player::GetHealth();

Subnautica::LiveMixin::SetDamageMultiplier(0.5f); // half damage
```

Custom hooks:

```cpp
Bridgenautica::Hook::Install(target, detour, &original);
```

## Project structure

```
core/          Injectable DLL (init, hooks, bootstrap)
sdk/include/   Public C++ API
generated/     Il2CppInspector output (local stub + subnautica_<build>/)
examples/      Example mods
tools/         Generation and header-trimming scripts
```

## Per-build versioning

Each Subnautica patch can change offsets. Keep one folder per build:

```
generated/subnautica_71288/
generated/subnautica_72000/
```

Pass the correct path via `-DBRIDGENAUTICA_GENERATED_DIR` when configuring CMake.

## Legal notice

- Generated headers are derived from the game binary.
- **Do not redistribute** `GameAssembly.dll`, `global-metadata.dat`, or full dumps.
- Only modify copies of the game you own.
- This project is educational/community-driven; not affiliated with Unknown Worlds.

## References

- [Il2CppInspectorRedux](https://github.com/LukeFZ/Il2CppInspectorRedux)
- [Tutorial: IL2CPP DLL injection](https://katyscode.wordpress.com/2020/11/27/il2cppinspector-tutorial-how-to-create-use-and-debug-il2cpp-dll-injection-projects/)
- [Nautilus — Subnautica modding setup guide (C#)](https://subnauticamodding.github.io/Nautilus/guides/dev-setup.html)
- [Harmony — official documentation](https://harmony.pardeike.net/articles/basics.html)
- [BepInEx — documentation](https://docs.bepinex.dev/)

## Usage guide

For a step-by-step walkthrough (detecting your install, switching to IL2CPP, building, injecting), see [USAGE_GUIDE.md](USAGE_GUIDE.md).
