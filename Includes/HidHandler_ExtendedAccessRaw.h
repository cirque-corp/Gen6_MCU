/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER__EXTENDED_ACCESS_RAW__LEGACY_H__
/** @cond GUARD_MACRO */
#define HID_HANDLER__EXTENDED_ACCESS_RAW__LEGACY_H__    /**< Guard macro */
/** @endcond */

#include "Hid.h"

/** Library-provided HID report handler for Extended Access Raw feature */
extern const HidHandler_IdHandlerPair_t HidHandler_ExtendedAccessRaw;

/** Process a Get report request using one of the
 *  extended access top level handlers. This can be called by
 *  components outside of this Hid Handler.
 *
 *  @param sensor A pointer to the active sensor object
 *  @param data A pointer for input data
 *  @param size The size of data
 *  @param response A pointer for output data
 *  @param responseLength The size of response. Acts as input and output
 */
osStatus ExtendedAccessRaw_ProcessGetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size,
    uint8_t             *response,
    uint16_t            *responseLength
    );

/** Process a Set report request using one of the
 *  extended access top level handlers. This can be called by
 *  components outside of this Hid Handler.
 *
 *  @param sensor A pointer to the active sensor object
 *  @param data A pointer for input data
 *  @param size The size of data
 */
osStatus ExtendedAccessRaw_ProcessSetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size
    );

#pragma pack(1)
/** Report header for Extended Access */
typedef struct
{
    uint32_t    address;    /**< Extended Address being accessed */
    uint16_t    length;     /**< Length of data to read or write */
} ExtAccessRawHeader_t;

/** Report for Extended Access response */
typedef struct
{
    uint16_t    length;         /**< Length, in byte, of entire report. For example: sizeof(length) + sizeof(byteArray) */
    uint8_t     byteArray[];    /**< Array of size length-sizeof(length) with response data */
} ExtAccessRawResponseHeader_t;

#pragma pack()

///** This handler function will be called to handle top level Extended Address calls
// *  as received from the Host. (eg Input, Output, and Feature reports)
// * 
// *  This must properly handle all Hid_RequestType_t values. If one type is not
// *  applicable, return an error without altering data or size.
// *
// *  @param sensor A pointer to the sensor object associated with this HID instance
// *  @param requestType The Request type
// *  @param data Data of the transaction
// *  @param size A pointer to the size of data
// *  @param response A buffer to put response data into
// *  @param responseLength The length of the response buffer. On return the length of valid data.
// */
//typedef
//osStatus (*ExtAccess_Handler_t)(
//    Sensor_t            *sensor,
//    Hid_RequestType_t   requestType,
//    uint8_t             *data,
//    uint16_t            size,
//    uint8_t             *response,
//    uint16_t            *responseLength
//    );

///** Project defined array of top-level handlers */
//extern ExtAccess_Handler_t CONST_API ExtAccessTopLevelHandlers[ExtAccess_Max];

#endif //HID_HANDLER__EXTENDED_ACCESS__LEGACY_H__


#ifdef __cplusplus
}
#endif
