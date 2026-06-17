# Usage guide — Bridgenautica + Subnautica

This guide walks you through the full flow from zero to injecting the DLL.

## Step 0 — Detect your installation

In PowerShell, from the project folder:

```powershell
cd D:\Bridgenautica
.\tools\detect_subnautica.ps1
```

The script reports:

| Output | Meaning |
|--------|---------|
| **IL2CPP** | `GameAssembly.dll` found — compatible with Bridgenautica |
| **Mono/Legacy** | `Assembly-CSharp.dll` found, no `GameAssembly.dll` — use BepInEx/C# mods instead |

**Bridgenautica only works with the IL2CPP version** of Subnautica. If you have the Legacy branch (common with BepInEx), you need to switch first.

### Switching to IL2CPP (Steam)

1. Close Subnautica
2. Steam → Library → **Subnautica** → right-click → **Properties**
3. **Betas** tab → set beta participation to **`none -`** (default)
4. Let Steam download the update (several GB)
5. Confirm this file exists:
   ```
   <SteamLibrary>\steamapps\common\Subnautica\GameAssembly.dll
   ```
6. Run `.\tools\detect_subnautica.ps1` again — it should report **IL2CPP**

> **Note:** Switching to IL2CPP may break older BepInEx mods. Back up your `BepInEx` folder if you want to revert later (Steam beta **legacy**).

---

## Step 1 — Install build tools

You need:

1. **[Visual Studio 2022](https://visualstudio.microsoft.com/)** → workload **Desktop development with C++**
2. **CMake** 3.20+
3. **Python 3**

Without Visual Studio, `cmake --build` will not work.

---

## Step 2 — Download Il2CppInspectorRedux

1. Open: https://github.com/LukeFZ/Il2CppInspectorRedux/releases
2. Download the latest release ZIP
3. Extract to:
   ```
   D:\Bridgenautica\tools\Il2CppInspectorRedux\
   ```
4. Confirm `Il2CppInspector.Redux.CLI.exe` exists inside that folder

---

## Step 3 — Generate game headers

**Only after** you have `GameAssembly.dll` (IL2CPP version):

```powershell
cd D:\Bridgenautica

.\tools\generate_scaffolding.ps1 `
  -GameAssembly "D:\SteamLibrary\steamapps\common\Subnautica\GameAssembly.dll" `
  -Metadata "D:\SteamLibrary\steamapps\common\Subnautica\Subnautica_Data\il2cpp_data\Metadata\global-metadata.dat" `
  -UnityVersion "2017.4.40f1" `
  -BuildId "steam"
```

This creates `generated\subnautica_steam\` with real game types and methods.

---

## Step 4 — Build Bridgenautica

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64 `
  -DBRIDGENAUTICA_GENERATED_DIR="D:/Bridgenautica/generated/subnautica_steam"

cmake --build build --config Release
```

Output DLL:

```
D:\Bridgenautica\build\bin\Release\BridgenauticaCore.dll
```

To test the structure **without** IL2CPP Subnautica (injection will not work against the real game):

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

(default: `generated/stub/`)

---

## Step 5 — Inject into the game

1. Launch **Subnautica** (IL2CPP version)
2. **Load a save** (do not inject from the main menu only)
3. Open **[Cheat Engine](https://www.cheatengine.org/)**
4. Select the `Subnautica.exe` process
5. **Memory View** → **Tools** → **Inject DLL**
6. Choose `BridgenauticaCore.dll`

### What you should see

- A black **console** window
- Logs every 2 seconds: `O2=... HP=...`
- Damage reduced by half (hook on `LiveMixin::TakeDamage`)

---

## Step 6 — Write your mod

Public API in `sdk/include/bridgenautica/`:

```cpp
#include <bridgenautica/bridgenautica.hpp>

float o2 = Subnautica::Player::GetOxygen();
float hp = Subnautica::Player::GetHealth();
Subnautica::LiveMixin::SetDamageMultiplier(0.5f);
```

Example logic today:

- `core/src/bootstrap.cpp` — oxygen logger
- `core/src/hooks.cpp` — damage hook

---

## Flow overview

```
[Steam IL2CPP]  GameAssembly.dll + global-metadata.dat
        |
        v
Il2CppInspectorRedux  -->  generated/subnautica_steam/
        |
        v
cmake + Visual Studio  -->  BridgenauticaCore.dll
        |
        v
Cheat Engine inject  -->  Subnautica running + save loaded
```

---

## Common issues

| Symptom | Fix |
|---------|-----|
| `detect_subnautica` reports Mono | Switch Steam beta to `none` and update |
| Il2CppInspector fails | Confirm `--unity-version` (try `2017.4.40f1`) |
| No Visual Studio | Install VS 2022 with C++ workload |
| DLL injects but crashes | **x64 Release** build; headers must match your game version |
| Antivirus blocks injection | Add an exception for the project folder |

---

## Which path to use?

| Goal | Tool |
|------|------|
| C# mods (Nautilus, etc.) | BepInEx on the **Legacy** branch |
| Native C++ mods, maximum performance | **Bridgenautica** on the **IL2CPP** branch |
