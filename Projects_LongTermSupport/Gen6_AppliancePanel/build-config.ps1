@{
    # Copy this file to another Gen6 project and update only these project-specific values.
    ArtifactBase = 'Cirque_Gen6_AppliancePanel'   # Name of the base project 
    VendorId = '0x0488'                         # Vendor ID (VID) for Cirque Corporation
    ProductId = '0x1015'                        # Product ID (PID) for Cirque CustomMeas 
    VersionId = '0x0000'                        # Version ID == Firmware Version (ie 0x0015 == FW v0.15)
    PcbId = '0x00'                              # PCB ID - typically not used, but can be tracked for hardware revisions

    PostBuild = @{
        ProjectName = 'Cirque_Gen6_AppliancePanel'
        ConfigurationName = 'Debug'
    }

    CommonDefines = @(
        '-DREAL_HW=1',
        '-DNDEBUG',
        '-DDEBUG_PRINTF_ENABLED=1',
        '-DDELAY_CALLBACK=1',
        '-DMEAS_LOG_ENABLE=0',   # MeasLog.h defaults this to 1; this project ships no MeasLog.c
        '-DAFE_GEN6_VER=102',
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
        '{RepoRoot}\Environment\Gen6\Platform\Includes',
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
        '-L{RepoRoot}\Environment\Gen6\Bootloader\Exports',
        '-L{RepoRoot}\Environment\Gen6',
        '-Wl,--gc-sections',
        '-flto',
        '-O2',
        '-mno-crt0',
        '-g3',
        '-msoc=esi3250_cirque_olympus',
        '-mcpu=cpu_0'
    )
}
