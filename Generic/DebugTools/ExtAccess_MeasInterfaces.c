#include <stddef.h>
#include "ExtAccess_MeasInterfaces.h"
#include "Utils.h"
#include "MemoryAccess.h"
#include "CustomMeas.h"
#include "PowerManager.h"

// processors allocated in ProjectConfig.c
extern ExtAccess_MeasInterface_ProcessInfo_t* ExtAccess_MeasInterface_Processors[];
extern const size_t ExtAccess_MeasInterface_Processors_Count;

osStatus ExtAccess_MeasInterfaces(
	Sensor_t            *sensor,
	Hid_RequestType_t   requestType,
	uint8_t             *data,
	uint16_t            size,
	CRQ_HidData_t       *responseData
)
{
	uint32_t addr;
	ExtAccessHeader_t *header = (ExtAccessHeader_t*)data;
	uint16_t requestedLength;
	uint8_t const *dataPtr;
	bool success = false;
	ExtAccess_MeasInterface_t interface;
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

	interface = (addr >> 24) & 0x0000000F;

	uint32_t region = (addr >> 20) & 0x0000000F;
	uint32_t element = (addr >> 12) & 0x000000FF;
	uint32_t offset = addr & 0x00000FFF;
	ExtAccess_MeasRegionInfo_t regionInfo;

	for (size_t i = 0; i < ExtAccess_MeasInterface_Processors_Count; ++i)
	{
		if (interface == ExtAccess_MeasInterface_Processors[i]->InterfaceType)
		{
			if (ExtAccess_MeasInterface_Processors[i]->InterfaceProcessor != NULL &&
				ExtAccess_MeasInterface_Processors[i]->pInterfaceProcessorInfo != NULL)
			{
				success = ExtAccess_MeasInterface_Processors[i]->InterfaceProcessor(
							ExtAccess_MeasInterface_Processors[i]->pInterfaceProcessorInfo,
							region, &regionInfo);

				if (success)
				{
					if ((element * regionInfo.elementSize) + offset + requestedLength <= regionInfo.regionSize)
					{
						if (requestType == HID_Req_GetReport)
						{
							success = ReadRawMemory((uint32_t)(regionInfo.pRegionAddressBase + (element * regionInfo.elementSize) + offset),
													requestedLength, responseData->data[0]);
							if (success)
							{
								responseData->lengths[0] = requestedLength;
							}
						}
						else
						{
							success = WriteRawMemory((uint32_t)(regionInfo.pRegionAddressBase + (element * regionInfo.elementSize) + offset),
												     requestedLength, dataPtr);

							if(ExtAccess_MeasInterface_Processors[i]->InterfaceSetWritten != NULL)
								ExtAccess_MeasInterface_Processors[i]->InterfaceSetWritten(ExtAccess_MeasInterface_Processors[i]->pInterfaceProcessorInfo);
								
							PowerManager_CantSuspend();
						}
					}
				}
				break;
			}
		}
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

