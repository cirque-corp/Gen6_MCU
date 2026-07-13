#ifndef __FLASH_CONTROL_H__
#define __FLASH_CONTROL_H__

#include <stdint.h>
#include <stdbool.h>

#define DCT_FLASH_START 0x01F000
#define DCT_FLASH_STOP  0x01F200

#define RED_FLASH_START 0x01F200
#define RED_FLASH_STOP  0x01F400

#define LDT0_FLASH_START 0x01F400
#define LDT0_FLASH_STOP  0x01F600

#define LDT1_FLASH_START 0x01F600
#define LDT1_FLASH_STOP  0x01F800

#define INFO_FLASH_START 0x01F800
#define INFO_FLASH_STOP  0x020000

#define MAIN_FLASH_START 0x020000
#define MAIN_FLASH_STOP  0x040000

#define FLASH_PAGE_SIZE     0x200   // 0.5KB
#define FLASH_PAGE_MASK     (FLASH_PAGE_SIZE - 1)

#define FLASH_SECTOR_SIZE   0x800   // 2KB
#define FLASH_SECTOR_MASK   (FLASH_SECTOR_SIZE - 1)

#define TRIM_TRACE_START LDT0_FLASH_START
#define TRIM_TRACE_STOP  (TRIM_TRACE_START + (sizeof(uint32_t) * (7 + 8))) // ASIC info + MFG serial number
#define TRIM_TRACE_LENGTH (TRIM_TRACE_STOP - TRIM_TRACE_START)



bool flash__erase(uint32_t start_address, uint32_t length);
bool flash__write(uint8_t * data, uint32_t length, uint32_t start_address);
uint8_t flash__get_array_from_address(uint32_t address, uint32_t *offset);
bool flash__set_start_pointer(void * ptr);
void flash__program_data(uint8_t * data, uint32_t length, uint32_t start_offset);
void flash__end_programming(void);

#endif //__FLASH_CONTROL_H__
