
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_MEAS_INTERFACES_CUSTOMMEAS_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_MEAS_INTERFACES_CUSTOMMEAS_H__ /**< Guard macro */
/** @endcond */

#include "ExtAccess_MeasInterfaces.h"

/**
 * @enum ExtAccess_CustomMeas_Regions
 *
 * @brief Values that represent Extent access Custom meas regions
 */
typedef enum
{
	ExtAccess_CustomMeas_GlobalData = 0,		/**< the extended access Custom meas global data id*/
	ExtAccess_CustomMeas_MeasInfoData = 1,		/**< the extended access Custom meas meas info data id */
	ExtAccess_CustomMeas_GroupInfoData = 2,		/**< the extended access Custom meas group info data id */
	ExtAccess_CustomMeas_ResultData = 3,		/**< the extended access Custom meas result data id */
	ExtAccess_CustomMeas_CalibrationData = 4,	/**< the extended access Custom meas calibration data id */
	ExtAccess_CustomMeas_NoiseInfoData = 5,		/**< the extended access Custom meas noise info data id */
	ExtAccess_CustomMeas_TransientSuppressionInfoData = 6,	/**< the extended access Custom meas transient suppression info data id */

} ExtAccess_CustomMeas_Regions;

/**
 * @struct ExtAccess_MeasInterface_CustomMeas_Info_t
 *
 * @brief An extended access meas interface Custom meas information t.
 */
typedef struct
{
	ExtAccess_MeasRegionInfo_t globalDataRegionInfo;		/**< base address of the CustomMeas Global Data */
	ExtAccess_MeasRegionInfo_t measInfoDataRegionInfo;		/**< base address of the CustomMeas MeasInfo Data */
	ExtAccess_MeasRegionInfo_t groupInfoDataRegionInfo;		/**< base address of the CustomMeas GroupInfo Data */
	ExtAccess_MeasRegionInfo_t resultDataRegionInfo;		/**< base address of the CustomMeas Result Data */
	ExtAccess_MeasRegionInfo_t calibrationDataRegionInfo;	/**< base address of the CustomMeas Calibration Data */
	ExtAccess_MeasRegionInfo_t noiseInfoDataRegionInfo;		/**< base address of the CustomMeas NoiseInfo Data */
	ExtAccess_MeasRegionInfo_t transientSuppressionInfoDataRegionInfo;	/**< base address of the CustomMeas Transient Suppression Data */
    bool bCustomMeasWritten;							    /**< boolean indicating if CustomMeas interface has been written */

} ExtAccess_MeasInterface_CustomMeas_Info_t;

/**
 * @fn bool ExtAccess_MeasInterface_CustomMeasProcess(void* pInterfaceProcessorInfo, uint32_t region, ExtAccess_MeasRegionInfo_t* pRegionInfo);
 *
 * @brief Extent access meas interface custom meas process
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 * @param 		   region				   The region.
 * @param [in,out] pRegionInfo			   If non-null, information describing the region.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccess_MeasInterface_CustomMeasProcess(void* pInterfaceProcessorInfo, 
                                               uint32_t region, 
                                               ExtAccess_MeasRegionInfo_t* pRegionInfo);

/**
 * @fn void ExtAccess_CustomMeasSetWritten(void* pInterfaceProcessorInfo);
 *
 * @brief Extent access custom meas set written
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 */
void ExtAccess_CustomMeasSetWritten(void* pInterfaceProcessorInfo);

/**
 * @fn bool ExtAccess_CustomMeasGetWritten(void* pInterfaceProcessorInfo);
 *
 * @brief Extent access custom meas get written
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccess_CustomMeasGetWritten(void* pInterfaceProcessorInfo);

#endif // __EXT_ACCESS_MEAS_INTERFACES_CUSTOMMEAS_H__

#ifdef __cplusplus
}
#endif
