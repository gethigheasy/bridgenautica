param(
    [Parameter(Mandatory = $true)]
    [string]$GameAssembly,

    [Parameter(Mandatory = $true)]
    [string]$Metadata,

    [string]$UnityVersion = "2017.4.40f1",
    [string]$BuildId = "local",
    [string]$OutputRoot = "$PSScriptRoot\..\generated"
)

$ErrorActionPreference = "Stop"

$toolsDir = Join-Path $PSScriptRoot "Il2CppInspectorRedux"
$cli = Get-ChildItem -Path $toolsDir -Recurse -Filter "Il2CppInspector.Redux.CLI.exe" -ErrorAction SilentlyContinue | Select-Object -First 1

if (-not $cli) {
    Write-Host "Il2CppInspectorRedux CLI not found. Download the latest release to tools/Il2CppInspectorRedux/"
    Write-Host "https://github.com/LukeFZ/Il2CppInspectorRedux/releases"
    exit 1
}

if (-not (Test-Path $GameAssembly)) {
    Write-Error "GameAssembly.dll not found: $GameAssembly"
}

if (-not (Test-Path $Metadata)) {
    Write-Error "global-metadata.dat not found: $Metadata"
}

$outputDir = Join-Path $OutputRoot "subnautica_$BuildId"
New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

Write-Host "Generating scaffolding into $outputDir"

& $cli.FullName process `
    $GameAssembly `
    $Metadata `
    --unity-version $UnityVersion `
    --output $outputDir `
    --cpp-scaffolding

if ($LASTEXITCODE -ne 0) {
    Write-Error "Il2CppInspectorRedux failed with exit code $LASTEXITCODE"
}

$functions = Join-Path $outputDir "il2cpp-functions.h"
if (Test-Path $functions) {
    python (Join-Path $PSScriptRoot "trim_functions.py") $functions $functions
}

Write-Host ""
Write-Host "Done. Configure CMake with:"
Write-Host "  cmake -B build -DBRIDGENAUTICA_GENERATED_DIR=`"$outputDir`""
