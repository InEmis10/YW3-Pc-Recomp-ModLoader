# Installe le chargeur de mods de Yo-kai Watch 3 (YW3ModLoader) dans le dossier du jeu.
#
#   Clic droit sur ce fichier > « Exécuter avec PowerShell »
#
# Options (depuis une console PowerShell) :
#   .\installer.ps1 -Dossier "D:\Jeux\YKW3-PC"    dossier du jeu, sans le demander
#   .\installer.ps1 -Rom "D:\Roms\yw3.3ds"        ROM à mettre dans le raccourci
#   .\installer.ps1 -SansRaccourci                pas de raccourci sur le Bureau
#   .\installer.ps1 -Desinstaller                 retire le chargeur (garde mods et sauvegardes)
#
# Aucun droit d'administrateur n'est nécessaire. Rien n'est envoyé sur Internet.

param(
    [string]$Dossier,
    [string]$Rom,
    [switch]$SansRaccourci,
    [switch]$Desinstaller
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms

$Fichiers = @('YW3Mods.exe', 'yw3_modloader.dll')
$NomRaccourci = 'Yo-kai Watch 3 (mods).lnk'
$Source = $PSScriptRoot

function Write-Etape([string]$texte) { Write-Host "-> $texte" -ForegroundColor Cyan }
function Write-Ok([string]$texte) { Write-Host "   $texte" -ForegroundColor Green }
function Write-Attention([string]$texte) { Write-Host "   $texte" -ForegroundColor Yellow }

function Stop-Installation([string]$texte) {
    Write-Host ""
    Write-Host "Erreur : $texte" -ForegroundColor Red
    Read-Pause
    exit 1
}

function Read-Pause {
    # fenêtre ouverte par « Exécuter avec PowerShell » : on la laisse lisible avant qu'elle se ferme
    if ([Environment]::UserInteractive -and $Host.Name -eq 'ConsoleHost') {
        Write-Host ""
        Read-Host "Appuie sur Entrée pour fermer" | Out-Null
    }
}

function Test-DossierJeu([string]$chemin) {
    return $chemin -and (Test-Path -LiteralPath (Join-Path $chemin 'Engine.exe'))
}

# Fenêtre « Choisir un dossier » ; $null si annulé.
function Select-DossierJeu {
    $dlg = New-Object System.Windows.Forms.FolderBrowserDialog
    $dlg.Description = "Choisis le dossier de Yo-kai Watch 3 PC (celui qui contient Engine.exe)"
    $dlg.ShowNewFolderButton = $false
    if ($dlg.ShowDialog() -eq [System.Windows.Forms.DialogResult]::OK) { return $dlg.SelectedPath }
    return $null
}

# Fenêtre « Choisir un fichier » pour la ROM ; $null si annulé.
function Select-Rom([string]$depart) {
    $dlg = New-Object System.Windows.Forms.OpenFileDialog
    $dlg.Title = "Choisis la ROM de Yo-kai Watch 3 (.3ds)"
    $dlg.Filter = "ROM 3DS (*.3ds;*.cci)|*.3ds;*.cci|Tous les fichiers (*.*)|*.*"
    if ($depart -and (Test-Path -LiteralPath $depart)) { $dlg.InitialDirectory = $depart }
    if ($dlg.ShowDialog() -eq [System.Windows.Forms.DialogResult]::OK) { return $dlg.FileName }
    return $null
}

# Première ligne de Data\LastGame.txt : la dernière ROM ouverte par le jeu, si elle existe encore.
function Get-DerniereRom([string]$jeu) {
    $txt = Join-Path $jeu 'Data\LastGame.txt'
    if (-not (Test-Path -LiteralPath $txt)) { return $null }
    $ligne = Get-Content -LiteralPath $txt -TotalCount 1 -Encoding UTF8
    if ($ligne) { $ligne = $ligne.Trim() }
    if ($ligne -and (Test-Path -LiteralPath $ligne)) { return $ligne }
    return $null
}

# Le jeu ou le lanceur tourne depuis ce dossier : les fichiers seraient verrouillés.
function Test-JeuOuvert([string]$jeu) {
    foreach ($p in Get-Process -Name 'Engine', 'YW3Mods' -ErrorAction SilentlyContinue) {
        try { if ($p.Path -and $p.Path.StartsWith($jeu, [StringComparison]::OrdinalIgnoreCase)) { return $true } } catch {}
    }
    return $false
}

function Get-CheminRaccourci {
    return Join-Path ([Environment]::GetFolderPath('Desktop')) $NomRaccourci
}

# --- dossier du jeu ---------------------------------------------------------------------------------
Write-Host ""
Write-Host "YW3ModLoader : chargeur de mods de Yo-kai Watch 3 PC" -ForegroundColor White
Write-Host ""
Write-Etape "Dossier du jeu"

if ($Dossier) {
    if (-not (Test-DossierJeu $Dossier)) { Stop-Installation "pas d'Engine.exe dans $Dossier" }
} elseif (Test-DossierJeu $Source) {
    $Dossier = $Source # zip décompressé directement dans le dossier du jeu
} else {
    while ($true) {
        $Dossier = Select-DossierJeu
        if (-not $Dossier) { Stop-Installation "aucun dossier choisi" }
        if (Test-DossierJeu $Dossier) { break }
        [System.Windows.Forms.MessageBox]::Show(
            "Ce dossier ne contient pas Engine.exe.`nChoisis le dossier où est installé Yo-kai Watch 3 PC.",
            "YW3ModLoader", 'OK', 'Warning') | Out-Null
    }
}
$Dossier = (Resolve-Path -LiteralPath $Dossier).Path
Write-Ok $Dossier

if (Test-JeuOuvert $Dossier) { Stop-Installation "le jeu est ouvert : ferme-le puis relance l'installation" }

# --- désinstallation --------------------------------------------------------------------------------
if ($Desinstaller) {
    Write-Etape "Désinstallation"
    foreach ($f in $Fichiers + @('Data\mods\yw3_modloader.log')) {
        $c = Join-Path $Dossier $f
        if (Test-Path -LiteralPath $c) { Remove-Item -LiteralPath $c -Force; Write-Ok "retiré : $f" }
    }
    $lnk = Get-CheminRaccourci
    if (Test-Path -LiteralPath $lnk) { Remove-Item -LiteralPath $lnk -Force; Write-Ok "retiré : raccourci du Bureau" }
    Write-Host ""
    Write-Host "Chargeur retiré. Les mods (Data\mods\yw3) et les sauvegardes sont gardés." -ForegroundColor Green
    Read-Pause
    exit 0
}

# --- fichiers à installer ---------------------------------------------------------------------------
foreach ($f in $Fichiers) {
    if (-not (Test-Path -LiteralPath (Join-Path $Source $f))) {
        Stop-Installation "$f manque à côté d'installer.ps1 : décompresse tout le zip avant de lancer le script"
    }
}

# --- ROM ----------------------------------------------------------------------------------------------
Write-Etape "ROM"
$ArgRom = $null
if ($Rom) {
    if (-not (Test-Path -LiteralPath $Rom)) { Stop-Installation "ROM introuvable : $Rom" }
    $ArgRom = (Resolve-Path -LiteralPath $Rom).Path
    Write-Ok "$ArgRom (dans le raccourci)"
} else {
    $derniere = Get-DerniereRom $Dossier
    if ($derniere) {
        Write-Ok "$derniere (dernière ROM ouverte par le jeu, rien à faire)"
    } else {
        Write-Attention "Le jeu n'a pas encore de ROM connue (Data\LastGame.txt)."
        $ArgRom = Select-Rom $Dossier
        if ($ArgRom) {
            Write-Ok "$ArgRom (dans le raccourci)"
        } else {
            Write-Attention "Aucune ROM choisie : lance le jeu une fois normalement (Engine.exe) avant d'utiliser les mods."
        }
    }
}

# --- copie --------------------------------------------------------------------------------------------
Write-Etape "Copie"
foreach ($f in $Fichiers) {
    $de = Join-Path $Source $f
    $vers = Join-Path $Dossier $f
    if ((Resolve-Path -LiteralPath $de).Path -ne $vers) {
        Copy-Item -LiteralPath $de -Destination $vers -Force
    }
    # fichiers venus d'un zip téléchargé : sans ça, Windows les bloque ou avertit à chaque lancement
    Unblock-File -LiteralPath $vers -ErrorAction SilentlyContinue
    Write-Ok $f
}
$mods = Join-Path $Dossier 'Data\mods\yw3'
if (-not (Test-Path -LiteralPath $mods)) { New-Item -ItemType Directory -Path $mods | Out-Null }
Write-Ok "Data\mods\yw3 (dossier des mods ; tes autres mods ne sont pas touchés)"

# mod de débogage, livré avec le chargeur : mis à jour s'il est là, en gardant ses réglages
$debogage = Join-Path $Source 'mods\debug_menu'
if (Test-Path -LiteralPath $debogage) {
    $vers = Join-Path $mods 'debug_menu'
    if (-not (Test-Path -LiteralPath $vers)) { New-Item -ItemType Directory -Path $vers | Out-Null }
    foreach ($f in Get-ChildItem -LiteralPath $debogage -File) {
        Copy-Item -LiteralPath $f.FullName -Destination $vers -Force
        Unblock-File -LiteralPath (Join-Path $vers $f.Name) -ErrorAction SilentlyContinue
    }
    Write-Ok "debug_menu (menu de débogage, F6 en jeu ; se désactive dans la fenêtre « Mods »)"
}

# --- raccourci ----------------------------------------------------------------------------------------
if (-not $SansRaccourci) {
    Write-Etape "Raccourci"
    $lnk = Get-CheminRaccourci
    $shell = New-Object -ComObject WScript.Shell
    $r = $shell.CreateShortcut($lnk)
    $r.TargetPath = Join-Path $Dossier 'YW3Mods.exe'
    $r.WorkingDirectory = $Dossier
    $r.IconLocation = (Join-Path $Dossier 'Engine.exe') + ',0'
    $r.Description = 'Yo-kai Watch 3 avec les mods'
    if ($ArgRom) { $r.Arguments = '"' + $ArgRom + '"' }
    $r.Save()
    Write-Ok "Bureau : $NomRaccourci"
}

Write-Host ""
Write-Host "Installation terminée." -ForegroundColor Green
Write-Host "Lance le jeu avec le raccourci « Yo-kai Watch 3 (mods) », ou YW3Mods.exe dans le dossier du jeu."
Write-Host "Les mods vont dans : $mods"
Write-Host "F10 (ou R3 à la manette) ouvre la fenêtre « Mods »."
Read-Pause
