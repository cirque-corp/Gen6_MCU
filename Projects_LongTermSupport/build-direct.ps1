param(
    [ValidateSet('build', 'rebuild', 'clean', 'sources', 'dry-run', 'sync-intellisense')]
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
    [string]$SourceManifest,
    [Parameter(Mandatory = $true)]
    [string]$BuildConfig
)

$ErrorActionPreference = 'Stop'

function Get-ConfigProperty {
    param(
        [object]$Config,
        [string]$Name,
        [object]$DefaultValue = $null
    )

    if ($null -eq $Config) {
        return $DefaultValue
    }

    if ($Config -is [System.Collections.IDictionary]) {
        if ($Config.Contains($Name)) {
            return $Config[$Name]
        }

        return $DefaultValue
    }

    $prop = $Config.PSObject.Properties[$Name]
    if ($null -ne $prop) {
        return $prop.Value
    }

    return $DefaultValue
}

function Expand-ConfigTokens {
    param([string]$Value)

    if ([string]::IsNullOrWhiteSpace($Value)) {
        return $Value
    }

    return $Value.Replace('{ProjectDir}', $ProjectDir).Replace('{BuildDir}', $BuildDir).Replace('{RepoRoot}', $RepoRoot)
}

function Convert-ToStringArray {
    param([object]$Value)

    $result = New-Object System.Collections.Generic.List[string]

    function Add-Items {
        param(
            [object]$InputValue,
            [System.Collections.Generic.List[string]]$Collector
        )

        if ($null -eq $InputValue) {
            return
        }

        if ($InputValue -is [string]) {
            $Collector.Add($InputValue)
            return
        }

        if ($InputValue -is [System.Collections.IEnumerable]) {
            foreach ($item in $InputValue) {
                Add-Items -InputValue $item -Collector $Collector
            }

            return
        }

        $Collector.Add($InputValue.ToString())
    }

    Add-Items -InputValue $Value -Collector $result
    return $result.ToArray()
}

function Resolve-ConfiguredPath {
    param([string]$ConfiguredPath)

    if ([string]::IsNullOrWhiteSpace($ConfiguredPath)) {
        throw 'Configured include path was empty.'
    }

    $expanded = Expand-ConfigTokens -Value $ConfiguredPath
    if ([System.IO.Path]::IsPathRooted($expanded)) {
        return [System.IO.Path]::GetFullPath($expanded)
    }

    return [System.IO.Path]::GetFullPath((Join-Path $ProjectDir $expanded))
}

function Convert-WindowsPathToCygwinPath {
    param([string]$WindowsPath)

    $fullPath = [System.IO.Path]::GetFullPath($WindowsPath)
    if ($fullPath -notmatch '^[A-Za-z]:\\') {
        throw "Cannot convert path to Cygwin format: $WindowsPath"
    }

    $drive = $fullPath.Substring(0, 1).ToLowerInvariant()
    $rest = $fullPath.Substring(2).Replace('\', '/')
    return "/cygdrive/$drive$rest"
}

function Get-ToolchainLibraryDirs {
    param([string]$ToolchainBinPath)

    $gnuRoot = [System.IO.Path]::GetFullPath((Join-Path $ToolchainBinPath '..'))
    $libDirs = New-Object System.Collections.Generic.List[string]

    $toolchainLibDir = Join-Path $gnuRoot 'esirisc-elf\lib'
    if (Test-Path $toolchainLibDir) {
        $libDirs.Add([System.IO.Path]::GetFullPath($toolchainLibDir))
    }

    $gccLibRoot = Join-Path $gnuRoot 'lib\gcc\esirisc-elf'
    if (Test-Path $gccLibRoot) {
        $versionDirs = Get-ChildItem -Path $gccLibRoot -Directory | Sort-Object Name -Descending
        foreach ($dir in $versionDirs) {
            if (Test-Path (Join-Path $dir.FullName 'libgcc.a')) {
                $libDirs.Add([System.IO.Path]::GetFullPath($dir.FullName))
                break
            }
        }
    }

    return $libDirs.ToArray()
}

function Normalize-HexValue {
    param(
        [string]$Name,
        [object]$Value,
        [int]$Digits
    )

    if ($null -eq $Value) {
        throw "Missing required '$Name' in build config."
    }

    $text = $Value.ToString().Trim()
    if ($text -match '^0[xX][0-9a-fA-F]+$') {
        $text = $text.Substring(2)
    }

    if ($text -notmatch '^[0-9a-fA-F]+$') {
        throw "Build config '$Name' must be hex (example: 0x0015). Current value: $Value"
    }

    if ($text.Length -gt $Digits) {
        throw "Build config '$Name' exceeds $Digits hex digits. Current value: $Value"
    }

    return ('0x{0}' -f $text.PadLeft($Digits, '0').ToUpperInvariant())
}

function Expand-ConfigTokensForContext {
    param(
        [string]$Value,
        [string]$ProjectDirPath,
        [string]$BuildDirPath,
        [string]$RepoRootPath
    )

    if ([string]::IsNullOrWhiteSpace($Value)) {
        return $Value
    }

    return $Value.Replace('{ProjectDir}', $ProjectDirPath).Replace('{BuildDir}', $BuildDirPath).Replace('{RepoRoot}', $RepoRootPath)
}

function Resolve-ConfiguredPathForContext {
    param(
        [string]$ConfiguredPath,
        [string]$ProjectDirPath,
        [string]$BuildDirPath,
        [string]$RepoRootPath
    )

    if ([string]::IsNullOrWhiteSpace($ConfiguredPath)) {
        throw 'Configured include path was empty.'
    }

    $expanded = Expand-ConfigTokensForContext -Value $ConfiguredPath -ProjectDirPath $ProjectDirPath -BuildDirPath $BuildDirPath -RepoRootPath $RepoRootPath
    if ([System.IO.Path]::IsPathRooted($expanded)) {
        return [System.IO.Path]::GetFullPath($expanded)
    }

    return [System.IO.Path]::GetFullPath((Join-Path $ProjectDirPath $expanded))
}

function Get-DirectBuildProjects {
    $projectsRoot = Join-Path $RepoRoot 'Projects_LongTermSupport'
    if (-not (Test-Path $projectsRoot)) {
        return @()
    }

    return Get-ChildItem -Path $projectsRoot -Directory |
        Where-Object {
            (Test-Path (Join-Path $_.FullName 'build.bat')) -and
            (Test-Path (Join-Path $_.FullName 'build-config.ps1'))
        } |
        ForEach-Object {
            [PSCustomObject]@{
                Name        = $_.Name
                ProjectDir  = $_.FullName
                BuildDir    = Join-Path $_.FullName 'Debug'
                BuildConfig = Join-Path $_.FullName 'build-config.ps1'
            }
        }
}

function Load-BuildConfigForContext {
    param(
        [string]$ProjectDirPath,
        [string]$BuildDirPath,
        [string]$BuildConfigPath
    )

    if (-not (Test-Path $BuildConfigPath)) {
        throw "Build config file was not found: $BuildConfigPath"
    }

    $config = & $BuildConfigPath
    if ($null -eq $config) {
        throw "Build config did not return any data: $BuildConfigPath"
    }

    $vendorId = Normalize-HexValue -Name 'VendorId' -Value (Get-ConfigProperty -Config $config -Name 'VendorId') -Digits 4
    $productId = Normalize-HexValue -Name 'ProductId' -Value (Get-ConfigProperty -Config $config -Name 'ProductId') -Digits 4
    $versionId = Normalize-HexValue -Name 'VersionId' -Value (Get-ConfigProperty -Config $config -Name 'VersionId') -Digits 4
    $pcbId = Normalize-HexValue -Name 'PcbId' -Value (Get-ConfigProperty -Config $config -Name 'PcbId') -Digits 2

    $configuredDefines = Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'CommonDefines' -DefaultValue @())
    $configuredDefines = $configuredDefines | Where-Object {
        $_ -and $_ -notmatch '^-DENV_(VENDOR_ID|PRODUCT_ID|VERSION_ID|ENV_PCB_ID|PCB_ID)='
    }

    $defaultIncludeDirs = @(
        (Join-Path $ProjectDirPath 'src'),
        $BuildDirPath,
        (Join-Path $RepoRoot 'Environment\Oly_1p2\Platform\Includes'),
        (Join-Path $RepoRoot 'Includes'),
        (Join-Path $RepoRoot 'Bootloader'),
        (Join-Path $RepoRoot 'UserExamples\Firmware\Includes'),
        (Join-Path $RepoRoot 'Generic\Plugins')
    )

    $configuredIncludeDirs = Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'IncludeDirs' -DefaultValue $defaultIncludeDirs)
    $resolvedIncludeDirs = $configuredIncludeDirs |
        ForEach-Object {
            Resolve-ConfiguredPathForContext -ConfiguredPath $_ -ProjectDirPath $ProjectDirPath -BuildDirPath $BuildDirPath -RepoRootPath $RepoRoot
        } |
        Select-Object -Unique

    return @{
        VendorId      = $vendorId
        ProductId     = $productId
        VersionId     = $versionId
        PcbId         = $pcbId
        CommonDefines = $configuredDefines
        IncludeDirs   = $resolvedIncludeDirs
    }
}

function Convert-DefineToIntelliSense {
    param([string]$Define)

    if ([string]::IsNullOrWhiteSpace($Define)) {
        return $null
    }

    if ($Define.StartsWith('-D')) {
        return $Define.Substring(2)
    }

    if ($Define.StartsWith('/D')) {
        return $Define.Substring(2)
    }

    return $Define
}

function Sync-IntelliSenseConfig {
    $projects = Get-DirectBuildProjects | Sort-Object Name
    if ($null -eq $projects -or $projects.Count -eq 0) {
        throw 'No direct-build projects with build.bat and build-config.ps1 were found under Projects_LongTermSupport.'
    }

    $compilerPath = Join-Path $ToolchainBin 'esirisc-elf-gcc.exe'
    $configurations = New-Object System.Collections.Generic.List[object]

    foreach ($project in $projects) {
        $projectConfigValues = Load-BuildConfigForContext -ProjectDirPath $project.ProjectDir -BuildDirPath $project.BuildDir -BuildConfigPath $project.BuildConfig

        $defines = New-Object System.Collections.Generic.List[string]
        foreach ($define in (Convert-ToStringArray -Value $projectConfigValues.CommonDefines)) {
            $normalizedDefine = Convert-DefineToIntelliSense -Define $define
            if (-not [string]::IsNullOrWhiteSpace($normalizedDefine)) {
                $defines.Add($normalizedDefine)
            }
        }

        $defines.Add('ENV_VENDOR_ID=' + $projectConfigValues.VendorId)
        $defines.Add('ENV_PRODUCT_ID=' + $projectConfigValues.ProductId)
        $defines.Add('ENV_VERSION_ID=' + $projectConfigValues.VersionId)
        $defines.Add('ENV_PCB_ID=' + $projectConfigValues.PcbId)
        $defineList = @($defines | Select-Object -Unique)
        $includePathList = @(Convert-ToStringArray -Value $projectConfigValues.IncludeDirs)

        $configurations.Add([ordered]@{
                name            = $project.Name
                compilerPath    = $compilerPath
                intelliSenseMode = 'gcc-x64'
                cStandard       = 'c11'
                cppStandard     = 'c++17'
                defines         = $defineList
                includePath     = $includePathList
                browse          = [ordered]@{
                    path                         = $includePathList
                    limitSymbolsToIncludedHeaders = $true
                }
            })
    }

    $configurationArray = @($configurations.ToArray())
    $cppProperties = @{
        version        = 4
        configurations = $configurationArray
    }

    $vscodeDir = Join-Path $RepoRoot '.vscode'
    $cppPropertiesPath = Join-Path $vscodeDir 'c_cpp_properties.json'
    New-Item -ItemType Directory -Path $vscodeDir -Force | Out-Null

    $json = $cppProperties | ConvertTo-Json -Depth 10
    Set-Content -Path $cppPropertiesPath -Value $json -Encoding Ascii

    Write-Host "Synced IntelliSense config: $cppPropertiesPath"
}

function Load-BuildConfig {
    if (-not (Test-Path $BuildConfig)) {
        throw "Build config file was not found: $BuildConfig"
    }

    $config = & $BuildConfig
    if ($null -eq $config) {
        throw "Build config did not return any data: $BuildConfig"
    }

    $vendorId = Normalize-HexValue -Name 'VendorId' -Value (Get-ConfigProperty -Config $config -Name 'VendorId') -Digits 4
    $productId = Normalize-HexValue -Name 'ProductId' -Value (Get-ConfigProperty -Config $config -Name 'ProductId') -Digits 4
    $versionId = Normalize-HexValue -Name 'VersionId' -Value (Get-ConfigProperty -Config $config -Name 'VersionId') -Digits 4
    $pcbId = Normalize-HexValue -Name 'PcbId' -Value (Get-ConfigProperty -Config $config -Name 'PcbId') -Digits 2

    $postBuild = Get-ConfigProperty -Config $config -Name 'PostBuild' -DefaultValue @{}
    $artifactBaseValue = [string](Get-ConfigProperty -Config $config -Name 'ArtifactBase' -DefaultValue 'Cirque_Oly1p3_CustomMeas')

    $configuredDefines = Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'CommonDefines' -DefaultValue @())
    $configuredDefines = $configuredDefines | Where-Object {
        $_ -and $_ -notmatch '^-DENV_(VENDOR_ID|PRODUCT_ID|VERSION_ID|ENV_PCB_ID|PCB_ID)='
    }

    $defaultIncludeDirs = @(
        (Join-Path $ProjectDir 'src'),
        $BuildDir,
        (Join-Path $RepoRoot 'Environment\Oly_1p2\Platform\Includes'),
        (Join-Path $RepoRoot 'Includes'),
        (Join-Path $RepoRoot 'Bootloader'),
        (Join-Path $RepoRoot 'UserExamples\Firmware\Includes'),
        (Join-Path $RepoRoot 'Generic\Plugins')
    )

    $configuredIncludeDirs = Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'IncludeDirs' -DefaultValue $defaultIncludeDirs)
    $resolvedIncludeDirs = $configuredIncludeDirs | ForEach-Object { Resolve-ConfiguredPath -ConfiguredPath $_ }

    $defaultCompileArgs = @(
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

    $defaultAssemblerArgs = @(
        '-c',
        '-fmessage-length=0',
        '-msoc=esi3250_cirque_olympus',
        '-mcpu=cpu_0'
    )

    $defaultLinkArgsBase = @(
        '-L' + (Join-Path $RepoRoot 'Environment\Oly_1p2\Bootloader\Exports'),
        '-L' + (Join-Path $RepoRoot 'Environment\Oly_1p2'),
        '-Wl,--gc-sections',
        '-flto',
        '-O2',
        '-mno-crt0',
        '-g3',
        '-msoc=esi3250_cirque_olympus',
        '-mcpu=cpu_0'
    )

    $linkArgs = (Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'LinkArgsBase' -DefaultValue $defaultLinkArgsBase)) |
        ForEach-Object { Expand-ConfigTokens -Value $_ }

    return @{
        ArtifactBase       = $artifactBaseValue
        VendorId           = $vendorId
        ProductId          = $productId
        VersionId          = $versionId
        PcbId              = $pcbId
        PostBuildProject   = [string](Get-ConfigProperty -Config $postBuild -Name 'ProjectName' -DefaultValue $artifactBaseValue)
        PostBuildConfig    = [string](Get-ConfigProperty -Config $postBuild -Name 'ConfigurationName' -DefaultValue 'Debug')
        CommonDefines      = $configuredDefines
        IncludeDirs        = $resolvedIncludeDirs
        CompileArgs        = Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'CompileArgs' -DefaultValue $defaultCompileArgs)
        AssemblerArgs      = Convert-ToStringArray -Value (Get-ConfigProperty -Config $config -Name 'AssemblerArgs' -DefaultValue $defaultAssemblerArgs)
        LinkArgsBase       = $linkArgs
    }
}

$projectConfig = Load-BuildConfig

$artifactBase = $projectConfig.ArtifactBase
$objDir = Join-Path $BuildDir 'obj'
$objRsp = Join-Path $BuildDir 'objects.rsp'
$elfPath = Join-Path $BuildDir ($artifactBase + '.elf')
$mapPath = Join-Path $BuildDir ($artifactBase + '.map')
$gccPath = Join-Path $ToolchainBin 'esirisc-elf-gcc.exe'
$script:isDryRun = $Action -eq 'dry-run'

# The bundled toolchain is Cygwin-based and gcc spawns internal tools (cc1/lto1)
# using Unix-style prefixes; set this explicitly from the extracted toolchain path.
$gccExecPrefixWin = [System.IO.Path]::GetFullPath((Join-Path $ToolchainBin '..\libexec\gcc'))
$env:GCC_EXEC_PREFIX = (Convert-WindowsPathToCygwinPath -WindowsPath $gccExecPrefixWin).TrimEnd('/') + '/'

$commonDefines = Convert-ToStringArray -Value $projectConfig.CommonDefines
$includeDirs = Convert-ToStringArray -Value $projectConfig.IncludeDirs
$compileArgs = Convert-ToStringArray -Value $projectConfig.CompileArgs
$assemblerArgs = Convert-ToStringArray -Value $projectConfig.AssemblerArgs
[string[]]$linkArgsBase = Convert-ToStringArray -Value $projectConfig.LinkArgsBase
$toolchainLibDirs = Get-ToolchainLibraryDirs -ToolchainBinPath $ToolchainBin
foreach ($libDir in $toolchainLibDirs) {
    $linkArg = '-L' + $libDir
    if ($linkArgsBase -notcontains $linkArg) {
        $linkArgsBase += $linkArg
    }
}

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
            $projectConfig.VendorId,
            $projectConfig.ProductId,
            $projectConfig.VersionId,
            $projectConfig.PcbId,
            $projectConfig.PostBuildProject,
            $projectConfig.PostBuildConfig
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
            $sourceArgs += ('-DENV_VENDOR_ID=' + $projectConfig.VendorId)
            $sourceArgs += ('-DENV_PRODUCT_ID=' + $projectConfig.ProductId)
            $sourceArgs += ('-DENV_VERSION_ID=' + $projectConfig.VersionId)
            $sourceArgs += ('-DENV_PCB_ID=' + $projectConfig.PcbId)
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

    # GCC response files on Windows treat backslashes as escapes inside quoted args.
    # Normalize to forward slashes so object paths with spaces remain valid.
    $rspLines = $ObjectFiles | ForEach-Object {
        '"{0}"' -f ($_ -replace '\\', '/')
    }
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
    'sync-intellisense' {
        Sync-IntelliSenseConfig
        exit 0
    }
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
