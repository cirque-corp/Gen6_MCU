param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$SourceProjectName,

    [Parameter(Mandatory = $true, Position = 1)]
    [string]$DestinationProjectName,

    [switch]$Force
)

$ErrorActionPreference = 'Stop'

function Get-ProjectSuffix {
    param([string]$ProjectName)

    $parts = $ProjectName.Split('_', 2)
    if ($parts.Count -eq 2 -and -not [string]::IsNullOrWhiteSpace($parts[1])) {
        return $parts[1]
    }

    return $ProjectName
}

function Split-CamelCaseWords {
    param([string]$Value)

    if ([string]::IsNullOrWhiteSpace($Value)) {
        return @()
    }

    return [regex]::Matches($Value, '[A-Z]+(?=$|[A-Z][a-z])|[A-Z]?[a-z]+|[0-9]+') | ForEach-Object { $_.Value }
}

function Get-DisplayName {
    param([string]$ProjectSuffix)

    return (Split-CamelCaseWords -Value $ProjectSuffix) -join ' '
}

function Get-UpperSnakeCase {
    param([string]$ProjectSuffix)

    return ((Split-CamelCaseWords -Value $ProjectSuffix) | ForEach-Object { $_.ToUpperInvariant() }) -join '_'
}

function Get-BuildArtifactBase {
    param([string]$BuildConfigPath)

    if (-not (Test-Path -LiteralPath $BuildConfigPath)) {
        return $null
    }

    $config = & $BuildConfigPath
    if ($null -eq $config) {
        return $null
    }

    if ($config -is [System.Collections.IDictionary]) {
        if ($config.Contains('ArtifactBase') -and -not [string]::IsNullOrWhiteSpace([string]$config['ArtifactBase'])) {
            return [string]$config['ArtifactBase']
        }

        return $null
    }

    $artifactProperty = $config.PSObject.Properties['ArtifactBase']
    if ($null -eq $artifactProperty -or [string]::IsNullOrWhiteSpace([string]$artifactProperty.Value)) {
        return $null
    }

    return [string]$artifactProperty.Value
}

function New-TextEncoding {
    param([byte[]]$Bytes)

    if ($Bytes.Length -ge 3 -and $Bytes[0] -eq 0xEF -and $Bytes[1] -eq 0xBB -and $Bytes[2] -eq 0xBF) {
        return [System.Text.UTF8Encoding]::new($true)
    }

    if ($Bytes.Length -ge 2 -and $Bytes[0] -eq 0xFF -and $Bytes[1] -eq 0xFE) {
        return [System.Text.UnicodeEncoding]::new($false, $true)
    }

    if ($Bytes.Length -ge 2 -and $Bytes[0] -eq 0xFE -and $Bytes[1] -eq 0xFF) {
        return [System.Text.UnicodeEncoding]::new($true, $true)
    }

    return [System.Text.UTF8Encoding]::new($false)
}

function Replace-InFile {
    param(
        [string]$Path,
        [hashtable]$ReplacementMap
    )

    $bytes = [System.IO.File]::ReadAllBytes($Path)
    $encoding = New-TextEncoding -Bytes $bytes
    $content = $encoding.GetString($bytes)
    $updated = $content

    foreach ($entry in $ReplacementMap.GetEnumerator()) {
        if (-not [string]::IsNullOrEmpty($entry.Key)) {
            $updated = $updated.Replace($entry.Key, $entry.Value)
        }
    }

    if ($updated -ne $content) {
        [System.IO.File]::WriteAllText($Path, $updated, $encoding)
    }
}

function Reset-BuildIdsToZero {
    param([string]$BuildConfigPath)

    if (-not (Test-Path -LiteralPath $BuildConfigPath)) {
        return
    }

    $bytes = [System.IO.File]::ReadAllBytes($BuildConfigPath)
    $encoding = New-TextEncoding -Bytes $bytes
    $content = $encoding.GetString($bytes)
    $updated = $content

    foreach ($key in @('VendorId', 'ProductId', 'VersionId')) {
        $pattern = ('(?m)^(\s*{0}\s*=\s*)(["'']?)[^#;\r\n]*\2(\s*(?:[;#].*)?)$' -f [regex]::Escape($key))
        $updated = [regex]::Replace(
            $updated,
            $pattern,
            [System.Text.RegularExpressions.MatchEvaluator]{
                param($match)

                $prefix = $match.Groups[1].Value
                $quote = $match.Groups[2].Value
                $suffix = $match.Groups[3].Value

                if ([string]::IsNullOrEmpty($quote)) {
                    return $prefix + '0x0000' + $suffix
                }

                return $prefix + $quote + '0x0000' + $quote + $suffix
            }
        )
    }

    if ($updated -ne $content) {
        [System.IO.File]::WriteAllText($BuildConfigPath, $updated, $encoding)
    }
}

function Rename-CopiedItems {
    param(
        [string]$RootPath,
        [string]$OldValue,
        [string]$NewValue
    )

    if ([string]::IsNullOrWhiteSpace($OldValue) -or $OldValue -eq $NewValue) {
        return
    }

    Get-ChildItem -LiteralPath $RootPath -Recurse -Force |
        Sort-Object { $_.FullName.Length } -Descending |
        Where-Object { $_.Name -like "*$OldValue*" } |
        ForEach-Object {
            $renamed = $_.Name.Replace($OldValue, $NewValue)
            Rename-Item -LiteralPath $_.FullName -NewName $renamed
        }
}

$repoRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$projectsRoot = Join-Path $repoRoot 'Projects_LongTermSupport'
$sourceProjectPath = Join-Path $projectsRoot $SourceProjectName
$destinationProjectPath = Join-Path $projectsRoot $DestinationProjectName

if (-not (Test-Path -LiteralPath $sourceProjectPath -PathType Container)) {
    throw "Source project was not found: $sourceProjectPath"
}

if (Test-Path -LiteralPath $destinationProjectPath) {
    if (-not $Force) {
        throw "Destination already exists: $destinationProjectPath"
    }

    Remove-Item -LiteralPath $destinationProjectPath -Recurse -Force
}

New-Item -ItemType Directory -Path $destinationProjectPath | Out-Null

Get-ChildItem -LiteralPath $sourceProjectPath -Force |
    Where-Object { $_.Name -ne 'Debug' } |
    ForEach-Object {
        Copy-Item -LiteralPath $_.FullName -Destination $destinationProjectPath -Recurse -Force
    }

$sourceSuffix = Get-ProjectSuffix -ProjectName $SourceProjectName
$destinationSuffix = Get-ProjectSuffix -ProjectName $DestinationProjectName
$sourceDisplayName = Get-DisplayName -ProjectSuffix $sourceSuffix
$destinationDisplayName = Get-DisplayName -ProjectSuffix $destinationSuffix
$sourceUpperSnake = Get-UpperSnakeCase -ProjectSuffix $sourceSuffix
$destinationUpperSnake = Get-UpperSnakeCase -ProjectSuffix $destinationSuffix

$sourceBuildConfig = Join-Path $sourceProjectPath 'build-config.ps1'
$sourceArtifactBase = Get-BuildArtifactBase -BuildConfigPath $sourceBuildConfig
$destinationArtifactBase = $null
if (-not [string]::IsNullOrWhiteSpace($sourceArtifactBase) -and $sourceArtifactBase.EndsWith($sourceSuffix)) {
    $destinationArtifactBase = $sourceArtifactBase.Substring(0, $sourceArtifactBase.Length - $sourceSuffix.Length) + $destinationSuffix
}

$replacementMap = [ordered]@{
    $SourceProjectName = $DestinationProjectName
}

if (-not [string]::IsNullOrWhiteSpace($sourceArtifactBase) -and -not [string]::IsNullOrWhiteSpace($destinationArtifactBase)) {
    $replacementMap[$sourceArtifactBase] = $destinationArtifactBase
}

Rename-CopiedItems -RootPath $destinationProjectPath -OldValue $SourceProjectName -NewValue $DestinationProjectName

$textFileExtensions = @(
    '.bat',
    '.c',
    '.h',
    '.ld',
    '.lst',
    '.ps1',
    '.s'
)

Get-ChildItem -LiteralPath $destinationProjectPath -Recurse -File |
    Where-Object { $textFileExtensions -contains $_.Extension.ToLowerInvariant() } |
    ForEach-Object {
        Replace-InFile -Path $_.FullName -ReplacementMap $replacementMap
    }

$postBuildPath = Join-Path $destinationProjectPath 'postBuild.bat'
if ((Test-Path -LiteralPath $postBuildPath) -and -not [string]::IsNullOrWhiteSpace($sourceUpperSnake) -and -not [string]::IsNullOrWhiteSpace($destinationUpperSnake)) {
    Replace-InFile -Path $postBuildPath -ReplacementMap ([ordered]@{ $sourceUpperSnake = $destinationUpperSnake })
}

$mainPath = Join-Path $destinationProjectPath 'src\main.c'
if ((Test-Path -LiteralPath $mainPath) -and -not [string]::IsNullOrWhiteSpace($sourceDisplayName) -and -not [string]::IsNullOrWhiteSpace($destinationDisplayName)) {
    Replace-InFile -Path $mainPath -ReplacementMap ([ordered]@{ $sourceDisplayName = $destinationDisplayName })
}

$destinationBuildConfig = Join-Path $destinationProjectPath 'build-config.ps1'
Reset-BuildIdsToZero -BuildConfigPath $destinationBuildConfig

Write-Host "Created $DestinationProjectName from $SourceProjectName at $destinationProjectPath"