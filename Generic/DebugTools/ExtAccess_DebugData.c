#include <string.h>
#include "ExtAccess_DebugData.h"
#include "Utils.h"
#include "MemoryAccess.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#if (EXT_ACCESS_DEBUG__EXTERNAL_AFE == 1)
#include "AsicAccessLib.h"
#include "IMC1000.h"
#endif // (EXT_ACCESS_DEBUG__EXTERNAL_AFE == 1)

#if (EXT_ACCESS_DEBUG__RNG_TESTS_ENABLED == 1)
#include "RNG.h"
#endif // (EXT_ACCESS_DEBUG__EXTERNAL_AFE == 1)


osStatus ExtAccess_DebugData(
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
	uint8_t const               *dataPtr;
	bool                        success = false;
	ExtAccess_DebugDataRegion_t region;
	uint32_t                    offset;
	(void)sensor;


	if (((requestType != HID_Req_GetReport) && (requestType != HID_Req_SetReport)) ||
		(header == NULL) ||
		(size < sizeof(*header)) ||
		((requestType == HID_Req_GetReport) && ((responseData == NULL) || (responseData->validCount == 0)))
		)
	{
		return osErrorParameter;
	}

	LE_get_u32((uint8_t*)&header->address, &addr);
	dataPtr = LE_get_u16((uint8_t const *)&header->length, &requestedLength);

	region = EXT_ACCESS_DEBUG_DATA_REGION_FROM_ADDR(addr);

	offset = addr & 0x00FFFFFF;

	switch (region)
	{
		case ExtAccess_DebugData_Flash:
		{
			offset += RawMemoryFlashOffset;
			break;
		}
		case ExtAccess_DebugData_RAM:
		{
			offset += RawMemoryRamOffset;
			break;
		}
		case ExtAccess_DebugData_SFR:
		{
			offset += RawMemorySFROffset;
			break;
		}
        case ExtAccess_DebugData_SFR2:
		{
			offset += RawMemorySFR2Offset;
			break;
		}
        case ExtAccess_DebugData_Info:
        case ExtAccess_DebugData_Max:
        case ExtAccess_DebugData_Reserved:
        default:
        	break;
	}

	if ((region == ExtAccess_DebugData_Flash) ||
		(region == ExtAccess_DebugData_RAM) ||
		(region == ExtAccess_DebugData_SFR) ||
        (region == ExtAccess_DebugData_SFR2))
    {
        if (requestType == HID_Req_GetReport)
        {
            success = ReadRawMemory(offset, requestedLength, responseData->data[0]);
            if (success)
            {
                responseData->lengths[0] = requestedLength;
            }
        }
        else
        {
            success = WriteRawMemory(offset, requestedLength, dataPtr);
        }
    }
    else if ((region == ExtAccess_DebugData_Info) && (requestType == HID_Req_GetReport))
    {
        uint8_t tempBuf[sizeof( ExtAccess_DebugData_Info_t )];
        uint8_t *responsePtr = &tempBuf[0];// responseData->data[0];

        // Keep data in same order as ExtAccess_DebugData_Info_t
        responsePtr = LE_set_u32( responsePtr, RawMemoryFlashOffset );
        responsePtr = LE_set_u32( responsePtr, RawMemoryRamOffset );
        responsePtr = LE_set_u32( responsePtr, RawMemorySFROffset );
        responsePtr = LE_set_u32( responsePtr, RawMemorySFR2Offset );

        if ( offset < sizeof( ExtAccess_DebugData_Info_t ) )
        {
            uint16_t copyLength = ( requestedLength < ( sizeof( ExtAccess_DebugData_Info_t ) - offset ) ) ?
                        requestedLength :
                        (uint16_t)( sizeof( ExtAccess_DebugData_Info_t ) - offset );
            memcpy( responseData->data[0], &tempBuf[offset], copyLength );
            responseData->lengths[0] = requestedLength;

            success = true;
        }
        else
        {
            success = false;
        }
    }
    else if ((region == ExtAccess_DebugData_AFE_SFR))
    {
#if (EXT_ACCESS_DEBUG__EXTERNAL_AFE == 1)
    	// Because these requests are interrupt driven and happen in an interrupt context,
    	// we need to promote the NDMA interrupt to highest priority temporarily

        NVIC_SetPriority(DMA_IRQn, IrqPriority_RealTime);

    	if(requestType == HID_Req_GetReport)
    	{
    		Cirque_Status_t result = AsicAccess_Read(offset, responseData->data[0], requestedLength);
    		if(result == Cirque_OK)
    		{
    			responseData->lengths[0] = requestedLength;
    			success = true;
    		}
    	}
    	else
    	{
    		Cirque_Status_t result = AsicAccess_Write(offset, (uint8_t *)dataPtr, requestedLength);
    		success = (result == Cirque_OK);
    	}

        NVIC_SetPriority(DMA_IRQn, IrqPriority_Normal);
#endif // (EXT_ACCESS_DEBUG__EXTERNAL_AFE == 1)
    }
    else if ((region == ExtAccess_DebugData_RNG_TEST))
	{
#if (EXT_ACCESS_DEBUG__RNG_TESTS_ENABLED == 1)
		if(requestType == HID_Req_GetReport)
		{
			RNG_get_buffer(responseData->data[0], requestedLength);
		}
		else
		{
			RNG_set_seed(dataPtr, requestedLength);
		}
		success = true;
#endif // (EXT_ACCESS_DEBUG__EXTERNAL_AFE == 1)
	}


    if (success)
    {
        return osOK;
    }
    else
    {
        return osErrorOS;
    }
}
