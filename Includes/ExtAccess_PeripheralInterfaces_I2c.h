
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_PERIPHERAL_INTERFACES_I2C_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_PERIPHERAL_INTERFACES_I2C_H__ /**< Guard macro */
/** @endcond */

#include "ExtAccess_PeripheralInterfaces.h"

/**
 * @enum ExtAccess_I2c_Regions
 *
 * @brief Values that represent extended access I2c regions
 */
typedef enum
{
	ExtAccess_I2c_DiagnosticData = 0,			/**< the extended access I2c Diagnostic data id*/
	ExtAccess_I2c_DataReadyState = 1			/**< reports the state of the Data Ready signal*/

} ExtAccess_I2c_Regions;

/**
 * @struct ExtAccess_PeripheralInterface_I2c_Info_t
 *
 * @brief An extended access peripheral interface i2c information t.
 */
typedef struct
{
	ExtAccess_PeripheralRegionInfo_t DiagnosticDataRegionInfo;			/**< base address of the I2c Diagnostic Data */
    bool bI2cWritten;							    					/**< boolean indicating if I2c interface has been written */

} ExtAccess_PeripheralInterface_I2c_Info_t;

/**
 * @struct PeripheralInterface_I2c_Diagnostic_t
 *
 * @brief A peripheral interface i2c diagnostic information type.
 */
#pragma pack(1)
typedef struct
{
	uint16_t resetCount;   /**< Count of the number of times the i2c module is manually reset */

} PeripheralInterface_I2c_Diagnostic_t;
#pragma pack()

/**
 * @struct PeripheralInterface_I2c_DataReady_t
 *
 * @brief A peripheral interface i2c data ready type
 */
#pragma pack(1)
typedef struct
{
	uint8_t dataReady;   /**< Status of whether or not there is data ready to read */

} PeripheralInterface_I2c_DataReady_t;
#pragma pack()

/**
 * @fn bool ExtAccess_PeripheralInterface_I2cProcess(void* pInterfaceProcessorInfo, uint32_t region, ExtAccess_PeripheralRegionInfo_t* pRegionInfo);
 *
 * @brief Extent access meas interface custom meas process
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 * @param 		   region				   The region.
 * @param [in,out] pRegionInfo			   If non-null, information describing the region.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccess_PeripheralInterface_I2cProcess(void* pInterfaceProcessorInfo,
                                               uint32_t region,
                                               ExtAccess_PeripheralRegionInfo_t* pRegionInfo);

/**
 * @fn void ExtAccess_I2cSetWritten(void* pInterfaceProcessorInfo);
 *
 * @brief Extent access custom meas set written
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 */
void ExtAccess_I2cSetWritten(void* pInterfaceProcessorInfo);

/**
 * @fn bool ExtAccess_I2cGetWritten(void* pInterfaceProcessorInfo);
 *
 * @brief Extent access custom meas get written
 *
 * @param [in,out] pInterfaceProcessorInfo If non-null, information describing the interface processor.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccess_I2cGetWritten(void* pInterfaceProcessorInfo);

#endif // __EXT_ACCESS_PERIPHERAL_INTERFACES_I2c_H__

#ifdef __cplusplus
}
#endif
