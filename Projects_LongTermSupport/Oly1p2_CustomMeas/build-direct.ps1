param(
    [ValidateSet('build', 'rebuild', 'clean', 'sources', 'dry-run')]
    [string]$Action = 'build',
    [Parameter(Mandatory = $true)]
    [string]$ProjectDir,
    [Parameter(Mandatory = $true)]
    [string]$BuildDir,
    [Parameter(Mandatory = $true)]
    [string]$RepoRoot,
    [Parameter(Mandatory = $true)]
    [string]$ToolchainBin,
    [Parameter(Mandatory = $true)]
    [string]$SourceManifest
)

$ErrorActionPreference = 'Stop'

$artifactBase = 'Cirque_Oly1p3_CustomMeas'
$objDir = Join-Path $BuildDir 'obj'
$objRsp = Join-Path $BuildDir 'objects.rsp'
$elfPath = Join-Path $BuildDir ($artifactBase + '.elf')
$mapPath = Join-Path $BuildDir ($artifactBase + '.map')
$gccPath = Join-Path $ToolchainBin 'esirisc-elf-gcc.exe'
$script:isDryRun = $Action -eq 'dry-run'

$commonDefines = @(
    '-DENV_VENDOR_ID=0x0488',
    '-DENV_PRODUCT_ID=0x1015',
    '-DENV_VERSION_ID=0x0015',
    '-DENV_PCB_ID=0x00',
    '-DREAL_HW=1',
    '-DNDEBUG',
    '-DAFE_OLYMPUS_VER=102',
    '-DDEBUG_TRACING=1',
    '-DANYMEAS_AFE_TYPE=4',
    '-DALL_IN_ONE_COMPILE=1',
    '-DI2C_FAST_MODE_PLUS=1',
    '-DPWM_START_STOP_DELAY=0',
    '-DHOST_DR_USE_DELAY=1'
)

$includeDirs = @(
    (Join-Path $ProjectDir 'src'),
    $BuildDir,
    (Join-Path $RepoRoot 'Environment\Oly_1p2\Platform\Includes'),
    (Join-Path $RepoRoot 'Includes'),
    (Join-Path $RepoRoot 'Bootloader'),
    (Join-Path $RepoRoot 'UserExamples\Firmware\Includes'),
    (Join-Path $RepoRoot 'Generic\Plugins')
)

$compileArgs = @(
    '-O2',
    '-ffunction-sections',
    '-fdata-sections',
    '-g3',
    '-Wall',
    '-c',
    '-fmessage-length=0',
    '-frecord-gcc-switches',
    '-MMD',
    '-MP',
    '-msoc=esi3250_cirque_olympus',
    '-mcpu=cpu_0'
)

$assemblerArgs = @(
    '-c',
    '-fmessage-length=0',
    '-msoc=esi3250_cirque_olympus',
    '-mcpu=cpu_0'
)

[string[]]$linkArgsBase = @()
$linkArgsBase += '-L' + (Join-Path $RepoRoot 'Environment\Oly_1p2\Bootloader\Exports')
$linkArgsBase += '-L' + (Join-Path $RepoRoot 'Environment\Oly_1p2')
$linkArgsBase += '-Wl,--gc-sections'
$linkArgsBase += '-flto'
$linkArgsBase += '-O2'
$linkArgsBase += '-mno-crt0'
$linkArgsBase += '-g3'
$linkArgsBase += '-msoc=esi3250_cirque_olympus'
$linkArgsBase += '-mcpu=cpu_0'

function Format-Command {
    param(
        [string]$Executable,
        [string[]]$Arguments
    )

    $formattedExecutable = if ($Executable -match '[\s"]') {
        '"{0}"' -f $Executable.Replace('"', '\"')
    }
    else {
        $Executable
    }

    $formattedArgs = foreach ($arg in $Arguments) {
        if ($arg -match '[\s"]') {
            '"{0}"' -f $arg.Replace('"', '\"')
        } else {
            $arg
        }
    }

    return ($formattedExecutable + ' ' + ($formattedArgs -join ' ')).Trim()
}

function Invoke-External {
    param(
        [string]$Executable,
        [string[]]$Arguments
    )

    $commandLine = Format-Command -Executable $Executable -Arguments $Arguments
    Write-Host $commandLine
    if ($script:isDryRun) {
        return
    }

    & $Executable @Arguments

    if ($LASTEXITCODE -ne 0) {
        throw "Command failed with exit code $LASTEXITCODE"
    }
}

function Get-ManifestSources {
    Get-Content -Path $SourceManifest |
        Where-Object { $_.Trim() -and -not $_.Trim().StartsWith('#') }
}

function Get-RepoRelativePath {
    param([string]$FullPath)

    $repoRootWithSlash = $RepoRoot.TrimEnd('\') + '\'
    if (-not $FullPath.StartsWith($repoRootWithSlash, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "Source path is not under the repo root: $FullPath"
    }

    return $FullPath.Substring($repoRootWithSlash.Length)
}

function Ensure-BuildDirectories {
    New-Item -ItemType Directory -Path $BuildDir -Force | Out-Null
    New-Item -ItemType Directory -Path $objDir -Force | Out-Null
}

function Invoke-PreBuild {
    $preBuildScript = Join-Path $ProjectDir 'preBuild.bat'
    Push-Location $BuildDir
    try {
        Invoke-External -Executable $preBuildScript -Arguments @((Join-Path $BuildDir ''))
    }
    finally {
        Pop-Location
    }
}

function Invoke-PostBuild {
    $postBuildScript = Join-Path $ProjectDir 'postBuild.bat'
    Push-Location $BuildDir
    try {
        Invoke-External -Executable $postBuildScript -Arguments @(
            $elfPath,
            '0x0488',
            '0x1015',
            '0x0015',
            '0x00',
            $artifactBase,
            'Debug'
        )
    }
    finally {
        Pop-Location
    }
}

function Remove-BuildOutputs {
    Write-Host "Cleaning generated outputs under $BuildDir"
    if (-not (Test-Path $BuildDir)) {
        return
    }

    $patterns = @('*.o', '*.d', '*.elf', '*.map', '*.hex', '*.bin', '*.dis', '*_ASIC_Verilog.hex', '*.rsp', '*_Checksum.txt', 'FWConfig.xml', 'prebuildStep_mapFileEntry.txt', 'prebuildStep_versionControlRev.h', 'bl_flash.obj')
    Get-ChildItem -Path $BuildDir -Recurse -Include $patterns -File -ErrorAction SilentlyContinue |
        Remove-Item -Force -ErrorAction SilentlyContinue

    $generatedDirs = @(
        (Join-Path $BuildDir 'obj')
    )

    foreach ($dir in $generatedDirs) {
        if (Test-Path $dir) {
            Remove-Item -Path $dir -Recurse -Force -ErrorAction SilentlyContinue
        }
    }

    $projectGeneratedFiles = @(
        (Join-Path $ProjectDir 'prebuildStep_mapFileEntry.txt'),
        (Join-Path $ProjectDir 'prebuildStep_versionControlRev.h')
    )

    foreach ($generatedFile in $projectGeneratedFiles) {
        if (Test-Path $generatedFile) {
            Remove-Item -Path $generatedFile -Force -ErrorAction SilentlyContinue
        }
    }
}

function Compile-Sources {
    $sources = Get-ManifestSources
    $objectFiles = New-Object System.Collections.Generic.List[string]

    foreach ($relativeSource in $sources) {
        $sourcePath = [System.IO.Path]::GetFullPath((Join-Path $ProjectDir $relativeSource))
        if (-not (Test-Path $sourcePath)) {
            throw "Source file was not found: $relativeSource"
        }

        $repoRelative = Get-RepoRelativePath -FullPath $sourcePath
        $objectPath = Join-Path $objDir ([System.IO.Path]::ChangeExtension($repoRelative, 'o'))
        $depPath = [System.IO.Path]::ChangeExtension($objectPath, 'd')
        $objectDir = Split-Path -Path $objectPath -Parent
        New-Item -ItemType Directory -Path $objectDir -Force | Out-Null

        $sourceArgs = @()
        if ([System.IO.Path]::GetExtension($sourcePath) -ieq '.S') {
            $sourceArgs += $assemblerArgs
            $sourceArgs += @('-o', $objectPath, $sourcePath)
        } else {
            $sourceArgs += $commonDefines
            $sourceArgs += ($includeDirs | ForEach-Object { '-I' + $_ })
            $sourceArgs += $compileArgs
            $sourceArgs += @('-MF', $depPath, '-MT', $objectPath, '-o', $objectPath, $sourcePath)
        }

        Invoke-External -Executable $gccPath -Arguments $sourceArgs
        $objectFiles.Add($objectPath)
    }

    return $objectFiles
}

function Link-Objects {
    param([System.Collections.Generic.List[string]]$ObjectFiles)

    $rspLines = $ObjectFiles | ForEach-Object { '"' + $_ + '"' }
    Set-Content -Path $objRsp -Value $rspLines -Encoding Ascii

    $mapArg = '-Map={0}.map' -f $artifactBase
    $linkerScriptArg = '-T' + (Join-Path $ProjectDir 'linker.ld')
    $outputArg = '{0}.elf' -f $artifactBase
    $responseArg = '@' + $objRsp
    [string[]]$linkArgs = $linkArgsBase + @(
        '-Xlinker',
        $mapArg,
        $linkerScriptArg,
        '-o',
        $outputArg,
        $responseArg
    )

    Push-Location $BuildDir
    try {
        $commandLine = Format-Command -Executable $gccPath -Arguments $linkArgs
        Write-Host $commandLine
        if ($script:isDryRun) {
            return
        }

        & $gccPath @linkArgs

        if ($LASTEXITCODE -ne 0) {
            throw "Command failed with exit code $LASTEXITCODE"
        }
    }
    finally {
        Pop-Location
    }
}

switch ($Action) {
    'sources' {
        Get-ManifestSources | ForEach-Object { Write-Host $_ }
        exit 0
    }
    'clean' {
        Remove-BuildOutputs
        exit 0
    }
    'rebuild' {
        Remove-BuildOutputs
    }
}

Ensure-BuildDirectories
Invoke-PreBuild
$objectFiles = Compile-Sources
Link-Objects -ObjectFiles $objectFiles
Invoke-PostBuild