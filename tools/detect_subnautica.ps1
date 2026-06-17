param(
    [string[]]$SearchRoots = @(
        "D:\SteamLibrary\steamapps\common\Subnautica",
        "C:\Program Files (x86)\Steam\steamapps\common\Subnautica",
        "C:\Program Files\Epic Games\Subnautica"
    )
)

$install = $null
foreach ($root in $SearchRoots) {
    if (Test-Path "$root\Subnautica.exe") {
        $install = $root
        break
    }
}

if (-not $install) {
    Write-Host "Subnautica nao encontrado nos caminhos padrao." -ForegroundColor Red
    Write-Host "Passe o caminho manualmente para generate_scaffolding.ps1"
    exit 1
}

$gameAssembly = Join-Path $install "GameAssembly.dll"
$metadata = Join-Path $install "Subnautica_Data\il2cpp_data\Metadata\global-metadata.dat"
$managed = Join-Path $install "Subnautica_Data\Managed\Assembly-CSharp.dll"
$bepInEx = Join-Path $install "BepInEx"

Write-Host "=== Subnautica detectado ===" -ForegroundColor Cyan
Write-Host "Pasta: $install"
Write-Host ""

if (Test-Path $gameAssembly) {
    Write-Host "Tipo: IL2CPP (compativel com Bridgenautica)" -ForegroundColor Green
    Write-Host "GameAssembly.dll: $gameAssembly"
    Write-Host "Metadata: $metadata"
    if (-not (Test-Path $metadata)) {
        Write-Host "AVISO: global-metadata.dat nao encontrado." -ForegroundColor Yellow
    }
    Write-Host ""
    Write-Host "Proximo passo:"
    Write-Host "  .\tools\generate_scaffolding.ps1 -GameAssembly `"$gameAssembly`" -Metadata `"$metadata`" -BuildId local"
}
elseif (Test-Path $managed) {
    Write-Host "Tipo: Mono/Legacy (NAO compativel com Bridgenautica)" -ForegroundColor Yellow
    Write-Host "Assembly-CSharp.dll: $managed"
    if (Test-Path $bepInEx) {
        Write-Host "BepInEx detectado: $bepInEx"
    }
    Write-Host ""
    Write-Host "Para usar Bridgenautica, troque para a versao IL2CPP na Steam:"
    Write-Host "  Biblioteca -> Subnautica -> Propriedades -> Betas -> selecione 'none' (padrao)"
    Write-Host "  Aguarde o jogo atualizar ate aparecer GameAssembly.dll na pasta do jogo."
    Write-Host ""
    Write-Host "Mods C# atuais (BepInEx) funcionam na versao Legacy; Bridgenautica precisa da versao IL2CPP."
}
else {
    Write-Host "Nao foi possivel determinar o tipo da instalacao." -ForegroundColor Red
}
