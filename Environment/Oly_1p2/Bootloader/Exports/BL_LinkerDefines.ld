
PROVIDE ( BL_MainFlashLength = 0x1800 ); /* Placed on a 2KB boundary */ /* Keep in-sync with BL_Config.h, Exports/FixupBLHeader.bat and Bootloader's postBuild.bat */
BL_PersistRAM_ExceptionTable_Length = 0x64;
BL_PersistRAM_Interface_Length = 0x4;
BL_PersistRAM_PhysOffset_Length = 0x4;
BL_PersistRAM_Status_Length = 0x8;
BL_PersistRAM_Reserved_Length = 0x4;

BL_PersistRAM_ExceptionTable_Start = 0x00040000;
PROVIDE ( BL_PersistRAM_Interface_Start = BL_PersistRAM_ExceptionTable_Start + BL_PersistRAM_ExceptionTable_Length );
BL_PersistRAM_PhysOffset_Start = BL_PersistRAM_Interface_Start + BL_PersistRAM_Interface_Length;
BL_PersistRAM_Status_Start = BL_PersistRAM_PhysOffset_Start + BL_PersistRAM_PhysOffset_Length;

BL_ReservedRAM_Length = BL_PersistRAM_ExceptionTable_Length + BL_PersistRAM_Interface_Length + BL_PersistRAM_PhysOffset_Length + BL_PersistRAM_Status_Length + BL_PersistRAM_Reserved_Length;

RAM_BL_StartAddress = 0x00040000;
RAM12K_StartAddress = 0x00040000 + BL_ReservedRAM_Length;
RAM12K_Length = 0x3000 - BL_ReservedRAM_Length;

/* This address marks the end of RAM that the bootloader   */
/* may modify during a boot. This can be used by projects  */
/* to place variables used in UpsetRecovery so they remain */
/* intact after the upset.                                 */
RAM_BL_EndOfModifiedVariablesDuringBootload = RAM12K_StartAddress + 0x400;

FLASH_BL_TrimTrace_StartAddress = 0x0001F400;
FLASH_BL_TrimTrace_PageLength = 0x200;
FLASH_BL_UnusedPage_StartAddress = 0x0001F600;
FLASH_BL_UnusedPage_PageLength = 0x200;

FLASH_BL_StartAddress = 0x0001F800;
FLASH_BL_Length = 0x800 + BL_MainFlashLength;
FLASH_StartAddress = 0x00020000 + BL_MainFlashLength;
FLASH_Length = 0x20000 - BL_MainFlashLength;

FLASH_BL_I2cPinConfig_Address = FLASH_BL_StartAddress + FLASH_BL_Length - 11;
FLASH_BL_HostDrConfig_Address = FLASH_BL_I2cPinConfig_Address + 2;
FLASH_BL_HIDConfig_Address = FLASH_BL_HostDrConfig_Address + 1;
FLASH_BL_I2CConfig_Address = FLASH_BL_HIDConfig_Address + 4;

PROVIDE ( SecurityBits_Address = 0x0001F400 );
PROVIDE ( TrimTrace_Address = 0x0001F404 );
PROVIDE ( TrimTrace_Length = 0x4 );
PROVIDE ( ModuleTrace_Address = 0x0001F408 );
PROVIDE ( ModuleTrace_Length = 0x14 );
PROVIDE ( ModuleMfgData_Address = 0x0001F41C );
PROVIDE ( ModuleMfgData_Length = 0x20 );

MEMORY
{
    /* Combined flash region spanning Info flash and first part of Main flash */
    flash_bl_trimTrace : ORIGIN = FLASH_BL_TrimTrace_StartAddress, LENGTH = FLASH_BL_TrimTrace_PageLength
    flash_bl_unusedPage : ORIGIN = FLASH_BL_UnusedPage_StartAddress, LENGTH = FLASH_BL_UnusedPage_PageLength
    flash_bl : ORIGIN = FLASH_BL_StartAddress, LENGTH = FLASH_BL_Length
    flash : ORIGIN = FLASH_StartAddress, LENGTH = FLASH_Length
    ram_bl : ORIGIN = RAM_BL_StartAddress, LENGTH = BL_ReservedRAM_Length
    ram12k : ORIGIN = RAM12K_StartAddress, LENGTH = RAM12K_Length
    ram4k : ORIGIN = 0x00043000, LENGTH = 0x1000
    
    ram_combined : ORIGIN = RAM12K_StartAddress, LENGTH = RAM12K_Length + 0x1000
}
