/** @file */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_MEAS_INTERFACES_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_MEAS_INTERFACES_H__ /**< Guard macro */
/** @endcond */

#include "HidHandler_ExtendedAccess.h"

/**
 * @enum ExtAccess_MeasInterface_t
 *
 * @brief Values that represent Extended access meas interfaces
 */
typedef enum
{
    ExtAccess_MeasInterfaces_AnyMeas = 0,       /**< Read-write of AnyMeas memory space */
	ExtAccess_MeasInterfaces_CustomMeas = 1,    /**< Read-write of CustomMeas memory space */
	ExtAccess_MeasInterfaces_SpiderMeas = 2,	/**< Read-write of SpiderMeas memory space */

	ExtAccess_MeasInterfaces_Max,				/**< Maximum value */
    ExtAccess_MeasInterfaces_Reserved = 0xF		/**< Reserved value */

} ExtAccess_MeasInterface_t;

/**
 * ExtAccess_MeasRegionInfo_t
 *
 * @brief An extent access meas region information t.
 */
typedef struct ExtAccess_MeasRegionInfo_t
{
	uint8_t* pRegionAddressBase;	/**< The region address base */
	uint32_t regionSize;			/**< Size of the region */
	uint32_t elementSize;			/**< Size of an element within the region */

} ExtAccess_MeasRegionInfo_t;

/** Left-shift amount for Meas Interfaces region */
#define EXT_ACCESS_MEAS_INTERFACE_ADDR_SHIFT (24)

/**
 * @typedef bool (*MeasInterfaceProcessor)(void* pInterfaceProcessorInfo, uint32_t region, ExtAccess_MeasRegionInfo_t* pRegionInfo)
 *
 * @brief Defines an alias representing information describing the region
 */
typedef bool (*MeasInterfaceProcessor)(void* pInterfaceProcessorInfo,
									   uint32_t region,
									   ExtAccess_MeasRegionInfo_t* pRegionInfo);

/**
 * @typedef void (*MeasInterfaceSetWritten)(void* pInterfaceProcessorInfo)
 *
 * @brief Defines an alias representing information describing the interface processor
 */
typedef void (*MeasInterfaceSetWritten)(void* pInterfaceProcessorInfo);

/**
 * @typedef bool (*MeasInterfaceGetWritten)(void* pInterfaceProcessorInfo)
 *
 * @brief Defines an alias representing information describing the interface processor
 */
typedef bool (*MeasInterfaceGetWritten)(void* pInterfaceProcessorInfo);

/**
 * ExtAccess_MeasInterface_ProcessInfo_t
 *
 * @brief An extent access meas interface process information t.
 */
typedef struct ExtAccess_MeasInterface_ProcessInfo_t
{
	ExtAccess_MeasInterface_t InterfaceType;		/**< Type of the interface */
	MeasInterfaceProcessor InterfaceProcessor;		/**< The interface processor */
	void* pInterfaceProcessorInfo;					/**< Information describing the interface processor */
	MeasInterfaceSetWritten InterfaceSetWritten;	/**< The interface set written function pointer */
	MeasInterfaceGetWritten InterfaceGetWritten;	/**< The interface get written function pointer */

} ExtAccess_MeasInterface_ProcessInfo_t;

//---------------------------------------------------------------------------------------

/** This handler function will be called to handle top level Extended Address calls
 *  as received from the Host. (eg Input, Output, and Feature reports)
 * 
 *  This must properly handle all Hid_RequestType_t values. If one type is not
 *  applicable, return an error without altering data or size.
 *
 *  @param sensor A pointer to the sensor object associated with this HID instance
 *  @param requestType The Request type
 *  @param data Data of the transaction
 *  @param size A pointer to the size of data
 *  @param responseData A buffer to put response data into and the length of the
 *      response buffer. On return the length of valid data.
 */
osStatus ExtAccess_MeasInterfaces(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );

#endif // __EXT_ACCESS_MEAS_INTERFACES_H__

#ifdef __cplusplus
}
#endif
