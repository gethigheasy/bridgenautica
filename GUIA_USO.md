# Guia prático — Bridgenautica + Subnautica

Este guia é para **sua instalação** e o fluxo completo do zero até injetar a DLL.

## Passo 0 — Detectar sua instalação

No PowerShell, na pasta do projeto:

```powershell
cd D:\Bridgenautica
.\tools\detect_subnautica.ps1
```

### Sua instalação atual (detectada)

| Item | Valor |
|------|-------|
| Pasta | `D:\SteamLibrary\steamapps\common\Subnautica` |
| Tipo | **Mono/Legacy** (tem `Assembly-CSharp.dll`, **sem** `GameAssembly.dll`) |
| Mod loader | BepInEx já instalado |

**Bridgenautica só funciona na versão IL2CPP** do Subnautica. A sua cópia hoje é a branch Legacy (ideal para mods C#/BepInEx, não para esta ponte C++).

### Como mudar para IL2CPP (Steam)

1. Feche o Subnautica
2. Steam → Biblioteca → **Subnautica** → botão direito → **Propriedades**
3. Aba **Betas** → em "Participação em betas", escolha **`none -`** (versão padrão)
4. O Steam vai baixar a atualização (~vários GB)
5. Confirme que existe o arquivo:
   ```
   D:\SteamLibrary\steamapps\common\Subnautica\GameAssembly.dll
   ```
6. Rode de novo: `.\tools\detect_subnautica.ps1` — deve mostrar **IL2CPP**

> **Nota:** Ao mudar para IL2CPP, mods BepInEx antigos podem parar de funcionar. Faça backup da pasta `BepInEx` se quiser voltar depois (beta **legacy** na Steam).

---

## Passo 1 — Instalar ferramentas de compilação

Você precisa de:

1. **[Visual Studio 2022](https://visualstudio.microsoft.com/)** → workload **"Desenvolvimento para Desktop com C++"**
2. **CMake** (já instalado)
3. **Python 3** (já instalado)

Sem o Visual Studio, o comando `cmake --build` não funciona nesta máquina.

---

## Passo 2 — Baixar Il2CppInspectorRedux

1. Abra: https://github.com/LukeFZ/Il2CppInspectorRedux/releases
2. Baixe o ZIP da última release
3. Extraia em:
   ```
   D:\Bridgenautica\tools\Il2CppInspectorRedux\
   ```
4. Deve existir algo como `Il2CppInspector.Redux.CLI.exe` dentro dessa pasta

---

## Passo 3 — Gerar os headers do jogo

**Só depois** de ter `GameAssembly.dll` (versão IL2CPP):

```powershell
cd D:\Bridgenautica

.\tools\generate_scaffolding.ps1 `
  -GameAssembly "D:\SteamLibrary\steamapps\common\Subnautica\GameAssembly.dll" `
  -Metadata "D:\SteamLibrary\steamapps\common\Subnautica\Subnautica_Data\il2cpp_data\Metadata\global-metadata.dat" `
  -UnityVersion "2017.4.40f1" `
  -BuildId "steam"
```

Isso cria `generated\subnautica_steam\` com os tipos e métodos reais do jogo.

---

## Passo 4 — Compilar o Bridgenautica

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64 `
  -DBRIDGENAUTICA_GENERATED_DIR="D:/Bridgenautica/generated/subnautica_steam"

cmake --build build --config Release
```

DLL gerada:

```
D:\Bridgenautica\build\bin\Release\BridgenauticaCore.dll
```

Para testar a estrutura **sem** o jogo IL2CPP (não injeta de verdade):

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

(uso padrão: `generated/stub/`)

---

## Passo 5 — Injetar no jogo

1. Abra o **Subnautica** (versão IL2CPP)
2. **Carregue um save** (não injete só no menu principal)
3. Abra o **[Cheat Engine](https://www.cheatengine.org/)**
4. Selecione o processo `Subnautica.exe`
5. **Memory View** → menu **Tools** → **Inject DLL**
6. Escolha `BridgenauticaCore.dll`

### O que você deve ver

- Uma janela de **console** preta
- Logs a cada 2 segundos: `O2=... HP=...`
- Dano reduzido pela metade (hook em `LiveMixin::TakeDamage`)

---

## Passo 6 — Escrever seu mod

API pública em `sdk/include/bridgenautica/`:

```cpp
#include <bridgenautica/bridgenautica.hpp>

float o2 = Subnautica::Player::GetOxygen();
float hp = Subnautica::Player::GetHealth();
Subnautica::LiveMixin::SetDamageMultiplier(0.5f);
```

Lógica de exemplo hoje em:

- `core/src/bootstrap.cpp` — logger de oxigênio
- `core/src/hooks.cpp` — hook de dano

---

## Resumo visual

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
Cheat Engine inject  -->  Subnautica rodando + save carregado
```

---

## Problemas comuns

| Sintoma | Solução |
|---------|---------|
| `detect_subnautica` diz Mono | Troque beta Steam para `none` e atualize |
| Il2CppInspector falha | Confirme `--unity-version` (tente `2017.4.40f1`) |
| Sem Visual Studio | Instale VS 2022 com C++ |
| DLL injeta mas crasha | Build **x64 Release**; headers devem ser da mesma versão do jogo |
| Antivírus bloqueia | Exceção para pasta do projeto |

---

## Qual caminho usar?

| Objetivo | Ferramenta |
|----------|------------|
| Mods C# (Nautilus, etc.) | BepInEx na branch **Legacy** (o que você tem hoje) |
| Mods C++ nativos, máximo desempenho | **Bridgenautica** na branch **IL2CPP** |
