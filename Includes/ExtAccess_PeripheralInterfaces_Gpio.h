
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_PERIPHERAL_INTERFACES_GPIO_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_PERIPHERAL_INTERFACES_GPIO_H__ /**< Guard macro */
/** @endcond */

#include "ExtAccess_PeripheralInterfaces.h"

/**
 * @enum ExtAccess_Gpio_Regions
 *
 * @brief Values that represent extended access Gpio regions
 */
typedef enum
{
	ExtAccess_Gpio_InfoData = 0,				/**< the extended access Gpio info data id*/
	ExtAccess_Gpio_MaskData = 1,				/**< the extended access Gpio mask data id */
	ExtAccess_Gpio_DataOutData = 2,				/**< the extended access Gpio data out data id */
	ExtAccess_Gpio_DataInData = 3,				/**< the extended access Gpio data in id */
	ExtAccess_Gpio_InputEnableData = 4,			/**< the extended access Gpio input enable data id */
	ExtAccess_Gpio_OutputEnableData = 5,		/**< the extended access Gpio output enable data id */
	ExtAccess_Gpio_OpenDrainData = 6,			/**< the extended access Gpio open drain data id */
	ExtAccess_Gpio_PullUpDownEnableData = 7,	/**< the extended access Gpio pull up/down data id */
	ExtAccess_Gpio_PullPolarityData = 8,		/**< the extended access Gpio pull polarity data id */

} ExtAccess_Gpio_Regions;

/**
 * @struct ExtAccess_PeripheralInterface_Gpio_Info_t
 *
 * @brief An extended access peripheral interface Gpio information t.
 */
typedef struct
{
	ExtAccess_PeripheralRegionInfo_t InfoDataRegionInfo;				/**< base address of the Gpio Info Data */
	ExtAccess_PeripheralRegionInfo_t MaskInfoDataRegionInfo;			/**< base address of the Gpio Mask Data */
	ExtAccess_PeripheralRegionInfo_t DataOutInfoDataRegionInfo;			/**< base address of the Gpio Data Out Data */
	ExtAccess_PeripheralRegionInfo_t DataInDataRegionInfo;				/**< base address of the Gpio Data In Data */
	ExtAccess_PeripheralRegionInfo_t InputEnableDataRegionInfo;			/**< base address of the Gpio Input Enable Data */
	ExtAccess_PeripheralRegionInfo_t OutputEnableDataRegionInfo;		/**< base address of the Gpio Output Enable Data */
	ExtAccess_PeripheralRegionInfo_t OpenDrainDataRegionInfo;			/**< base address of the Gpio Open Drain Data */
	ExtAccess_PeripheralRegionInfo_t PullUpDownEnableDataRegionInfo;	/**< base address of the Gpio Pull Up/Down Data */
	ExtAccess_PeripheralRegionInfo_t PullPolarityDataRegionInfo;		/**< base address of the Gpio Pull Polarity Data */
    bool bGpioWritten;							    					/**< boolean indicating if Gpio interface has been written */

} ExtAccess_PeripheralInterface_Gpio_Info_t;

/**
 * @struct PeripheralInterface_Gpio_Info_t
 *
 * @brief A peripheral interface Gpio information t.
 */
#pragma pack(1)
typedef struct
{
	uint8_t totalNumGpio;   /**< The total number gpio */
	uint8_t gpioRegsWidthInBytes;   /**< The gpio regs width in bytes */

} PeripheralInterface_Gpio_Info_t;
#pragma pack()

/**
 * @fn bool ExtAccess_PeripheralInterface_GpioProcess(void* pInterfaceProcessorInfo, uint32_t region, ExtAccess_PeripheralRegionInfo_t* pRegionInfo);
 *
 * @brief Extent access meas interface custom meas process
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 * @param 		   region				   The region.
 * @param [in,out] pRegionInfo			   If non-null, information describing the region.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccess_PeripheralInterface_GpioProcess(void* pInterfaceProcessorInfo,
                                               uint32_t region,
                                               ExtAccess_PeripheralRegionInfo_t* pRegionInfo);

/**
 * @fn void ExtAccess_GpioSetWritten(void* pInterfaceProcessorInfo);
 *
 * @brief Extent access custom meas set written
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 */
void ExtAccess_GpioSetWritten(void* pInterfaceProcessorInfo);

/**
 * @fn bool ExtAccess_GpioGetWritten(void* pInterfaceProcessorInfo);
 *
 * @brief Extent access custom meas get written
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccess_GpioGetWritten(void* pInterfaceProcessorInfo);

#endif // __EXT_ACCESS_PERIPHERAL_INTERFACES_GPIO_H__

#ifdef __cplusplus
}
#endif
