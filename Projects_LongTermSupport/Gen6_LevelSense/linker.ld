/*
 * Copyright (c) 2018, 2019 eSi-RISC 
 *
 * Link script for eSi-3250 Flash-based eSi-RISC programs.
 *
 */

OUTPUT_FORMAT("elf32-little-esirisc")
ENTRY(_start)


INCLUDE "BL_ProjectLink.ld"
INCLUDE "PlatformDefines.ld"

_PERSIST_STORE_NUM_PAGES = 4;
_MEAS_LOG_NUM_SECTORS = 8; /* 16KB */

_PERSIST_STORE_SIZE = FLASH_PAGE_SIZE * _PERSIST_STORE_NUM_PAGES;
_MEAS_LOG_SIZE = FLASH_SECTOR_SIZE * _MEAS_LOG_NUM_SECTORS;
_CODE_FLASH_AVAILABLE = FLASH_MAIN_TOTAL_SIZE - _PERSIST_STORE_SIZE - _MEAS_LOG_SIZE;
_MEAS_LOG_START = FLASH_MAIN_START + _CODE_FLASH_AVAILABLE;
_MEAS_LOG_STOP = _MEAS_LOG_START + _MEAS_LOG_SIZE;
_PERSIST_STORE_START = _MEAS_LOG_STOP;
_PERSIST_STORE_STOP = _PERSIST_STORE_START + _PERSIST_STORE_SIZE;


/* MEMORY section is defined in the above included linker file. */

SECTIONS
{

  /* Boot code */
  .boot : {
    BL_ROM_REGION_START = .;
    
    /* Bootloader requires the first two UINT32 values to be Stack location (unused) and image entry point */
    KEEP(*(.fw_update_data))
    
    *(.boot)
    . = ALIGN(4);
  } > flash =0xFF

  /* Code sections */
  .text           : ALIGN(4) 
  {
    _ftext = .;
    _ftext_rom = LOADADDR(.text);
    *(.text .stub .text.* .gnu.linkonce.t.*)
    *(.gnu.warning)
    . = ALIGN(4);
  } > flash =0xFF 
  .init           : ALIGN(4) 
  {
    KEEP (*(.init))
    . = ALIGN(4);
  } > flash =0xFF  
  .fini           : ALIGN(4) 
  {
    KEEP (*(.fini))
    . = ALIGN(4);
  } > flash =0xFF 
  
  /* Exception handlers */
  .eh_frame_hdr   : ALIGN(4)  { *(.eh_frame_hdr) . = ALIGN(4); } > flash =0xFF
  .eh_frame       : ALIGN(4) { KEEP (*(.eh_frame)) . = ALIGN(4); } > flash =0xFF
  .gcc_except_table : ALIGN(4) { *(.gcc_except_table .gcc_except_table.*) . = ALIGN(4); } > flash =0xFF
  
  /* Constructors and destructors */
  .ctors          : ALIGN(4) 
  {
    KEEP (*crtbegin*.o(.ctors))
    KEEP (*(EXCLUDE_FILE (*crtend*.o ) .ctors))
    KEEP (*(SORT(.ctors.*)))
    KEEP (*(.ctors))
    . = ALIGN(4);
  } > flash =0xFF
  .dtors          : ALIGN(4) 
  {
    KEEP (*crtbegin*.o(.dtors))
    KEEP (*(EXCLUDE_FILE (*crtend*.o ) .dtors))
    KEEP (*(SORT(.dtors.*)))
    KEEP (*(.dtors))
    . = ALIGN(4);
  } > flash =0xFF
  .jcr            : ALIGN(4) { KEEP (*(.jcr)) } > flash =0xFF

  /* Keep readonly data in flash to minimize RAM usage. */
  .rodata  : ALIGN(4) { *(.rodata .rodata.* .gnu.linkonce.r.*) . = ALIGN(4); } > flash =0xFF
  .rodata1 : ALIGN(4) { *(.rodata1) . = ALIGN(4); } > flash =0xFF

  .got : ALIGN(4) {
    *(.got.plt) *(.got)
    *(.lit4)
    *(.lit8)
    *(.lita)
    . = ALIGN(4);
  } > flash =0xFF
        
  _etext = .;
  PROVIDE (etext = .);
  
  /* Upset Recovery persistent RAM values */
  .upset_persist_data (NOLOAD) :    
  {
    KEEP(*(.sect_UpsetRecovery))
  } > ram4k AT > flash
          
  .custom_meas_data (NOLOAD) :
  {
  	PROVIDE (START_CUSTOM_MEAS_INFO = .);
    *(.sect_CustomMeasInfo)
    PROVIDE (STOP_CUSTOM_MEAS_INFO = .);
  } > ram4k
  
  /* Data - Use one section so relocation can be done in one call. */
  .data : ALIGN(4) 
  {
    _fdata = .;
    _fdata_rom = LOADADDR(.data); 
    *(.sect_RAM_functions)
    *(.sdata .sdata.* .gnu.linkonce.s.*)
    *(.data .data.* .gnu.linkonce.d.*)
    *(.data1)   
    SORT(CONSTRUCTORS)
    
    /* PROVIDE (START_CUSTOM_MEAS_INFO = .); */
    /* *(.sect_CustomMeasInfo)				 */
    
    . = ALIGN(4);
  } > ram_combined AT > flash
    
  BL_ROM_REGION_STOP = _etext + (_edata - _fdata);
  BL_ROM_REGION_SIZE = BL_ROM_REGION_STOP - BL_ROM_REGION_START;

  _edata = .;
  PROVIDE (edata = .);
  
  
  /* First location in stack is highest address in data RAM */
  PROVIDE(_fstack = ORIGIN(ram_combined) + LENGTH(ram_combined) - 4);
  _STACK_SIZE = 0x0540;
  _STACK_END = _fstack - _STACK_SIZE;
  
  __HEAP_SIZE = 0;
  __HEAP_END = _STACK_END - 4;
  __HEAP_START = __HEAP_END - __HEAP_SIZE;
  
  
  
  /* BSS */
  .bss            :
  {
    _fbss = .;
    /* *(.sect_CustomMeasInfo_ZeroInit) 	*/
    /* PROVIDE (STOP_CUSTOM_MEAS_INFO = .); */
    
    *(.dynsbss)
    *(.sbss .sbss.* .gnu.linkonce.sb.*)
    *(.scommon)
    *(.dynbss)
    *(.bss .bss.* .gnu.linkonce.b.*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
    _fheap = .; /* Only used for C heap code */
    ASSERT ((. <= ABSOLUTE(__HEAP_START)), "Error: RAM variables have grown into the HEAP area!");
  } > ram_combined
  _end = .;  
  PROVIDE (end = .);
  
  _RAM_REMAINING = __HEAP_START - _end;

  
  .quick_ram_section (NOLOAD) :
  {
  	*(.quick_ram)
  } > ram4k
  
  /* Stabs debugging sections.  */
  .stab          0 : { *(.stab) }
  .stabstr       0 : { *(.stabstr) }
  .stab.excl     0 : { *(.stab.excl) }
  .stab.exclstr  0 : { *(.stab.exclstr) }
  .stab.index    0 : { *(.stab.index) }
  .stab.indexstr 0 : { *(.stab.indexstr) }
  .comment       0 : { *(.comment) }
  
  /* DWARF debug sections.
     Symbols in the DWARF debugging sections are relative to the beginning
     of the section so we begin them at 0.  */
  /* DWARF 1 */
  .debug          0 : { *(.debug) }
  .line           0 : { *(.line) }
  /* GNU DWARF 1 extensions */
  .debug_srcinfo  0 : { *(.debug_srcinfo) }
  .debug_sfnames  0 : { *(.debug_sfnames) }
  /* DWARF 1.1 and DWARF 2 */
  .debug_aranges  0 : { *(.debug_aranges) }
  .debug_pubnames 0 : { *(.debug_pubnames) }
  /* DWARF 2 */
  .debug_info     0 : { *(.debug_info .gnu.linkonce.wi.*) }
  .debug_abbrev   0 : { *(.debug_abbrev) }
  .debug_line     0 : { *(.debug_line) }
  .debug_frame    0 : { *(.debug_frame) }
  .debug_str      0 : { *(.debug_str) }
  .debug_loc      0 : { *(.debug_loc) }
  .debug_macinfo  0 : { *(.debug_macinfo) }
  /* SGI/MIPS DWARF 2 extensions */
  .debug_weaknames 0 : { *(.debug_weaknames) }
  .debug_funcnames 0 : { *(.debug_funcnames) }
  .debug_typenames 0 : { *(.debug_typenames) }
  .debug_varnames  0 : { *(.debug_varnames) }
}
