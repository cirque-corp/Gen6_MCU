/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_LEGACY_ADAPTER_H__
/** @cond GUARD_MACRO */
#define __CONFIG_LEGACY_ADAPTER_H__ /**< Guard macro */
/** @endcond */

#include "HidHandler_ExtendedAccess.h"

/** The callback function to be registered with the Extended Access HID handler
 * 
 *  This must properly handle all Hid_RequestType_t values. If one type is not
 *  applicable, return an error without altering data or size.
 *
 *  @param sensor A pointer to the sensor object associated with this HID instance.
 *  @param requestType The Request type
 *  @param data Data of the transaction
 *  @param size A pointer to the size of data
 *  @param responseData A buffer to put response data into and the length of the
 *      response buffer. On return the length of valid data.
 */
osStatus Config_LegacyAdapter_ExtAccessTopLevelHandler(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );

#endif //__CONFIG_LEGACY_ADAPTER_H__

#ifdef __cplusplus
}
#endif
