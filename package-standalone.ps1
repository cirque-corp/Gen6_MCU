param(
    [string]$OutputDir = '.\\dist',
    [string]$ArchiveBase = 'Oly1p2_CustomMeas_Standalone',
    [switch]$IncludeBuildOutputs
)

$ErrorActionPreference = 'Stop'

$repoRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$repoRoot = [System.IO.Path]::GetFullPath($repoRoot)
$outDir = [System.IO.Path]::GetFullPath((Join-Path $repoRoot $OutputDir))
New-Item -ItemType Directory -Path $outDir -Force | Out-Null

$timestamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$archivePath = Join-Path $outDir ($ArchiveBase + '-' + $timestamp + '.zip')
$hashPath = Join-Path $outDir ($ArchiveBase + '-' + $timestamp + '.sha256.txt')

$stagingDir = Join-Path $env:TEMP ('standalone-pack-' + [guid]::NewGuid().ToString())
New-Item -ItemType Directory -Path $stagingDir -Force | Out-Null

try {
    $files = Get-ChildItem -Path $repoRoot -Recurse -File -Force

    $filtered = foreach ($file in $files) {
        $full = [System.IO.Path]::GetFullPath($file.FullName)
        $relative = $full.Substring($repoRoot.TrimEnd('\\').Length + 1)

        if ($relative -like 'dist\\*') { continue }
        if ($relative -like '.git\\*') { continue }

        if (-not $IncludeBuildOutputs) {
            if ($relative -match '(^|\\)Debug(\\|$)') { continue }
            if ($relative -match '\\obj\\') { continue }
            if ($relative -match '\\.*\\.*\.(o|d)$') { continue }
            if ($relative -match '\\.*\\.*\.(elf|map|hex|bin|dis)$') { continue }
            if ($relative -match '_ASIC_Verilog\.hex$') { continue }
            if ($relative -match '_Checksum\.txt$') { continue }
            if ($relative -match 'objects\.rsp$') { continue }
            if ($relative -match 'prebuildStep_mapFileEntry\.txt$') { continue }
            if ($relative -match 'prebuildStep_versionControlRev\.h$') { continue }
            if ($relative -match 'bl_flash\.obj$') { continue }
            if ($relative -match '\.log$') { continue }
        }

        $file
    }

    foreach ($file in $filtered) {
        $full = [System.IO.Path]::GetFullPath($file.FullName)
        $relative = $full.Substring($repoRoot.TrimEnd('\\').Length + 1)
        $dest = Join-Path $stagingDir $relative
        $destDir = Split-Path -Path $dest -Parent
        New-Item -ItemType Directory -Path $destDir -Force | Out-Null
        Copy-Item -LiteralPath $full -Destination $dest -Force
    }

    if (Test-Path -LiteralPath $archivePath) {
        Remove-Item -LiteralPath $archivePath -Force
    }

    Compress-Archive -Path (Join-Path $stagingDir '*') -DestinationPath $archivePath -CompressionLevel Optimal

    $archiveHash = Get-FileHash -Path $archivePath -Algorithm SHA256
    Set-Content -Path $hashPath -Encoding Ascii -Value @(
        ('Archive: ' + $archivePath),
        ('SHA256: ' + $archiveHash.Hash)
    )

    Write-Host ('Created archive: ' + $archivePath)
    Write-Host ('Wrote hash file: ' + $hashPath)
}
finally {
    if (Test-Path -LiteralPath $stagingDir) {
        Remove-Item -LiteralPath $stagingDir -Recurse -Force
    }
}
