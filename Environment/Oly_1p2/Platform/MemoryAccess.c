#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "olympus_1p2.h"
#include "MemoryAccess.h"

const uint32_t RawMemoryRamOffset =	(uint32_t)A_SRAM_BASE;
const uint32_t RamLength = A_SRAM_LENGTH + A_QRAM_LENGTH;
const uint32_t RawMemoryFlashOffset = (uint32_t)A_FLASH_DCT_BASE;
const uint32_t FlashLength =
        A_FLASH_DCT_LENGTH + A_FLASH_RED_LENGTH +
        A_FLASH_LDT0_LENGTH + A_FLASH_LDT1_LENGTH +
        A_FLASH_INFO_LENGTH + A_FLASH_MAIN_LENGTH;
const uint32_t RawMemorySFROffset =	0x4B000;
const uint32_t RawMemorySFR2Offset = 0x4B000; // Olympus 1p2 only has one SFR space so all map to same address

bool IsAddressAndLengthValid(uint32_t address, uint32_t length)
{
    if(length == 0) return false;

    // Flash, RAM and QuickRAM are contiguous, so we can
    // combine their ranges into one.
    if((address >= RawMemoryFlashOffset) && ((address + length) <= (RawMemoryRamOffset + RamLength)))
    {
        return true;
    }
    else if((address >= A_PERIPHERAL_START_ADDR) && ((address + length) <= (A_PERIPHERAL_START_ADDR + A_PERIPHERAL_TOTAL_LENGTH)))
    {
        // This memory space has gaps of unimplemented addresses that need
        // to be checked for.

        uint32_t endAddress = address + length;

        uint32_t upperBits = address & 0xFFFFF800;
        uint32_t lowerBits = endAddress & 0x7FF;

        if(length > 0x800) return false; // No peripheral has a larger length than this.
        if(upperBits != ((endAddress - 1) & 0xFFFFF800)) return false; // Stay within peripheral

        switch(upperBits >> 11)
        {
        case 0x4B000 >> 11: // General Timer
            if(lowerBits <= 0x020) return true;
            break;
        case 0x4C000 >> 11: // WDT (A read to either "unlock" register results in an exception)
            if(lowerBits <= 0x008) return true;
            break;
        case 0x4D000 >> 11: // UART0
            if(lowerBits <= 0x038) return true;
            break;
        case 0x4E000 >> 11: // UART1
            if(lowerBits <= 0x038) return true;
            break;
        case 0x4F000 >> 11: // I2C master
            if(lowerBits <= 0x034) return true;
            break;

        // Cirque-made peripherals will reply with zeros for the
        // addresses between register-backed addresses.
        case 0x50000 >> 11: // Flash Control
        case 0x50800 >> 11: // System Control
        case 0x51000 >> 11: // AFE
        case 0x51800 >> 11: // Dot-Product Engine
        case 0x52000 >> 11: // GPIO
        case 0x52800 >> 11: // I2C Slave
        case 0x53000 >> 11: // PWM
        case 0x53800 >> 11: // PS2
        case 0x54000 >> 11: // Data Flow Controller
            if(lowerBits <= 0x800) return true;
            break;
        default:
            break;
        }
    }

    return false;
}

bool ReadRawMemory(uint32_t address, uint32_t length, uint8_t *data)
{
#if (SECURE_BL_MODE == 1)
    if(IsAddressAndLengthValid(address, length) == false)
    {
        return false;
    }
    else
#endif
    {
        memcpy(data, (uint8_t*)address, length);
        return true;
    }
}

#if (REAL_HW == 0)
uint32_t Write32Count;
uint32_t Write8Count;
#endif

bool WriteRawMemory(uint32_t address, uint32_t length, const uint8_t *data)
{
    bool returnValue = true;
    uint32_t i = 0;
    uint32_t val = 0;

#if (SECURE_BL_MODE == 1)
    if(IsAddressAndLengthValid(address, length) == false)
    {
        returnValue = false;
    }
    else
#endif
    {
        #if (REAL_HW == 0)
        Write32Count = Write8Count = 0;
        #endif

        // do 32bit writes while destination address is boundary aligned and there are >= 4 bytes
        if( address % 4 == 0 )
        {
            while( length - i >= 4 )
            {
                // Oly 1.x is little endian
                val = data[i + 3];
                val <<= 8;
                val |= data[i + 2];
                val <<= 8;
                val |= data[i + 1];
                val <<= 8;
                val |= data[i];
                *((uint32_t*)(address + i)) = val;
                i += 4;

                #if (REAL_HW == 0)
                Write32Count++;
                #endif
            }
        }

        for(;i < length; ++i)
        {
            ((uint8_t*)address)[i] = data[i];

            #if (REAL_HW == 0)
            Write8Count++;
            #endif
        }
    }

    return returnValue;
}
