/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef _HIDHANDLER_SHA256_H_
/** @cond GUARD_MACRO */
#define _HIDHANDLER_SHA256_H_ /**< Guard macro */
/** @endcond */

#include "Hid.h"

#define HIDHANDLER_SHA256_HASH_BYTESIZE                32   /**< Size of Sha256 hash */
#define HIDHANDLER_SHA256_SETREPORTDATA_BYTESIZE_MAX   32   /**< Size of hash salt value */

/** Command value to indicate what is to be hashed */
typedef enum
{
    SHA256_TargetData               = 0x00, /**< Hash SetReport data. */
    SHA256_TargetBootLoader         = 0x01, /**< Hash bootloader region (configurable), HMAC if SetReport data salt. */
    SHA256_TargetFirmware           = 0x02, /**< Hash firmware region (configurable), HMAC if SetReport data salt. */
    SHA256_TargetBootLoaderFirmware = 0x03, /**< Hash bootloader + firmware regions, HMAC if SetReport data salt. */
    SHA256_TargetAddressByteSize    = 0x04, /**< Hash address (4 bytes) & byte size (4 bytes) specified in the SetReport data. */
} HIDHandler_SHA256Target;

/** Status values */
typedef enum
{
    SHA256_StatusIdle  = 0,
    SHA256_StatusBusy  = 1,
    SHA256_StatusDone  = 2,
    SHA256_StatusError = 3
} HidHandler_Sha256Status_t;


#pragma pack(1)
/** HID SetReport structure for Sha256 */
typedef struct
{
    uint8_t target;     /**< Target data to be hashed. Must be one of the @ref HIDHandler_SHA256Target values */

    union
    {
        struct
        {
            uint32_t address;   /**< Project-specific memory space address to start hash */
            uint32_t byteSize;  /**< Length of data to hash, starting at address */
        };
        uint8_t data[HIDHANDLER_SHA256_SETREPORTDATA_BYTESIZE_MAX]; /**< Data buffer to provide optional hash salt value */
    };
} HIDHandler_SHA256SetReportData_t;

/** HID GetReport structure for Sha256 */
typedef struct HIDHandler_SHA256GetReportData_s
{
    const uint8_t byteSize;     /**< little endian (I2C spec) */
    const uint8_t byteSize_MSB; /**< most significant byte, always zero for SHA256 HID Handler */
    const uint8_t id;           /**< Must be @ref Hid_ReportId_t HID_Rep_ID_SHA256 */
    uint8_t status;             /**< Current status. Of type @ref HidHandler_Sha256Status_t */
    uint8_t hash[HIDHANDLER_SHA256_HASH_BYTESIZE];  /**< Hash result */
} HIDHandler_SHA256GetReportData_t;

#pragma pack( )

/** Initialize the Sha256 HID report handler */
void HIDHandler_SHA256Init(void);
/** Process Sha256 data if needed. Must be called periodically */
void HIDHandler_SHA256Run(void);

/** Library-provided HID report handler for Sha256 feature */
extern const HidHandler_IdHandlerPair_t HidHandler_Sha256;

#endif //_HIDHANDLER_SHA256_H_


#ifdef __cplusplus
}
#endif
