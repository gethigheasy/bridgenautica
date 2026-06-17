# Generated IL2CPP scaffolding

This folder holds Il2CppInspector output. **Do not commit** game-specific dumps (`subnautica_*`), only the `stub/` used for local development without the game installed.

## Layout

| Path | Purpose |
|------|---------|
| `stub/` | Minimal types and function pointers for building Bridgenautica without Subnautica |
| `subnautica_<build>/` | Real scaffolding from Il2CppInspectorRedux (created by you, gitignored) |

## Generate real headers

```powershell
.\tools\generate_scaffolding.ps1 `
  -GameAssembly "<path>\GameAssembly.dll" `
  -Metadata "<path>\Subnautica_Data\il2cpp_data\Metadata\global-metadata.dat" `
  -BuildId "<steam_build_id>"
```

After generation, trim large headers:

```powershell
python tools\trim_functions.py generated\subnautica_<build>\il2cpp-functions.h generated\subnautica_<build>\il2cpp-functions.h
```

## CMake

```powershell
cmake -B build -DBRIDGENAUTICA_GENERATED_DIR="D:/Bridgenautica/generated/subnautica_<build>"
```

Default (no flag) uses `generated/stub`.
