INCLUDE "BL_LinkerDefines.ld"

SECTIONS
{
  /* Adjust the address to the start of flash. */
  . = ORIGIN(flash_bl);

  /* Bootloader */
  .bl_flash_section : {
    _start_bl_flash = .;
    KEEP(bl_flash.obj)
    ASSERT( . - _start_bl_flash, "Failed to link in Bootloader flash binary!");
    
    . = ABSOLUTE(FLASH_BL_I2cPinConfig_Address);
    KEEP(*(.bl_i2c_pin_mux_config))
    ASSERT(. - ABSOLUTE(FLASH_BL_I2cPinConfig_Address), "Bootloader I2c pin mux config not defined!");
    
    . = ABSOLUTE(FLASH_BL_HostDrConfig_Address);
    KEEP(*(.bl_host_dr_config))
    ASSERT(. - ABSOLUTE(FLASH_BL_HostDrConfig_Address), "Bootloader Host DR config not defined!");
    
    . = ABSOLUTE(FLASH_BL_HIDConfig_Address);
    KEEP(*(.bl_hid_config))
    ASSERT(. - ABSOLUTE(FLASH_BL_HIDConfig_Address), "Bootloader HID config not defined!");
    
    . = ABSOLUTE(FLASH_BL_I2CConfig_Address);
    KEEP(*(.bl_i2c_config))
    ASSERT(. - ABSOLUTE(FLASH_BL_I2CConfig_Address), "Bootloader I2C config not defined!");
  } > flash_bl

  /* Bootloader header */
  .bootloader_header : {
    BL_HEADER_ADDR = .;
    KEEP(*(.bl_header))
  } > flash
}
