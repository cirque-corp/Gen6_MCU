#include <stddef.h>
#include "HidHandler_ExtendedAccess.h"
#include "Utils.h"
#include "Config_FeedControl.h"
#include "Config_Plugin_CompAndCorrection.h"
#include "FrameManager.h"
#include "Config_Sensor.h"
#if (SECURE_BL_MODE == 1)
#include "Selector_FuncTable.h"
#endif

#define MAX_RESPONSE_SIZE   (2 + 119 + 1)   // 2 bytes of length, 119 bytes of data, 1 byte of checksum

static void PutLengthInFrontOfResponse(
    CRQ_HidData_t       *responseData,
    uint8_t             *originalBuffer,
    uint16_t            originalBufferLength
    )
{
    uint16_t validCount = responseData->validCount;
    int32_t i;
    uint16_t totalLength = 2 + 1; // 2 for length, and 1 for checksum

    // Determine total length
    for (i = 0; i < validCount; ++i)
    {
        totalLength += responseData->lengths[i];
    }

    // Determine if first response is from original buffer
    if ((responseData->data[0] >= originalBuffer) && (responseData->data[0] < originalBuffer + originalBufferLength))
    {
        // first response is from original buffer. Room has already been reserved for the length so simply adjust it.
        responseData->data[0] -= sizeof(totalLength);
        responseData->lengths[0] += sizeof(totalLength);
        LE_set_u16(responseData->data[0], totalLength);
    }
    else
    {
        // first response is NOT from original buffer. Move it down a slot and place length in first slot
        if (validCount < sizeof(responseData->data) / sizeof(responseData->data[0]) - 1)
        {
            responseData->data[2] = responseData->data[1];
            responseData->lengths[2] = responseData->lengths[1];
            responseData->data[1] = responseData->data[0];
            responseData->lengths[1] = responseData->lengths[0];

            responseData->data[0] = originalBuffer;
            responseData->lengths[0] = sizeof(totalLength);
            LE_set_u16(responseData->data[0], totalLength);
            ++(responseData->validCount);
        }
    }
}

static void PutChecksumAtEndOfResponse(
    CRQ_HidData_t       *responseData,
    uint8_t             *originalBuffer,
    uint16_t            originalBufferLength
    )
{
    uint8_t checksum = 0;
    size_t i;


    for (i = 0; i < responseData->validCount; ++i)
    {
        checksum += Checksum8(responseData->data[i], responseData->lengths[i]);
    }
    --i;

    // Determine if last response slot is from original buffer
    if ((responseData->data[i] >= originalBuffer) && (responseData->data[i] < originalBuffer + originalBufferLength))
    {
        // It is from the original buffer. Space for checksum has been reserved, so simply append it
        responseData->data[i][responseData->lengths[i]++] = checksum;
    }
    else
    {
        // It is NOT from the original buffer. We need to use another slot to place the checksum, for which, space has already been reserved.
        if (i < sizeof(responseData->data) / sizeof(responseData->data[0]) - 1)
        {
            ++i;
            ++(responseData->validCount);
            responseData->data[i] = &originalBuffer[originalBufferLength - 1];
            responseData->lengths[i] = 1;
            responseData->data[i][0] = checksum;
        }
    }
}

static osStatus FeatureReportHandler (
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    ExtAccessHeader_t   accessHeader = { 0 };
    const uint8_t       *ptr;
    uint16_t            bufferSize;
    osStatus            status = osErrorOS;

    // Only Get/Set report requests are supported for this feature report
    // Check for NULL input parameters
    // SetReport requires header data
    // GetReport requires at least header data
    if (((requestType != HID_Req_GetReport) && (requestType != HID_Req_SetReport)) ||
        (hidData == NULL) ||
        (hidData->validCount == 0) ||
        ((hidData->data[0] == NULL) && (hidData->lengths[0] > 0)) ||
        (hidData->lengths[0] < sizeof(ExtAccessHeader_t))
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


    if (requestType == HID_Req_SetReport)  // Extended Write
    {
        uint16_t LengthOfDataToBeChecksumed = sizeof(accessHeader.address) + sizeof(accessHeader.length) + accessHeader.length;
        if (Checksum8(hidData->data[0], LengthOfDataToBeChecksumed) == (hidData->data[0])[LengthOfDataToBeChecksumed])
        {
            status = ExtendedAccess_ProcessSetRequest(sensor, hidData->data[0], hidData->lengths[0]);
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
        ExtAccessResponseHeader_t   *response;
        CRQ_HidData_t   responseData = { 0 };

        // Get response buffer
        status = (osStatus)Cirque_Hid.GetBuffer(handle, (uint8_t**)&response, &bufferSize);
        if (status != osOK) return status;

        // Make sure the requested length can be accommodated by the available buffer size.
        // The "- 3" accounts for 2 bytes of length to go before the data, then 1 byte of
        // checksum to go after it.
        if (accessHeader.length > (bufferSize - 3)) accessHeader.length = bufferSize - 3;

        responseData.validCount = 1;
        responseData.data[0] = response->byteArray;
        responseData.lengths[0] = accessHeader.length;
        status = ExtendedAccess_ProcessGetRequest(sensor, hidData->data[0], hidData->lengths[0], &responseData);

        if (status == osOK)
        {
            PutLengthInFrontOfResponse(&responseData, (uint8_t*)response, bufferSize);
            PutChecksumAtEndOfResponse(&responseData, (uint8_t*)response, bufferSize);

            *hidData = responseData;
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

const HidHandler_IdHandlerPair_t HidHandler_ExtendedAccess = {
    .id = HID_Rep_ID_Ext_Access_Legacy,
    .Handler = FeatureReportHandler,
};

osStatus ExtendedAccess_ProcessGetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responses
    )
{
    ExtAccessHeader_t   accessHeader = { 0 };
    const uint8_t       *ptr;
    uint8_t             topLevel;
    osStatus            status = osErrorParameter;

    ptr = LE_get_u32(data, &accessHeader.address);
    ptr = LE_get_u16(ptr, &accessHeader.length);

    topLevel = (uint8_t)((accessHeader.address & EXT_ACCESS_TOP_LEVEL_ADDR_MASK) >> EXT_ACCESS_TOP_LEVEL_ADDR_SHIFT) & 0xFF;

    
    if (topLevel < sizeof(ExtAccessTopLevelHandlers) / sizeof(ExtAccessTopLevelHandlers[0]))
    {
        if (ExtAccessTopLevelHandlers[topLevel] != NULL)
        {
            status = ExtAccessTopLevelHandlers[topLevel](sensor, HID_Req_GetReport, data, size, responses);
        }
    }

    return status;
}

osStatus ExtendedAccess_ProcessSetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size
    )
{
    ExtAccessHeader_t   accessHeader = { 0 };
    const uint8_t       *ptr;
    uint8_t             topLevel;
    osStatus            status = osErrorParameter;

#if (SECURE_BL_MODE == 1)
    if (SelectorFunctionTable.IsLockdownActive() == true)
    {
        status = osErrorOS;
    }
    else
#endif
    {
        ptr = LE_get_u32(data, &accessHeader.address);
        ptr = LE_get_u16(ptr, &accessHeader.length);

        topLevel = (uint8_t)((accessHeader.address & EXT_ACCESS_TOP_LEVEL_ADDR_MASK) >> EXT_ACCESS_TOP_LEVEL_ADDR_SHIFT) & 0xFF;

        if (topLevel < sizeof(ExtAccessTopLevelHandlers) / sizeof(ExtAccessTopLevelHandlers[0]))
        {
            if (ExtAccessTopLevelHandlers[topLevel] != NULL)
            {
                status = ExtAccessTopLevelHandlers[topLevel](sensor, HID_Req_SetReport, data, size, NULL);
            }
        }
    }

    return status;
}
