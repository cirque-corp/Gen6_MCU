@{
    # Copy this file to another Oly1p2 project and update only these project-specific values.
    ArtifactBase = 'Cirque_Oly1p3_LevelSense'
    VendorId = '0x0488'
    ProductId = '0x1015'
    VersionId = '0x0000'
    PcbId = '0x00'

    PostBuild = @{
        ProjectName = 'Cirque_Oly1p3_LevelSense'
        ConfigurationName = 'Debug'
    }

    CommonDefines = @(
        '-DREAL_HW=1',
        '-DDEBUG_PRINTF_ENABLED=1',
        '-DELECTRODE_LED_ENABLED=1',
        '-DSHTD_FEATURE_ENABLE=1',
        '-DNDEBUG',
        '-DAFE_OLYMPUS_VER=102',
        '-DDEBUG_TRACING=1',
        '-DANYMEAS_AFE_TYPE=4',
        '-DALL_IN_ONE_COMPILE=1',
        '-DI2C_FAST_MODE_PLUS=1',
        '-DPWM_START_STOP_DELAY=0',
        '-DHOST_DR_USE_DELAY=1'
    )

    IncludeDirs = @(
        '{ProjectDir}\src',
        '{BuildDir}',
        '{RepoRoot}\Environment\Oly_1p2\Platform\Includes',
        '{RepoRoot}\Includes',
        '{RepoRoot}\Bootloader',
        '{RepoRoot}\UserExamples\Firmware\Includes',
        '{RepoRoot}\Generic\Plugins'
    )

    CompileArgs = @(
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

    AssemblerArgs = @(
        '-c',
        '-fmessage-length=0',
        '-msoc=esi3250_cirque_olympus',
        '-mcpu=cpu_0'
    )

    LinkArgsBase = @(
        '-L{RepoRoot}\Environment\Oly_1p2\Bootloader\Exports',
        '-L{RepoRoot}\Environment\Oly_1p2',
        '-Wl,--gc-sections',
        '-flto',
        '-O2',
        '-mno-crt0',
        '-g3',
        '-msoc=esi3250_cirque_olympus',
        '-mcpu=cpu_0'
    )
}
