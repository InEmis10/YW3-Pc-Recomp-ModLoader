# Publie une version sur GitHub.
#
#   1. compile, sans symboles, les trois zips (cible CMake paquets : chargeur, SDK, YokaiWatch3Editor) de la version de CMakeLists.txt ;
#   2. pousse la branche courante, puis l'etiquette V<version> (comme V0.0.1, V0.0.2) ;
#   3. cree la release GitHub : notes = data\patchnotes\<version>.md, zips en pieces jointes.
#      Avec gh (GitHub CLI) c'est automatique ; sans gh, le script ouvre la page de la release a
#      remplir dans le navigateur, copie les notes dans le presse-papiers et liste les zips a deposer.
#
# Avant : commiter (le script refuse s'il reste des modifications non commitees).
#
# Depuis PowerShell, dans data\scripts :   .\publish.ps1
# Depuis Git Bash ou ailleurs :            powershell -ExecutionPolicy Bypass -File data/scripts/publish.ps1
# Options : -Build <dossier> (defaut cmake-build-paquets), -Brouillon (release en brouillon),
#           -SansCompiler (zips deja faits)
param(
    [string]$Build = "cmake-build-paquets",
    [switch]$Brouillon,
    [switch]$SansCompiler
)
$ErrorActionPreference = "Stop"
$racine = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
Set-Location $racine

function Executer([string]$exe, [string[]]$arguments) {
    Write-Host "> $exe $($arguments -join ' ')"
    & $exe @arguments
    if ($LASTEXITCODE -ne 0) { throw "echec : $exe $($arguments -join ' ')" }
}

# --- version -----------------------------------------------------------------------------------
$cmakeTexte = Get-Content (Join-Path $racine "CMakeLists.txt") -Raw
if ($cmakeTexte -notmatch 'project\(Yw3ModLoader VERSION (\d+\.\d+\.\d+)') { throw "version introuvable dans CMakeLists.txt" }
$version = $Matches[1]
$tag = "V$version"
Write-Host "Version du projet : $version (etiquette $tag)"

$notes = Join-Path $racine "data\patchnotes\$version.md"
if (-not (Test-Path $notes)) { throw "notes de version absentes : $notes" }

# --- git : tout doit etre commite ----------------------------------------------------------------
if (git status --porcelain --untracked-files=no) { # les fichiers non suivis (.idea...) ne partent pas sur GitHub
    throw "des modifications ne sont pas commitees : faire git add puis git commit d'abord"
}
$branche = git rev-parse --abbrev-ref HEAD

# --- zips ----------------------------------------------------------------------------------------
$zips = @(
    (Join-Path $racine "$Build\release\YW3ModLoader-$version.zip"),
    (Join-Path $racine "$Build\editeur\YokaiWatch3Editor-$version.zip"),
    (Join-Path $racine "$Build\sdk\YW3ModSDK-$version.zip")
)
if (-not $SansCompiler) {
    $cmake = "C:\Program Files\JetBrains\CLion 2025.2.2\bin\cmake\win\x64\bin\cmake.exe"
    if (-not (Test-Path $cmake)) { $cmake = "cmake" }
    if (Test-Path "C:\msys64\ucrt64\bin") { $env:PATH = "C:\msys64\ucrt64\bin;$env:PATH" } # compilateur
    $config = @("-S", $racine, "-B", (Join-Path $racine $Build), "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Debug", "-DYW3_SANS_SYMBOLES=ON") # Debug : le code essaye en jeu
    $ninja = "C:\Program Files\JetBrains\CLion 2025.2.2\bin\ninja\win\x64\ninja.exe"
    if (Test-Path $ninja) { $config += "-DCMAKE_MAKE_PROGRAM=$ninja" }
    Executer $cmake $config
    Executer $cmake @("--build", (Join-Path $racine $Build), "--target", "paquets")
}
foreach ($z in $zips) {
    if (-not (Test-Path $z)) { throw "zip absent : $z" }
}

# --- envoi : branche puis etiquette ----------------------------------------------------------------
Executer "git" @("push", "origin", $branche)
if (-not (git tag --list $tag)) { Executer "git" @("tag", "-a", $tag, "-m", "Yw3ModLoader $version") }
Executer "git" @("push", "origin", $tag)

# --- release GitHub --------------------------------------------------------------------------------
if (Get-Command gh -ErrorAction SilentlyContinue) {
    $arguments = @("release", "create", $tag, "--title", "Yw3ModLoader $version", "--notes-file", $notes) + $zips
    if ($Brouillon) { $arguments += "--draft" }
    Executer "gh" $arguments
    Write-Host "Release $tag publiee."
} else {
    $url = (git remote get-url origin) -replace '^git@github\.com:', 'https://github.com/' -replace '\.git$', ''
    Get-Content $notes -Raw | Set-Clipboard
    Write-Host ""
    Write-Host "gh (GitHub CLI) absent : la release est a finir dans le navigateur (page ouverte)."
    Write-Host "  Titre : Yw3ModLoader $version"
    Write-Host "  Texte : deja dans le presse-papiers (Ctrl+V), copie de $notes"
    Write-Host "  Fichiers a deposer :"
    $zips | ForEach-Object { Write-Host "    $_" }
    Write-Host "Pour tout automatiser : winget install GitHub.cli, puis gh auth login"
    Start-Process "$url/releases/new?tag=$tag&title=Yw3ModLoader%20$version"
}
