# Install build tools by extracting buildTools.zip into the Tools directory

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$zipPath   = Join-Path $scriptDir "buildTools.zip"
$destDir   = $scriptDir

if (-not (Test-Path $zipPath)) {
    Write-Error "buildTools.zip not found at: $zipPath"
    exit 1
}

Write-Host "Extracting '$zipPath' to '$destDir'..."
Expand-Archive -Path $zipPath -DestinationPath $destDir -Force
Write-Host "Build tools installed successfully."
