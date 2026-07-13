#include "Config_LegacyAdapter.h"

#include "Config.h"
#include "Utils.h"
#include <string.h>
#include "Config_FeedControl.h"
#include "Config_Sensor.h"
#include "Config_Plugin_CompAndCorrection.h"
#include "FeedControl.h"


static bool ReadVirtualMemory(uint32_t address, uint16_t *length, uint8_t *data, Sensor_t *sensor);
static bool WriteVirtualMemory(uint32_t address, uint16_t *length, const uint8_t *data, Sensor_t *sensor);
static bool ReadCompMatrix(uint32_t address, uint16_t *length, uint8_t *data, Sensor_t *sensor);

static uint8_t ScratchMemory[5] = { 0 };
extern int16_t *CompPtr;

osStatus Config_LegacyAdapter_ExtAccessTopLevelHandler(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    )
{
    ExtAccessHeader_t           accessHeader;
    const uint8_t               *ptr;


    if (((requestType != HID_Req_GetReport) && (requestType != HID_Req_SetReport)) ||
        (data == NULL) ||
        (size < sizeof(accessHeader)) ||
        ((requestType == HID_Req_GetReport) && ((responseData == NULL) || (responseData->validCount == 0)))
        )
    {
        return osErrorParameter;
    }

    ptr = LE_get_u32(data, &accessHeader.address);
    ptr = LE_get_u16(ptr, &accessHeader.length);

    if (requestType == HID_Req_GetReport)
    {
        return ReadVirtualMemory(accessHeader.address, &responseData->lengths[0], responseData->data[0], sensor) ? osOK : osErrorResource;
    }
    else
    {
        return WriteVirtualMemory(accessHeader.address, &accessHeader.length, ptr, sensor) ? osOK : osErrorResource;
    }
}

static bool ReadVirtualMemory(uint32_t address, uint16_t *length, uint8_t *data, Sensor_t *sensor)
{
    bool                    returnValue = true;
    uint16_t                remainingBytes = *length;
    Config_FeedControl_RO_t *feedConfigRO;
    Config_Sensor_RO_t      *sensor0_RO;
    uint8_t                 numX;
    uint8_t                 numY;

    // This will take the address and determine if it is in range of valid addresses
    // then read data to the buffer for the length given. If the start is
    // valid but some address after that is not, the operation will stop and the
    // length field will be updated with where it stopped.
    // To support consecutive accesses, the break statement is conditional and will
    // fall through to the next case if there is length left.

    sensor0_RO = (Config_Sensor_RO_t*)Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_Sensor, 0));

    numX = (sensor0_RO == NULL) ? 0 : sensor0_RO->electrodeCountX;
    numY = (sensor0_RO == NULL) ? 0 : sensor0_RO->electrodeCountY;

    // Allow legacy method of reading the comp matrix
    if (address < (0xC2C0))
    {
        return ReadCompMatrix(address, length, data, sensor);
    }

    switch (address)
    {
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#endif
    case 0xC2C0:    // Firmware ID
        *(data++) = 0x02;
        if (--remainingBytes == 0) break;
    case 0xC2C1:    // Firmware Version
        *(data++) = 0x1E;
        if (--remainingBytes == 0) break;
    case 0xC2C2:    // Scratch Memory
        *(data++) = ScratchMemory[0];
        if (--remainingBytes == 0) break;
    case 0xC2C3:    // Scratch Memory
        *(data++) = ScratchMemory[1];
        if (--remainingBytes == 0) break;
    case 0xC2C4:    // Scratch Memory
        *(data++) = ScratchMemory[2];
        if (--remainingBytes == 0) break;
    case 0xC2C5:    // Scratch Memory
        *(data++) = ScratchMemory[3];
        if (--remainingBytes == 0) break;
    case 0xC2C6:    // Scratch Memory
        *(data++) = ScratchMemory[4];
        if (--remainingBytes == 0) break;
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

    case 0xC2C7:    // Absolute/Relative Mode Control
        feedConfigRO = (Config_FeedControl_RO_t*)Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_FeedControl, 0));
        if ((feedConfigRO != NULL) && (feedConfigRO->configDataHeader.rwData != NULL))
        {
            *( data++ ) = FeedControl__IsFeedTypeAbsolute_ActiveInterface() ? 0x01 : 0x00;
        }
        if (--remainingBytes == 0) break;

        break;

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#endif
        // Kludge to support reading sensory geometry from the Alps ID bits
    case 0xc396:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;
    case 0xc397:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;
    case 0xc398:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;
    case 0xc399:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;
    case 0xc39a:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;

    case 0xC39B:    // Alps ID byte 6 = X electode count
        *(data++) = numX;
        if (--remainingBytes == 0) break;

    case 0xC39C:    // Alps ID byte 7 = Y electode count
        *(data++) = numY;
        if (--remainingBytes == 0) break;

    case 0xc39d:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;
    case 0xc39e:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    case 0xc39f:
        *(data++) = 0x00;
        if (--remainingBytes == 0) break;

        break;

    default:
        returnValue = false;
        break;
    }

    *length -= remainingBytes;

    return returnValue;
}

static bool WriteVirtualMemory(uint32_t address, uint16_t *length, const uint8_t *data, Sensor_t *sensor)
{
    bool                    returnValue = true;
    uint16_t                remainingBytes = *length;
    Config_FeedControl_RO_t *feedConfigRO;
    Config_Plugin_Comp_RO_t *comp0_RO = NULL;
    (void)sensor;

    // This will take the address and determine if it is in range of valid addresses
    // then write data to the buffer for the length given. If the start is
    // valid but some address after that is not, the operation will stop and the
    // length field will be updated with where it stopped.
    // To support consecutive accesses, the break statement is conditional and will
    // fall through to the next case if there is length left.

    switch (address)
    {
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#endif
    case 0xC2C0:    // Firmware ID
        data++;
        if (--remainingBytes == 0) break;
    case 0xC2C1:    // Firmware Version
        data++;
        if (--remainingBytes == 0) break;
    case 0xC2C2:    // Scratch Memory
        ScratchMemory[0] = *(data++);
        if (--remainingBytes == 0) break;
    case 0xC2C3:    // Scratch Memory
        ScratchMemory[1] = *(data++);
        if (--remainingBytes == 0) break;
    case 0xC2C4:    // Scratch Memory
        ScratchMemory[2] = *(data++);
        if (--remainingBytes == 0) break;
    case 0xC2C5:    // Scratch Memory
        ScratchMemory[3] = *(data++);
        if (--remainingBytes == 0) break;
    case 0xC2C6:    // Scratch Memory
        ScratchMemory[4] = *(data++);
        if (--remainingBytes == 0) break;
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

    case 0xC2C7:    // Absolute/Relative Mode Control
        feedConfigRO = (Config_FeedControl_RO_t*)Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_FeedControl, 0));
        if ((feedConfigRO != NULL) && (feedConfigRO->configDataHeader.rwData != NULL))
        {
            if ( *( data++ ) & 0x01 )
            {
                FeedControl__SetFeedTypeAbsolute_ActiveInterface();
            }
            else
            {
                FeedControl__SetFeedTypeRelative_ActiveInterface();
            }
        }

        if (--remainingBytes == 0) break;

        break;

    case 0xC500:    // trigger comp to be saved to persistent storage
        if (*(data++) == 0x01)
        {
            if (comp0_RO == NULL)
            {
                comp0_RO = (Config_Plugin_Comp_RO_t*)Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_Comp, 0));
            }


            if (comp0_RO != NULL)
            {
                ((Config_Plugin_Comp_NonPersist_t*)(comp0_RO->configDataHeader.nonPersistData))->commandFlags |= COMP_CMD__SAVE_FACTORY_COMP;
            }
            else
            {
                returnValue = false;
            }
        }
        break;

    default:
        returnValue = false;
        break;
    }

    *length -= remainingBytes;

    return returnValue;
}

static bool ReadCompMatrix(uint32_t address, uint16_t *length, uint8_t *data, Sensor_t *sensor)
{
    uint16_t           remainingBytes = *length;
    Config_Sensor_RO_t *sensor0_RO;
    uint8_t            numX;
    uint8_t            numY;
    uint8_t            *currentComp1;
    uint16_t           compLen;
    (void)sensor;

    // TODO: for now, the address is ignored.  It is assumed that a request to read the comp
    // matrix will do just that.  In the future, the address may specify _which_ comp matrix,
    // and possibly an offset into that matrix.

    sensor0_RO = (Config_Sensor_RO_t*)Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_Sensor, 0));

    numX = (sensor0_RO == NULL) ? 0 : sensor0_RO->electrodeCountX;
    numY = (sensor0_RO == NULL) ? 0 : sensor0_RO->electrodeCountY;
    compLen = (uint16_t)(numX * numY) * 2;  // Always assuming cell size is 16 bits (2 bytes)

    currentComp1 = (uint8_t*)CompPtr;

    // Check (length == compLen) ?  For now, just ignoring requested length,
    // and returning actual comp matrix size.
    if (currentComp1 == NULL)
        return false;

    // The following will have to change when we go to two comp matrices
    if ((address < 0xc2c0) && (address >(uint32_t)(0xc2c0 - compLen)))
        currentComp1 += (0xc2c0 - address);

    for (;;)
    {
        *data++ = *currentComp1++;
        if (--remainingBytes == 0)
            break;
    }

    return true;
}
