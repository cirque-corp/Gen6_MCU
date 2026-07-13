/** @file */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_DEBUG_DATA_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_DEBUG_DATA_H__ /**< Guard macro */
/** @endcond */

#include "HidHandler_ExtendedAccess.h"

    

/** A 4-bit enum to be used as the second-most significant 4-bits
 *  of an extended address to the Debug Data address.
 */
typedef enum {
    ExtAccess_DebugData_Info = 0,       /**< Read information about debug regions */
    ExtAccess_DebugData_Flash = 1,      /**< Read-only of flash memory space */
    ExtAccess_DebugData_RAM = 2,        /**< Read-write of RAM memory space */
	ExtAccess_DebugData_SFR = 3,		/**< Read-write of SFR memory space */
    ExtAccess_DebugData_SFR2 = 4,		/**< Read-write of SFR2 memory space */

	ExtAccess_DebugData_AFE_SFR = 5,	/**< Read-write of AFE memory space */
	ExtAccess_DebugData_RNG_TEST = 6,	/**< Write to set random seed, read to get random stream */

    ExtAccess_DebugData_Max,            /**< Maximum value */
    ExtAccess_DebugData_Reserved = 0xF  /**< Reserved value */
} ExtAccess_DebugDataRegion_t;
/** Left-shift amount for Debug Data region */
#define EXT_ACCESS_DEBUG_DATA_REGION_ADDR_SHIFT (24)
/** Helper macro to turn @ref ExtAccess_DebugDataRegion_t into a base address */
#define EXT_ACCESS_DEBUG_DATA_REGION_TO_ADDR(x) (((x << EXT_ACCESS_DEBUG_DATA_REGION_ADDR_SHIFT) & 0x0F000000u) | EXT_ACCESS_TOP_LEVEL_TO_ADDR(ExtAccess_Debug))
/** Helper macro to retrieve the data region value from an address */
#define EXT_ACCESS_DEBUG_DATA_REGION_FROM_ADDR(x) ((ExtAccess_DebugDataRegion_t)((x >> EXT_ACCESS_DEBUG_DATA_REGION_ADDR_SHIFT) & 0xF))


/** Formatted data retreived from the Info region */
typedef struct {
    uint32_t    flashMemoryBaseOffset;  /**< Offset value applied to all addresses coming into the Flash region */
    uint32_t    ramMemoryBaseOffset;    /**< Offset value applied to all addresses coming into the RAM region */
	uint32_t	sfrMemoryBaseOffset;	/**< Offset value applied to all addresses coming into the SFR region */
    uint32_t	sfr2MemoryBaseOffset;	/**< Offset value applied to all addresses coming into the SFR2 region */
} ExtAccess_DebugData_Info_t;

    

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
osStatus ExtAccess_DebugData(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );



#endif // __EXT_ACCESS_DEBUG_DATA_H__

#ifdef __cplusplus
}
#endif
