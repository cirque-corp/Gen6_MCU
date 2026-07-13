#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "PlatformFunctions.h"
#include "Utils.h"
#include "MemoryAccess.h"
#include "ExtAccess_PeripheralInterfaces_Gpio.h"

bool ExtAccess_PeripheralInterface_GpioProcess(void* pInterfaceProcessorInfo,
                                               uint32_t region,
                                               ExtAccess_PeripheralRegionInfo_t* pRegionInfo)
{
    ExtAccess_PeripheralInterface_Gpio_Info_t* pExtAccess_PeripheralInterface_Gpio_Info =
        (ExtAccess_PeripheralInterface_Gpio_Info_t*)pInterfaceProcessorInfo;

    bool retval = true;

    switch (region)
	{
		case ExtAccess_Gpio_InfoData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->InfoDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_MaskData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->MaskInfoDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_DataOutData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->DataOutInfoDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_DataInData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->DataInDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_InputEnableData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->InputEnableDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_OutputEnableData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->OutputEnableDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_OpenDrainData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->OpenDrainDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_PullUpDownEnableData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->PullUpDownEnableDataRegionInfo;
			break;
		}
		case ExtAccess_Gpio_PullPolarityData:
		{
			*pRegionInfo = pExtAccess_PeripheralInterface_Gpio_Info->PullPolarityDataRegionInfo;
			break;
		}
		default:
		{
			retval = false;
			break;
		}
	}

    return retval;
}

void ExtAccess_GpioSetWritten(void* pInterfaceProcessorInfo)
{
    ((ExtAccess_PeripheralInterface_Gpio_Info_t*)pInterfaceProcessorInfo)->bGpioWritten = true;
}

bool ExtAccess_GpioGetWritten(void* pInterfaceProcessorInfo)
{
    ExtAccess_PeripheralInterface_Gpio_Info_t* pExtAccess_PeripheralInterface_Gpio_Info =
        (ExtAccess_PeripheralInterface_Gpio_Info_t*)pInterfaceProcessorInfo;

	uint32_t interruptStatus = Platform_DisableInterrupts();
	bool btemp = pExtAccess_PeripheralInterface_Gpio_Info->bGpioWritten;
	pExtAccess_PeripheralInterface_Gpio_Info->bGpioWritten = false;
	Platform_EnableInterrupts(interruptStatus);
	return btemp;
}
