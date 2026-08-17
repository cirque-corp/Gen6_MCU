#include <stddef.h>
#include <stdbool.h>
#include "PersistentStorageLib.h"
#include "FlashControl.h"
#include "olympus_1p2.h"
#include "CRQ_API.h"

#define WRITE_COMPLETE_VALUE    0xA5A55A5A

#define storage_array ((persistent_storage_block_t*)&_PERSIST_STORE_START)
#define STORAGE_ARRAY_COUNT ( (((size_t)&_PERSIST_STORE_STOP) - ((size_t)&_PERSIST_STORE_START)) / FLASH_SECTOR_SIZE  )

typedef struct
{
    uint32_t    writeComplete;
    uint32_t    signature;
    uint16_t    length;
    uint16_t    usedPageCount;
    uint8_t     data[];
} PersistentStorage_Header_t;

typedef union
{
    PersistentStorage_Header_t  header;
    uint8_t                     raw_bytes[FLASH_SECTOR_SIZE];
} persistent_storage_block_t;


static uint16_t calculate_contiguous_space(uint16_t length);
static bool is_header_valid(const PersistentStorage_Header_t * header);
static uint16_t space_until_valid_header(uint8_t index);



static CRQ_PersistStatus_t PersistentStorage_Set(uint32_t signature, uint8_t *headerData, uint32_t headerLength, uint8_t * data, uint32_t length)
{
    const PersistentStorage_Header_t *header = NULL;
    const PersistentStorage_Header_t *item;
    uint16_t needed_contiguous_space;
    uint16_t current_contiguous_space = 0;
    PersistentStorage_Header_t new_header;
    uint8_t i;
    uint32_t full_length = headerLength + length;
    size_t storageArrayCount = STORAGE_ARRAY_COUNT;

#if !(EXCLUDE_PARAMETER_CHECKING == 1)
    // If data and length don't match, return error.
    // If data and length are Null/0, then we will delete the entry
    // with the given signature if found.
    if (((headerData == NULL) && (headerLength != 0)) ||
        ((headerData != NULL) && (headerLength == 0)) ||
        ((data == NULL) && (length != 0)) ||
        ((data != NULL) && (length == 0)))
    {
        return CRQ_PersistError;
    }
#endif

    if ( ((headerLength & 0x3) != 0) &&
         (length != 0)
         )
    {
        // If a header and normal data are both to be written, the header
        // must be a multiple of the atomic write size, 4-bytes. Otherwise,
        // we need to enable the ability of flash__program_data() to handle
        // starting a write operation on something other than a 4-byte boundary.
        return CRQ_PersistError;
    }
    
    // Calculate how much space is needed to store the given length of data
    needed_contiguous_space = calculate_contiguous_space((uint16_t)full_length);

    // Cycle through the flash pages to more easily find headers
    for (i = 0; i < storageArrayCount; ++i)
    {
        item = &(storage_array[i].header);
        
        if((item->signature == signature) && (item->writeComplete == WRITE_COMPLETE_VALUE))
        {
            current_contiguous_space = item->usedPageCount * FLASH_SECTOR_SIZE;
            header = item;
            break;
        }
        else if ((header == NULL) && !is_header_valid(item))
        {
            // Find how much unused space there is between this invalid header and the next valid one.
        	uint16_t contiguous_space = space_until_valid_header(i);
            // The index will be advanced one at the end of this loop. If this chunk of empty space takes
            // more than one page, we need to increment the index by the difference.
            if((contiguous_space / FLASH_SECTOR_SIZE) > 1)
                i += (contiguous_space / FLASH_SECTOR_SIZE) - 1;
            
            if(contiguous_space >= needed_contiguous_space)
            {
                // Set header to the first empty slot that can contain the given data
                // as a default value in case it isn't found elsewhere.
                header = item;
                current_contiguous_space = contiguous_space;
            }
        }
    }
    
    // We must be out of room in our array
    if ((header == NULL) ||
        (current_contiguous_space < needed_contiguous_space))
    {
        return CRQ_PersistNoMemory;
    }


    // Block timer interrupt to ensure new measurements don't get started.
	// Measurements can give bad results if Flash write operations happen
	// at the same time.
    StopTimestamp();
	// Wait until meas engine is not busy to work with flash
	while(OLY_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL ) & A_AFE_ADC_CONTROL__MEAS_STRT_STP);

    // Are we deleting?
    if ((headerData == NULL) && (data == NULL))
    {
        uint32_t zero = 0;
        // Just zero out the write complete field to mark it as invalid. We'll leave the actual flash erase
        // operation for the saving data case. 
        flash__write((uint8_t*)(&zero), sizeof(zero), (uint32_t)&(header->writeComplete));
    }
    else
    {
        // We are saving new data
        // Erase the area
        flash__erase((uint32_t)header, full_length);
        
        // Write initial header
        new_header.writeComplete = 0xFFFFFFFF;    // Leave writeComplete in the erased state
        new_header.signature = signature;
        new_header.length = (uint16_t)full_length;
        new_header.usedPageCount = calculate_contiguous_space((uint16_t)full_length) / FLASH_SECTOR_SIZE;
        
        flash__write((uint8_t*)&new_header.signature, sizeof(new_header.signature) + sizeof(new_header.length) + sizeof(new_header.usedPageCount), (uint32_t)(&header->signature));
        
        // Write header data
        if (headerData != NULL)
            flash__write(headerData, headerLength, (uint32_t)(&header->data[0]));
        
        // Write data
        if (data != NULL)
            flash__write(data, length, (uint32_t)(&header->data[headerLength]));
        
        // Write writeComplete
        new_header.writeComplete = WRITE_COMPLETE_VALUE;
        flash__write((uint8_t*)&new_header.writeComplete, sizeof(new_header.writeComplete), (uint32_t)(&header->writeComplete));
    }

    // Restart timer to unblock measurements
    StartTimestamp();

    return CRQ_PersistOK;
}

static const uint8_t * PersistentStorage_Get(uint32_t signature)
{
    const PersistentStorage_Header_t *item;
    size_t i;
    size_t storageArrayCount = STORAGE_ARRAY_COUNT;
    const uint8_t  *value = NULL;

    // Cycle through the flash pages to more easily find headers
    for (i = 0; i < storageArrayCount; ++i)
    {
        item = &(storage_array[i].header);
        
        if((item->signature == signature) && (item->writeComplete == WRITE_COMPLETE_VALUE))
        {
            // We've found a valid chunk of a data that matches the signature
            value = &(item->data[0]);
            break;
        }
        else if (item->writeComplete == WRITE_COMPLETE_VALUE)
        {
            // We've found a valid chunk of a data, so skip past any pages used by this data.
            i += item->usedPageCount - 1;
        }
        else
        {
            // Default to going to the next page of data. (The for loop will increment the index for us.)
        }
    }

    return value;
}

const CRQ_PersistentStorageApi_t PersistentStorageApi = {
    .Set = PersistentStorage_Set,
    .Get = PersistentStorage_Get,
};


// Helper Functions

static uint16_t calculate_contiguous_space(uint16_t length)
{
    // contiguous space is assumed to be the memory, in FLASH_SECTOR_SIZE increments, which are needed
    // to contain the header and data. So we take the raw data's length, above, and add the size
    // of the header. Then we extend that length to the next page boundary.
    if (length == 0) return 0;
    
    length += sizeof(PersistentStorage_Header_t);
    return (length & (~FLASH_SECTOR_MASK)) + ((length & FLASH_SECTOR_MASK) ? FLASH_SECTOR_SIZE : 0 );
}

static bool is_header_valid(const PersistentStorage_Header_t * header)
{
    if (header->writeComplete == WRITE_COMPLETE_VALUE)
        return true;
    else
        return false;
}

static uint16_t space_until_valid_header(uint8_t index)
{
    // Calculate the number of bytes, in FLASH_SECTOR_SIZE increments, between this header index
    // and the next valid header.
    uint16_t space = 0;
    size_t storageArrayCount = STORAGE_ARRAY_COUNT;
    
    for (; index < storageArrayCount; ++index)
    {
        if (!is_header_valid(&storage_array[index].header))
        {
            space += FLASH_SECTOR_SIZE;
        }
        else
        {
            break;
        }
    }
    
    return space;
}
