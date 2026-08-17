#include "FlashControl.h"
#include <stddef.h>
#include <stdbool.h>
#include "Gen6_1p3.h"
#include <esirisc/interrupt.h>


void startFlashCommand(uint32_t command)
{
	uint32_t intState = esi_interrupt_disable();
	GEN6_FL_CTL = command;
    while( (GEN6_FL_CTL & A_FL_CTL__FL_EWR_MASK) != 0){};
    esi_interrupt_restore(intState);
}


bool flash__erase(uint32_t start_address, uint32_t length)
{
    uint32_t page_start_address;
    
    if((start_address >= MAIN_FLASH_START) &&
		(start_address < MAIN_FLASH_STOP))
	{
		page_start_address = start_address & ~(FLASH_SECTOR_MASK);
	}
#if (FLASH_ALLOW_WRITE_TO_INFO_REGION == 1)
    else if((start_address >= LDT0_FLASH_START) &&
    		(start_address < INFO_FLASH_STOP))
	{
		page_start_address = start_address & ~(FLASH_PAGE_MASK);
	}
#endif
    else
    {
		return false;
    }
    
    if(length == 0) return true;
    
    // Change length value so we can use it in reference to a page boundary.
    // So, for example, if start_address was 0x11_0300 and length was 0x110,
    // it would spill over into the next page, so we'd need to erase 2 pages
    // worth of data. To make it easier in determining how much to erase, we'll
    // add on the appropriate amount to length as if it was being measured
    // from the beginning of the page boundary. --> 0x410.
    length += start_address - page_start_address;
    
    do
    {
    	if(!flash__set_start_pointer((void*)page_start_address))
    	        return false;

    	uint32_t eraseCommand;
        uint32_t pageSize;

    	if(page_start_address >= MAIN_FLASH_START)
    	{
    		eraseCommand = A_FL_CTL__SECTOR_ERASE;
            pageSize = FLASH_SECTOR_SIZE;
    	}
    	else
    	{
    		eraseCommand = A_FL_CTL__PAGE_ERASE;
            pageSize = FLASH_PAGE_SIZE;
    	}

        // Perform erase
    	startFlashCommand(eraseCommand);

    	// Check for error
    	if( GEN6_FL_CTL & A_FL_CTL__SEC_ERR )
    	{
    		return false;
    	}

        if(length > pageSize)
            length -= pageSize;
        else
            length = 0;
        
        page_start_address += pageSize;
        flash__end_programming();
        
    } while(length > 0);

    return true;
}

bool flash__write(uint8_t * data, uint32_t length, uint32_t start_address)
{
    uint8_t  *flash_pointer = (uint8_t*)start_address;
    uint32_t i;
    
    if(!flash__set_start_pointer((void*)start_address))
        return false;
    
    flash__program_data(data, length, start_address & 0x00000003);
    
    flash__end_programming();
    
    // Verify write data
    for (i = 0; i < length; ++i)
    {
        if(flash_pointer[i] != data[i])
        {
            return false;
        }
    }
    
    return true;
}

uint8_t flash__get_array_from_address(uint32_t address, uint32_t *offset)
{
    // Determine which range of flash the given address is inside of.
#if (FLASH_ALLOW_WRITE_TO_INFO_REGION == 1)
    if ((address >= LDT0_FLASH_START) && (address < LDT0_FLASH_STOP))
    {
        if(offset != NULL) *offset = LDT0_FLASH_START;
        return A_FL_PROTECT__INFO_ARRAY;
    }
    else if ((address >= LDT1_FLASH_START) && (address < LDT1_FLASH_STOP))
	{
		if(offset != NULL) *offset = LDT0_FLASH_START;
		return A_FL_PROTECT__INFO_ARRAY;
	}
	else if ((address >= INFO_FLASH_START) && (address < INFO_FLASH_STOP))
    {
        if(offset != NULL) *offset = INFO_FLASH_START;
        return A_FL_PROTECT__INFO_ARRAY;
    }
    else
#endif
	if ((address >= MAIN_FLASH_START) && (address < MAIN_FLASH_STOP))
    {
        if(offset != NULL) *offset = MAIN_FLASH_START;
        return A_FL_PROTECT__MAIN_ARRAY;
    }
    
    // Return 0 if the address is invalid.
    return 0;
}

bool flash__set_start_pointer(void * ptr)
{
    uint32_t flash_array_offset = 0;
    uint8_t    flash_array = flash__get_array_from_address((uint32_t)ptr, &flash_array_offset);
    
    // return with error if the given pointer isn't within one of the
    // flash array's address boundaries.
    if (flash_array == 0) return false;
    
    // Unlock Flash using special sequence defined in specification
    GEN6_FL_PROTECT = A_FL_PROTECT__ENABLE_COOKIE | flash_array;
    
    // The pointer in FL_PTR is the offset into the specified flash_array, divided by 4.
    // So, we need to subtract the offset from the pointer. (eg 0x11_F400 -> 0x00_F400)
    // The pointer in FL_PTR is the literal memory mapped value where the bottom two
    // bits are ignored since all flash accesses are in 32-bit chunks.
    GEN6_FL_PTR = (uint32_t)ptr;
    
    return true;
}

void flash__program_data(uint8_t * data, uint32_t length, uint32_t start_offset)
{
    uint32_t i;
    
    // If we are starting on something other than a 32-bit boundary, we need to take
    // care of that before the main programming loop.
    if (start_offset != 0)
    {
#if (FLASH_ALLOW_UNALIGNED_WRITE == 1)
    	uint32_t offsetData;
    	size_t bytesUsed = length;
    	
    	// Prepare data to be written
    	offsetData = 0xFF000000 | (data[0] << 16) | (data[1] << 8) | (data[2] << 0);
    	
        // We need to handle the case where we program fewer bytes than fit in the rest of the 32-bit word.
        switch(start_offset)
        {
        case 1:
            GEN6_FL_DATA = offsetData;
            if(bytesUsed > 3)
            {
            	bytesUsed = 3;
            }
            break;
        case 2:
            GEN6_FL_DATA = (uint32_t) (((int32_t)offsetData) >> 1);
            if(bytesUsed > 2)
            {
            	bytesUsed = 2;
            }
            break;
        case 3:
            GEN6_FL_DATA = (uint32_t) (((int32_t)offsetData) >> 2);
            if(bytesUsed > 1)
            {
            	bytesUsed = 1;
            }
            break;
        default:
            return;
        }
        
        data += bytesUsed;
        length -= bytesUsed;
        
        startFlashCommand(A_FL_CTL__AUTO_INC | A_FL_CTL__WORD_WRITE);
#else
        return;	// Reject un-aligned buffers
#endif
    }
    
    // Program flash using data, 32-bits at a time
    for (i = 0; i < length / sizeof(uint32_t); ++i, data += sizeof(uint32_t))
    {
        GEN6_FL_DATA = (uint32_t)(data[3] << 24) | (uint32_t)(data[2] << 16) | (uint32_t)(data[1] << 8) | (uint32_t)(data[0] << 0);
        
        startFlashCommand(A_FL_CTL__AUTO_INC | A_FL_CTL__WORD_WRITE);
    }
    
    // If length is not evenly divisible by 4 (sizeof(uint32_t)), program the remaining bits
    // with 1s taking the place of the missing bytes, in case more needs to be programmed after this.
    if ((i * sizeof(uint32_t)) < length)
    {
    	uint32_t dataU32;
        switch( length - (i*sizeof(uint32_t)) )
        {
        case 3:
        	dataU32 = 0xFF000000 | (uint32_t)(data[2] << 16) | (uint32_t)(data[1] << 8) | (uint32_t)(data[0] << 0);
			break;
        case 2:
        	dataU32 = 0xFFFF0000 | (uint32_t)(data[1] << 8) | (uint32_t)(data[0] << 0);
			break;
        case 1:
        	dataU32 = 0xFFFFFF00 | (uint32_t)(data[0] << 0);
			break;
        default:
            return;
        }
        
        GEN6_FL_DATA = dataU32;

        startFlashCommand(A_FL_CTL__AUTO_INC | A_FL_CTL__WORD_WRITE);
    }
    
    return;
}

void flash__end_programming(void)
{
    // Clear protect bits to make Flash read-only again.
	GEN6_FL_CTL = 0;
    GEN6_FL_PROTECT = 0;
}
