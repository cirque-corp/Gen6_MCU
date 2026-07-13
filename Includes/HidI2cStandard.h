/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __I2C_HID_STANDARD_H__
/** @cond GUARD_MACRO */
#define __I2C_HID_STANDARD_H__ /**< Guard macro */
/** @endcond */


#include <stdint.h>
#include "Utils.h"

/**********************************************/
/*                 Enumerations               */
/**********************************************/

// Request types are the same as what we've chosen as
// our HID standard. (Hid_RequestType_t)

/**********************************************/
/*                 Structures                 */
/**********************************************/

#pragma pack(1)
/** Format of the I2C HID descriptor data.
 *  Structure must be transmitted in Little Endian format
 */
typedef struct {
    uint16_t    wHIDDescLength;     /**< The length, in unsigned bytes, of the complete HID descriptor */
    uint16_t    bcdVersion;         /**< The version number, in BCD format. Should default to 0x0100 */
    uint16_t    wReportDescLength;  /**< The length of the Report descriptor */
    uint16_t    wReportDescRegister;/**< The register index containing the Report descriptor */
    uint16_t    wInputRegister;     /**< This field identifies the register number to read the input report */
    uint16_t    wMaxInputLength;    /**< length of the largest Input Report to be read from the Input Register */
    uint16_t    wOutputRegister;    /**< This field identifies the register number to send the output report. */
    uint16_t    wMaxOutputLength;   /**< The largest output Report to be send to the Output Register. */
    uint16_t    wCommandRegister;   /**< This field identifies the register number to send command requests. */
    uint16_t    wDataRegister;      /**< This field identifies the register number to exchange data with the Command Request. */
    uint16_t    wVendorID;          /**< Manufacturer's Vendor ID */
    uint16_t    wProductID;         /**< Device's unique model / Product ID */
    uint16_t    wVersionID;         /**< Device's version ID */
    uint8_t     RESERVED[4];        /**< Must be set to zero */
} HidI2cDescriptor_t;
#pragma pack()
CHECK_STRUCT_SIZE(HidI2cDescriptor_t, 0x1E);    /**< Verify size of structure */

#endif //__I2C_HID_STANDARD_H__


#ifdef __cplusplus
}
#endif
