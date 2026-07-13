#include <stddef.h>
#include "ExtAccess_DevelopmentData.h"
#include "Utils.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#include "BuiltInFactoryComp.h"

static bool RespondToGetRequestWithImage(uint8_t *imageBuffer, uint16_t imageSize, uint16_t offset, uint16_t requestedLength, CRQ_HidData_t *responseData);

osStatus ExtAccess_DevelopmentData(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    )
{
    uint32_t                    addr;
    ExtAccessHeader_t           *header = (ExtAccessHeader_t*)data;
    uint16_t                    requestedLength;
#if (FRAME_GRABBER == 1)
    uint8_t const               *dataPtr;
    uint32_t                    index;
#endif
    bool                        success = true;
    uint16_t                    offset;
    uint32_t                    dataType;


    if ((sensor == NULL) ||
        ((requestType != HID_Req_GetReport) && (requestType != HID_Req_SetReport)) ||
        (header == NULL) ||
        (size < sizeof(*header)) ||
        ((requestType == HID_Req_GetReport) && ((responseData == NULL) || (responseData->validCount == 0)))
        )
    {
        return osErrorParameter;
    }

    LE_get_u32((uint8_t*)&header->address, &addr);
#if (FRAME_GRABBER == 1)
    dataPtr =
#endif
    LE_get_u16((uint8_t const *)&header->length, &requestedLength);

    dataType = EXT_ACCESS_DEV_GET_TYPE_FROM_ADDR(addr);
#if (FRAME_GRABBER == 1)
    index = EXT_ACCESS_DEV_GET_INDEX_FROM_ADDR(addr);
#endif
    offset = EXT_ACCESS_DEV_GET_OFFSET_FROM_ADDR(addr);

    //Checks
    if ((dataType >= ExtAccess_DevelopmentData_Max) ||
        (dataType <= ExtAccess_DevelopmentData_RSVD) ||
        (
            (dataType >= ExtAccess_DevelopmentData_LiveImageFirst) &&
            (dataType <= ExtAccess_DevelopmentData_LiveImageLast)
#if (FRAME_GRABBER == 1)
                &&
            (index >= ExtAccess_DevelopmentData_Context->frameGrabberIndexCount)
#endif
        ))
    {
        return osErrorParameter;
    }

    if ((requestType == HID_Req_SetReport) && (size >= sizeof(*header) + sizeof(ExtAccess_DevData_SetHeader_t)))
    {
        if ( (dataType == ExtAccess_DevelopmentData_Comp)
            ||
            (dataType >= ExtAccess_DevelopmentData_FactoryComp) )
        {
            // Nothing to do
        }
        else // Must be LiveImage type, until more types are added
        {
#if (FRAME_GRABBER == 1)
            ExtAccess_DevData_SetHeader_t setHeader = { *dataPtr++, *dataPtr++ };
            uint8_t command = ExtAccess_DevelopmentData_Context->frameGrabberArray[index].command &= ~FrameGrab_TypesMask;

            if (setHeader.doneWithData)
            {
                // Set commands to inform FrameGrabber to release any used buffer
                command = (command & ~FrameGrab_Persistent) | FrameGrab_FrameReady | FrameGrab_FrameDone;
            }

            if (setHeader.requestData)
            {
                // If requesting new data, mark as persistent so FrameGrabber will clear previous buffer, if any,
                // then re-request data for the given data type.
                command |= EXT_ACCESS_DEV_LIVE_TYPE_TO_FRAME_GRABBER_TYPE(dataType) | FrameGrab_Persistent;
            }

            ExtAccess_DevelopmentData_Context->frameGrabberArray[index].command = command;
#endif // FRAME_GRABBER
        }
    }
    if (requestType == HID_Req_GetReport)
    {
        if (dataType == ExtAccess_DevelopmentData_Comp)
        {
            success = RespondToGetRequestWithImage(
                (uint8_t*)sensor->compMatrix,
                sensor->compMatrixSize,
                offset, requestedLength, responseData);
        }
#if (RADICAL_FEATURE == 0)
        else if (dataType == ExtAccess_DevelopmentData_FactoryComp)
        {
            const MeasResultDescriptor_t *factoryComp = GetFactoryComp();

            if (factoryComp == NULL)
            {
                success = RespondToGetRequestWithImage(
                    NULL, 0,
                    0, 0, responseData);
            }
            else
            {
                success = RespondToGetRequestWithImage(
                    (uint8_t*)factoryComp->buffer,
                    (uint16_t)(factoryComp->xSize * factoryComp->ySize * sizeof(int16_t)),
                    offset, requestedLength, responseData);
            }
        }
#if (DEFAULT_FACTORY_COMP == 1)
        else if (dataType == ExtAccess_DevelopmentData_BuiltInFactoryComp)
        {
#if (DEFAULT_FACTORY_COMP_MAKE_REPLACEABLE == 1)
            success = RespondToGetRequestWithImage(
                (uint8_t*)&Project_BuiltInFactoryCompImage.buffer[0],
                Project_BuiltInFactoryCompImage.xSize * Project_BuiltInFactoryCompImage.ySize * sizeof(int16_t),
                offset, requestedLength, responseData);
#else
            success = RespondToGetRequestWithImage(
                (uint8_t*)&Project_BuiltInFactoryCompImage[0],
                sizeof(Project_BuiltInFactoryCompImage),
                offset, requestedLength, responseData);
#endif
        }
#endif // DEFAULT_FACTORY_COMP
#endif // RADICAL_FEATURE
#if (FRAME_GRABBER == 1)
        else if (ExtAccess_DevelopmentData_Context->frameGrabberArray[index].command & FrameGrab_FrameReady)
        {
            success = RespondToGetRequestWithImage(
                ExtAccess_DevelopmentData_Context->frameGrabberArray[index].dataBuffer,
                (uint16_t)osPoolGetItemSize(ExtAccess_DevelopmentData_Context->frameGrabberArray[index].dataPool),
                offset, requestedLength, responseData);
        }
#endif
        else
        {
            success = RespondToGetRequestWithImage(
                NULL, 0,
                0, 0, responseData);
        }
    }

    if (success)
    {
        return osOK;
    }
    else
    {
        return osErrorValue;
    }
}

static bool RespondToGetRequestWithImage(uint8_t *imageBuffer, uint16_t imageSize, uint16_t offset, uint16_t requestedLength, CRQ_HidData_t *responseData)
{
    if (imageBuffer != NULL)
    {
        size_t responseIndex = 0;

        // If the offset includes the first 2 bytes of length, add them to the first buffer
        if (offset < sizeof(uint16_t) && (responseData->lengths[0] >= sizeof(uint16_t)))
        {
            switch (offset)
            {
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#endif
            case 0:
                responseData->data[responseIndex][0] = (uint8_t)(imageSize & 0xFF);
            case 1:
                responseData->data[responseIndex][1] = (uint8_t)((imageSize >> 8) & 0xFF);
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
            default:
                break;
            }

            responseData->lengths[0] = sizeof(imageSize) - offset;
            requestedLength -= (uint16_t)(sizeof(imageSize) - offset);
            offset += sizeof(imageSize) - offset;

            ++responseIndex;
        }

        if (requestedLength > imageSize - offset + sizeof(imageSize))
        {
            requestedLength = (uint16_t)(imageSize - offset + sizeof(imageSize));
        }

        if (requestedLength > 0)
        {
            responseData->data[responseIndex] = &imageBuffer[offset - sizeof(imageSize)];
            responseData->lengths[responseIndex] = requestedLength;
            responseData->validCount = (uint16_t)responseIndex + 1;
        }
        else if (responseIndex != 0)
        {
            responseData->data[responseIndex] = NULL;
            responseData->lengths[responseIndex] = 0;
            responseData->validCount = (uint16_t)responseIndex;
        }
        else
        {
            responseData->data[0] = NULL;
            responseData->lengths[0] = 0;
            responseData->validCount = 0;
            return false;
        }
    }
    else
    {
        responseData->data[0][0] = 0;
        responseData->lengths[0] = 1;
        responseData->validCount = 1;
    }

    return true;
}
