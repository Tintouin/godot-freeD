# Compile Godot-FreeD pour Windows (debug + release) et range les DLL dans project/addons/godot-freed/bin/windows/.
# Usage (PowerShell, dans le dossier godot-godot-freed) :
#   powershell -ExecutionPolicy Bypass -File scripts\build-windows.ps1
[CmdletBinding()]
param([switch]$SkipInstall)

$ErrorActionPreference = 'Continue'  # les codes de retour ($LASTEXITCODE) sont vérifiés à la main
Set-Location -Path (Join-Path $PSScriptRoot '..')

function Write-Step($t) { Write-Host "`n=== $t ===" -ForegroundColor Cyan }
function Fail($t) { Write-Host "ERREUR : $t" -ForegroundColor Red; exit 1 }

Write-Step 'Vérification des prérequis'

# 1. Python
$py = $null
foreach ($c in @('py -3', 'python', 'python3')) {
    try { $v = & cmd /c "$c --version 2>&1"; if ($LASTEXITCODE -eq 0 -and $v -match 'Python 3') { $py = $c; break } } catch {}
}
if (-not $py) { Fail "Python 3 introuvable. Installer Python 3.12 depuis python.org et cocher « Add python.exe to PATH »." }
Write-Host "Python : $py  ($v)"

# 2. SCons
$null = & cmd /c "$py -m SCons --version 2>&1"
if ($LASTEXITCODE -ne 0) {
    if ($SkipInstall) { Fail "SCons absent. Lancer sans -SkipInstall ou exécuter : $py -m pip install scons" }
    Write-Host "SCons absent : installation..."
    & cmd /c "$py -m pip install --user scons"
    if ($LASTEXITCODE -ne 0) { Fail "échec de l'installation de SCons" }
}
$sconsVersion = & cmd /c "$py -m SCons --version 2>&1" | Select-Object -First 1
Write-Host "SCons : $sconsVersion"

# 3. Visual Studio (compilateur C++ MSVC)
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) {
    Fail "Visual Studio Build Tools introuvable. Installer « Visual Studio Build Tools 2022 » (microsoft.com/visualstudio/downloads) et cocher la charge de travail « Développement Desktop en C++ »."
}
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { Fail "Aucune installation Visual Studio avec les outils C++. Ajouter la charge « Développement Desktop en C++ » via le Visual Studio Installer." }
Write-Host "MSVC : $vs"

# 4. Godot-cpp présent ?
if (-not (Test-Path 'godot-cpp\SConstruct')) {
    Fail "godot-cpp absent. Depuis le dossier du dépôt : git submodule update --init --recursive (ou dézipper le dépôt complet)."
}

Write-Step 'Compilation (debug puis release)'
$jobs = [int]$env:NUMBER_OF_PROCESSORS
foreach ($target in @('template_debug', 'template_release')) {
    Write-Host "-- cible : $target"
    & cmd /c "$py -m SCons platform=windows arch=x86_64 precision=single target=$target -j$jobs"
    if ($LASTEXITCODE -ne 0) { Fail "la compilation $target a échoué (voir les messages ci-dessus)" }
}

Write-Step 'Vérification des fichiers produits'
$bin = 'project\addons\godot-freed\bin\windows'
$expected = @(
    'godot-freed.windows.template_debug.x86_64.dll',
    'godot-freed.windows.template_release.x86_64.dll'
)
$ok = $true
foreach ($f in $expected) {
    $p = Join-Path $bin $f
    if (Test-Path $p) { Write-Host "OK  $p ($([math]::Round((Get-Item $p).Length/1KB)) Ko)" }
    else { Write-Host "MANQUANT : $p" -ForegroundColor Red; $ok = $false }
}
if (-not $ok) { Fail "fichiers manquants" }

Write-Host "`nCompilation terminée. Ouvrir le dossier project\ dans Godot 4.3 ou plus récent." -ForegroundColor Green
