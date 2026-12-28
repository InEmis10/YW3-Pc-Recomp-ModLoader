# Affiche en direct le journal de la session de jeu qui démarre (Data\Logs\session-*.log),
# puis s'arrête tout seul quand le jeu se ferme.
# Fait pour être lancé en même temps que "play" (configuration Compound de CLion).
param(
    [string]$Game = "$env:USERPROFILE\Desktop\YKW3-PC-Builder",
    [int]$TimeoutSeconds = 300   # temps max pour que le jeu démarre (compilation comprise)
)

$logs = Join-Path $Game "Data\Logs"
$start = (Get-Date).AddSeconds(-2)

# 1. Attendre le journal de CETTE session (et pas celui de la précédente)
Write-Host "En attente du jeu..."
$log = $null
while (-not $log) {
    $log = Get-ChildItem (Join-Path $logs "session-*.log") -ErrorAction SilentlyContinue |
        Where-Object { $_.CreationTime -ge $start } |
        Sort-Object CreationTime | Select-Object -Last 1
    if (-not $log) {
        if (((Get-Date) - $start).TotalSeconds -gt $TimeoutSeconds) {
            Write-Host "Le jeu n'a pas démarré après $TimeoutSeconds s."
            exit 1
        }
        Start-Sleep -Milliseconds 250
    }
}
Write-Host "== $($log.Name)"

# 2. Suivre le fichier tant que le jeu tourne
function Test-GameRunning {
    [bool](Get-Process Engine -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$Game\*" })
}

# partage ReadWrite : le jeu continue d'écrire pendant qu'on lit
$stream = [System.IO.File]::Open($log.FullName, 'Open', 'Read', 'ReadWrite, Delete')
$reader = New-Object System.IO.StreamReader($stream, [System.Text.Encoding]::UTF8)
try {
    while ($true) {
        $line = $reader.ReadLine()
        if ($null -ne $line) { Write-Host $line; continue }
        if (-not (Test-GameRunning)) { break }   # plus rien à lire et le jeu est fermé
        Start-Sleep -Milliseconds 200
    }
    # dernières lignes écrites juste avant la fermeture
    while ($null -ne ($line = $reader.ReadLine())) { Write-Host $line }
} finally {
    $reader.Close()
}
Write-Host "== jeu fermé"
