/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER__EXTENDED_ACCESS__LEGACY_H__
/** @cond GUARD_MACRO */
#define HID_HANDLER__EXTENDED_ACCESS__LEGACY_H__    /**< Guard macro */
/** @endcond */

#include "Hid.h"

/** Library-provided HID report handler for Extended Access feature */
extern const HidHandler_IdHandlerPair_t HidHandler_ExtendedAccess;

/** Process a Get report request using one of the
 *  extended access top level handlers. This can be called by
 *  components outside of this Hid Handler.
 *
 *  @param sensor A pointer to the active sensor object
 *  @param data A pointer for input data
 *  @param size The size of data
 *  @param responses A pointer for, possibly multiple, output data
 */
osStatus ExtendedAccess_ProcessGetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responses
    );

/** Process a Set report request using one of the
 *  extended access top level handlers. This can be called by
 *  components outside of this Hid Handler.
 *
 *  @param sensor A pointer to the active sensor object
 *  @param data A pointer for input data
 *  @param size The size of data
 */
osStatus ExtendedAccess_ProcessSetRequest(
    Sensor_t            *sensor,
    uint8_t             *data,
    uint16_t            size
    );

/** A 4-bit enum to be used as the most significant 4-bits
 *  of an extended address.
 */
typedef enum {
    ExtAccess_Legacy = 0,       	/**< Allow backward compatibility to the old 0xC2C0 space */
    ExtAccess_SystemInfo = 1,       /**< Read-only System Information block */
    ExtAccess_Configuration = 2,    /**< Configuration data. Both read-only and read-write */
    ExtAccess_Development = 3,      /**< Data useful during development */
    ExtAccess_Debug = 4,            /**< Data useful for debugging */
	ExtAccess_Measurement = 5,		/**< Measurement Interfaces block */
	ExtAccess_Peripheral = 6,		/**< Peripheral Interfaces block */

    ExtAccess_Max,              /**< Maximum value */
    ExtAccess_Reserved = 0xF    /**< Reserved value */
} ExtAccessTopLevel_t;
/** Left-shift amount for Extended Access top level value */
#define EXT_ACCESS_TOP_LEVEL_ADDR_SHIFT (28)
/** Helper macro to turn @ref ExtAccessTopLevel_t into a base address */
#define EXT_ACCESS_TOP_LEVEL_TO_ADDR(x) ((x << EXT_ACCESS_TOP_LEVEL_ADDR_SHIFT) & 0xF0000000u)
/** Mask value to keep just the top level base address */
#define EXT_ACCESS_TOP_LEVEL_ADDR_MASK  (EXT_ACCESS_TOP_LEVEL_TO_ADDR(0xFu))

#pragma pack(1)
/** Report header for Extended Access */
typedef struct
{
    uint32_t    address;    /**< Extended Address being accessed */
    uint16_t    length;     /**< Length of data to read or write */
} ExtAccessHeader_t;

/** Report for Extended Access response */
typedef struct
{
    uint16_t    length;         /**< Length, in byte, of entire report. For example: sizeof(length) + sizeof(byteArray) */
    uint8_t     byteArray[];    /**< Array of size length-sizeof(length) with response data */
} ExtAccessResponseHeader_t;

/** Standard header for Extended Access data structures */
typedef struct {
    uint32_t    baseAddress;        /**< Base address where the top 4-bits equate to @ref ExtAccessTopLevel_t assignments */
    union {
        uint32_t    length32;       /**< A 32-bit length of data to follow, including this header */
        struct {
            uint16_t    length16;   /**< A 16-bit length of data to follow, including this header */
            uint16_t    schema;     /**< A version number to identify the format of data following this header */
        }s;
    };
} ExtAccessStandardHeader_t;
#pragma pack()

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
typedef
osStatus (*ExtAccess_Handler_t)(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );

/** Project defined array of top-level handlers */
extern ExtAccess_Handler_t CONST_API ExtAccessTopLevelHandlers[ExtAccess_Max];

#endif //HID_HANDLER__EXTENDED_ACCESS__LEGACY_H__


#ifdef __cplusplus
}
#endif
