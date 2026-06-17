# Bridgenautica

SDK C++ open-source para mods de alto desempenho no **Subnautica** (IL2CPP), sem depender de C#/BepInEx.

## O que é

Bridgenautica é uma DLL injetável que:

1. Localiza `GameAssembly.dll` na memória do jogo
2. Anexa ao runtime IL2CPP
3. Instala hooks via [MinHook](https://github.com/TsudaKageyu/minhook)
4. Expõe uma API simples para modders, por exemplo `Subnautica::Player::GetOxygen()`

## Pré-requisitos

- Windows x64
- Visual Studio 2022 (Desktop development with C++)
- CMake 3.20+
- Python 3 (para `tools/trim_functions.py`)
- Subnautica (óbvio)
- [Il2CppInspectorRedux](https://github.com/LukeFZ/Il2CppInspectorRedux) (para scaffolding IL2CPP)

## Build rápido (modo stub, sem o jogo)

O repositório inclui `generated/stub/` para compilar e testar a estrutura sem instalar o Subnautica:

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

A DLL sai em `build/bin/Release/BridgenauticaCore.dll`.

## Gerar headers reais do Subnautica

Arquivos necessários na instalação do jogo:

```
Subnautica/GameAssembly.dll
Subnautica/Subnautica_Data/il2cpp_data/Metadata/global-metadata.dat
```

1. Baixe o Il2CppInspectorRedux e extraia em `tools/Il2CppInspectorRedux/`
2. Execute:

```powershell
.\tools\generate_scaffolding.ps1 `
  -GameAssembly "C:\caminho\Subnautica\GameAssembly.dll" `
  -Metadata "C:\caminho\Subnautica\Subnautica_Data\il2cpp_data\Metadata\global-metadata.dat" `
  -UnityVersion "2017.4.40f1" `
  -BuildId "71288"
```

3. Recompile apontando para a pasta gerada:

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64 `
  -DBRIDGENAUTICA_GENERATED_DIR="D:/Bridgenautica/generated/subnautica_71288"
cmake --build build --config Release
```

O script `trim_functions.py` reduz `il2cpp-functions.h` aos métodos usados pelo SDK (compile em minutos, não horas).

## Injetar no jogo

1. Abra o Subnautica e carregue um save
2. Use Cheat Engine (ou outro injector): anexe ao processo → Memory View → Tools → Inject DLL
3. Selecione `BridgenauticaCore.dll`
4. Um console de debug deve aparecer com logs de oxigênio/vida a cada 2 segundos

## API para modders

```cpp
#include <bridgenautica/bridgenautica.hpp>

float o2 = Subnautica::Player::GetOxygen();
float hp = Subnautica::Player::GetHealth();

Subnautica::LiveMixin::SetDamageMultiplier(0.5f); // metade do dano
```

Hooks customizados:

```cpp
Bridgenautica::Hook::Install(target, detour, &original);
```

## Estrutura do projeto

```
core/          DLL injetável (init, hooks, bootstrap)
sdk/include/   API pública C++
generated/     Saída Il2CppInspector (stub local + subnautica_<build>/)
examples/      Mods de exemplo
tools/         Scripts de geração e trim de headers
```

## Versionamento por build

Cada patch do Subnautica pode mudar offsets. Mantenha uma pasta por build:

```
generated/subnautica_71288/
generated/subnautica_72000/
```

Passe o caminho correto em `-DBRIDGENAUTICA_GENERATED_DIR` ao configurar o CMake.

## Aviso legal

- Headers gerados são derivados do binário do jogo.
- **Não redistribua** `GameAssembly.dll`, `global-metadata.dat` nem dumps completos.
- Modifique apenas cópias do jogo que você possui.
- Este projeto é educacional/comunitário; não é afiliado à Unknown Worlds.

## Referências

- [Il2CppInspectorRedux](https://github.com/LukeFZ/Il2CppInspectorRedux)
- [Tutorial: DLL injection IL2CPP](https://katyscode.wordpress.com/2020/11/27/il2cppinspector-tutorial-how-to-create-use-and-debug-il2cpp-dll-injection-projects/)
- [Nautilus — guia de setup para modding Subnautica (C#)](https://subnauticamodding.github.io/Nautilus/guides/dev-setup.html)
- [Harmony — documentação oficial](https://harmony.pardeike.net/articles/basics.html)
- [BepInEx — documentação](https://docs.bepinex.dev/)
