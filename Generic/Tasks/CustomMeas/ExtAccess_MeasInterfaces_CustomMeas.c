#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "PlatformFunctions.h"
#include "Utils.h"
#include "MemoryAccess.h"
#include "ExtAccess_MeasInterfaces_CustomMeas.h"

bool ExtAccess_MeasInterface_CustomMeasProcess(void* pInterfaceProcessorInfo, 
                                               uint32_t region, 
                                               ExtAccess_MeasRegionInfo_t* pRegionInfo)
{
    ExtAccess_MeasInterface_CustomMeas_Info_t* pExtAccess_MeasInterface_CustomMeas_Info = 
        (ExtAccess_MeasInterface_CustomMeas_Info_t*)pInterfaceProcessorInfo;

    bool retval = true;

    switch (region)
    {
        case ExtAccess_CustomMeas_GlobalData:
        {
            *pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->globalDataRegionInfo;
            break;
        }
        case ExtAccess_CustomMeas_MeasInfoData:
        {
            *pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->measInfoDataRegionInfo;
            break;
        }
        case ExtAccess_CustomMeas_GroupInfoData:
        {
            *pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->groupInfoDataRegionInfo;
            break;
        }
        case ExtAccess_CustomMeas_ResultData:
        {
            *pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->resultDataRegionInfo;
            break;
        }
        case ExtAccess_CustomMeas_CalibrationData:
        {
            *pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->calibrationDataRegionInfo;
            break;
        }
        case ExtAccess_CustomMeas_NoiseInfoData:
		{
			*pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->noiseInfoDataRegionInfo;
			break;
		}
        case ExtAccess_CustomMeas_TransientSuppressionInfoData:
		{
			*pRegionInfo = pExtAccess_MeasInterface_CustomMeas_Info->transientSuppressionInfoDataRegionInfo;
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

void ExtAccess_CustomMeasSetWritten(void* pInterfaceProcessorInfo)
{
    ((ExtAccess_MeasInterface_CustomMeas_Info_t*)pInterfaceProcessorInfo)->bCustomMeasWritten = true;
}

bool ExtAccess_CustomMeasGetWritten(void* pInterfaceProcessorInfo)
{
    ExtAccess_MeasInterface_CustomMeas_Info_t* pExtAccess_MeasInterface_CustomMeas_Info = 
        (ExtAccess_MeasInterface_CustomMeas_Info_t*)pInterfaceProcessorInfo;

	uint32_t interruptStatus = Platform_DisableInterrupts();
	bool btemp = pExtAccess_MeasInterface_CustomMeas_Info->bCustomMeasWritten;
	pExtAccess_MeasInterface_CustomMeas_Info->bCustomMeasWritten = false;
	Platform_EnableInterrupts(interruptStatus);
	return btemp;
}
