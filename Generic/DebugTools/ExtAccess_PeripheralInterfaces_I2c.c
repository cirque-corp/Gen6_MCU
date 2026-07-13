#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "PlatformFunctions.h"
#include "Utils.h"
#include "MemoryAccess.h"
#include "I2cLib.h"
#include "CRQ_HostDataReadyApi_Gpio.h"
#include "ExtAccess_PeripheralInterfaces_I2c.h"

static void UpdateDiagnosticInfo(PeripheralInterface_I2c_Diagnostic_t* pDiagnostic)
{
#if (AFE_OLYMPUS_VER >= 100) && (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
	pDiagnostic->resetCount = I2c_GetResetCount();
#else
	(void)pDiagnostic;
#endif
}

static void UpdateDataReady(PeripheralInterface_I2c_DataReady_t* pDataReady)
{
	pDataReady->dataReady = (uint8_t)Cirque_HostDataReadyApi->IsSet();
}

bool ExtAccess_PeripheralInterface_I2cProcess(void* pInterfaceProcessorInfo,
                                               uint32_t region,
                                               ExtAccess_PeripheralRegionInfo_t* pRegionInfo)
{
	ExtAccess_PeripheralInterface_I2c_Info_t* pExtAccess_PeripheralInterface_I2c_Info =
        (ExtAccess_PeripheralInterface_I2c_Info_t*)pInterfaceProcessorInfo;

    bool retval = true;

    switch (region)
	{
		case ExtAccess_I2c_DiagnosticData:
		{
			UpdateDiagnosticInfo((PeripheralInterface_I2c_Diagnostic_t*)(pExtAccess_PeripheralInterface_I2c_Info->DiagnosticDataRegionInfo.pRegionAddressBase));
			*pRegionInfo = pExtAccess_PeripheralInterface_I2c_Info->DiagnosticDataRegionInfo;
			break;
		}
		case ExtAccess_I2c_DataReadyState:
		{
			UpdateDataReady((PeripheralInterface_I2c_DataReady_t*) (pExtAccess_PeripheralInterface_I2c_Info->DiagnosticDataRegionInfo.pRegionAddressBase));
			*pRegionInfo = pExtAccess_PeripheralInterface_I2c_Info->DiagnosticDataRegionInfo;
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

void ExtAccess_I2cSetWritten(void* pInterfaceProcessorInfo)
{
    ((ExtAccess_PeripheralInterface_I2c_Info_t*)pInterfaceProcessorInfo)->bI2cWritten = true;
}

bool ExtAccess_I2cGetWritten(void* pInterfaceProcessorInfo)
{
	ExtAccess_PeripheralInterface_I2c_Info_t* pExtAccess_PeripheralInterface_I2c_Info =
        (ExtAccess_PeripheralInterface_I2c_Info_t*)pInterfaceProcessorInfo;

	uint32_t interruptStatus = Platform_DisableInterrupts();
	bool btemp = pExtAccess_PeripheralInterface_I2c_Info->bI2cWritten;
	pExtAccess_PeripheralInterface_I2c_Info->bI2cWritten = false;
	Platform_EnableInterrupts(interruptStatus);
	return btemp;
}
