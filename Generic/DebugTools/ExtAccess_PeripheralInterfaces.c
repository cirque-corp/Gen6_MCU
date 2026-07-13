#include <stddef.h>
#include "ExtAccess_PeripheralInterfaces.h"
#include "Utils.h"
#include "MemoryAccess.h"

static ExtAccess_PeripheralInterface_ProcessInfo_t** ExtAccess_PeripheralInterface_Processors;
static uint32_t ExtAccess_PeripheralInterface_Processors_Count;

void ExtAccess_PeripheralInterfaces_Init(
	ExtAccess_PeripheralInterface_ProcessInfo_t** Processors,
	uint32_t ProcessorsSize)
{
	ExtAccess_PeripheralInterface_Processors = Processors;
	ExtAccess_PeripheralInterface_Processors_Count = ProcessorsSize;
}

osStatus ExtAccess_PeripheralInterfaces(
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
	ExtAccess_PeripheralInterface_t interface;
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

	uint32_t region = (addr >> 16) & 0x000000FF;
	uint32_t offset = addr & 0x0000FFFF;
	ExtAccess_PeripheralRegionInfo_t regionInfo;

	for (size_t i = 0; i < ExtAccess_PeripheralInterface_Processors_Count; ++i)
	{
		if (interface == ExtAccess_PeripheralInterface_Processors[i]->InterfaceType)
		{
			if (ExtAccess_PeripheralInterface_Processors[i]->InterfaceProcessor != NULL &&
				ExtAccess_PeripheralInterface_Processors[i]->pInterfaceProcessorInfo != NULL)
			{
				success = ExtAccess_PeripheralInterface_Processors[i]->InterfaceProcessor(
							ExtAccess_PeripheralInterface_Processors[i]->pInterfaceProcessorInfo,
							region, &regionInfo);

				if (success)
				{
					if (offset + requestedLength <= regionInfo.regionSize)
					{
						if (requestType == HID_Req_GetReport)
						{
							if(regionInfo.accessType == ExtAccess_PeripheralInterfaces_WriteOnlyAccess)
							{
								success = false;
							}
							else
							{
								success = ReadRawMemory((uint32_t)(regionInfo.pRegionAddressBase + offset),
													requestedLength, responseData->data[0]);
							}

							if (success)
							{
								responseData->lengths[0] = requestedLength;

								// apply mask if mask valid and not reading the info or mask data
								if(regionInfo.pDataMask != NULL)
								{
									for(size_t i = 0; i < requestedLength; ++i)
									{
										responseData->data[0][i] &= regionInfo.pDataMask[offset + i];
									}
								}
							}
						}
						else
						{
							if(regionInfo.accessType == ExtAccess_PeripheralInterfaces_ReadOnlyAccess)
							{
								success = false;
							}
							else
							{
								// if the data mask is valid do read/modify/writes incorporating mask
								if(regionInfo.pDataMask != NULL)
								{
									uint8_t val;

									for(size_t i = 0; i < requestedLength; ++i)
									{
										ReadRawMemory((uint32_t)(regionInfo.pRegionAddressBase + offset + i), 1, &val);

										val &= ~regionInfo.pDataMask[offset + i];
										val |= regionInfo.pDataMask[offset + i] & dataPtr[offset + i];

										WriteRawMemory((uint32_t)(regionInfo.pRegionAddressBase + offset + i),
																 1, &val);
									}
								}
								else // otherwise no mask, just do write
								{
									WriteRawMemory((uint32_t)(regionInfo.pRegionAddressBase + offset),
															  requestedLength, dataPtr);
								}

								if(ExtAccess_PeripheralInterface_Processors[i]->InterfaceSetWritten != NULL)
									ExtAccess_PeripheralInterface_Processors[i]->InterfaceSetWritten((*ExtAccess_PeripheralInterface_Processors[i]).pInterfaceProcessorInfo);

								success = true;
							}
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

