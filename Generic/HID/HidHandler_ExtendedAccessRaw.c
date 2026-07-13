
//#include "Config_FeedControl.h"
//#include "Config_Plugin_CompAndCorrection.h"
//#include "FrameManager.h"
#include <stddef.h>
#include "Utils.h"
#include "MemoryAccess.h"
#include "HidHandler_ExtendedAccessRaw.h"

#define MAX_RESPONSE_SIZE   (2 + 119 + 1)   // 2 bytes of length, 119 bytes of data, 1 byte of checksum

static osStatus FeatureReportHandler (
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    ExtAccessRawHeader_t   accessHeader = { 0 };
    const uint8_t       *ptr;
    uint16_t            bufferSize;
    osStatus            status = osErrorOS;
    //uint8_t             topLevel;

    // Only Get/Set report requests are supported for this feature report
    // Check for NULL input parameters
    // SetReport requires header data
    // GetReport requires at least header data
    if (((requestType != HID_Req_GetReport) && (requestType != HID_Req_SetReport)) ||
        (hidData == NULL) ||
        (hidData->validCount == 0) ||
        ((hidData->data[0] == NULL) && (hidData->lengths[0] > 0)) ||
        (hidData->lengths[0] < sizeof(ExtAccessRawHeader_t))
        )
    {
        if (hidData != NULL)
        {
            hidData->validCount = 0;
            hidData->data[0] = NULL;
            hidData->lengths[0] = 0;
        }
        return osErrorParameter;
    }

    ptr = LE_get_u32(hidData->data[0], &accessHeader.address);
    ptr = LE_get_u16(ptr, &accessHeader.length);

    //topLevel = (uint8_t)((accessHeader.address & EXT_ACCESS_TOP_LEVEL_ADDR_MASK) >> EXT_ACCESS_TOP_LEVEL_ADDR_SHIFT) & 0xFF;


    if (requestType == HID_Req_SetReport)  // Extended Write
    {
    	uint16_t LengthOfDataToBeChecksumed = sizeof(accessHeader.address) + sizeof(accessHeader.length) + accessHeader.length;
    	if (Checksum8(hidData->data[0], LengthOfDataToBeChecksumed) == (hidData->data[0])[LengthOfDataToBeChecksumed])
        //if (Checksum8(hidData->data[0], sizeof(accessHeader.address) + sizeof(accessHeader.length) + accessHeader.length + 1) == 0)
        {
            status = ExtendedAccessRaw_ProcessSetRequest(sensor, hidData->data[0], hidData->lengths[0]);
        }
        else
        {
            status = osErrorParameter;
        }

        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;
    }
    else // HID_Req_GetReport               // Extended Read
    {
        ExtAccessRawResponseHeader_t   *response;

        // Get response buffer
        status = (osStatus)Cirque_Hid.GetBuffer(handle, (uint8_t**)&response, &bufferSize);
        if (status != osOK) return status;

        // Make sure the requested length can be accomodated by the available buffer size.
        // The "- 3" accounts for 2 bytes of length to go before the data, then 1 byte of
        // checksum to go after it.
        if (accessHeader.length > (bufferSize - 3)) accessHeader.length = bufferSize - 3;

        status = ExtendedAccessRaw_ProcessGetRequest(sensor, hidData->data[0], hidData->lengths[0], response->byteArray, &accessHeader.length);

        if (status == osOK)
        {
            // Store length (2 bytes for length, data length, and 1 byte of checksum)
            bufferSize = 2 + accessHeader.length + 1;
            LE_set_u16((uint8_t*)&response->length, bufferSize);

            // Calculate checksum (make sure to calculate it over the length field and all data bytes)
            response->byteArray[accessHeader.length] = Checksum8((uint8_t*)response, accessHeader.length + sizeof(response->length));

            hidData->validCount = 1;
            hidData->data[0] = (uint8_t*)response;
            hidData->lengths[0] = bufferSize;
        }
        else
        {
            hidData->validCount = 0;
            hidData->data[0] = NULL;
            hidData->lengths[0] = 0;
        }
    }

    if (status == osOK)
    {
        return osOK;
    }
    else
    {
        return osErrorValue;
    }
}

const HidHandler_IdHandlerPair_t HidHandler_ExtendedAccessRaw = {
    .id = HID_Rep_ID_Ext_Access_Raw_Legacy,
    .Handler = FeatureReportHandler,
};

osStatus ExtendedAccessRaw_ProcessGetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size,
    uint8_t             *response,
    uint16_t            *responseLength
    )
{
    ExtAccessRawHeader_t   accessHeader = { 0 };
    const uint8_t       *ptr;
    //uint8_t             topLevel;
    osStatus            status = osErrorParameter;
    (void)sensor;
    (void)size;

    ptr = LE_get_u32(data, &accessHeader.address);
    ptr = LE_get_u16(ptr, &accessHeader.length);
    
    // Offset ptr by 2 to leave space for length data.
    status = ReadRawMemory(accessHeader.address, (uint32_t)*responseLength, response) ? osOK : osErrorResource;
    return status;
}

osStatus ExtendedAccessRaw_ProcessSetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size
    )
{
    ExtAccessRawHeader_t   accessHeader = { 0 };
    const uint8_t       *ptr;
    //uint8_t             topLevel;
    osStatus            status = osErrorParameter;
    (void)sensor;
    (void)size;

    ptr = LE_get_u32(data, &accessHeader.address);
    ptr = LE_get_u16(ptr, &accessHeader.length);

    status = WriteRawMemory(accessHeader.address, (uint32_t)accessHeader.length, ptr) ? osOK : osErrorResource;
    return status;
}

