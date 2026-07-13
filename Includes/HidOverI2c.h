/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_OVER_I2C_H__
/** @cond GUARD_MACRO */
#define __HID_OVER_I2C_H__ /**< Guard macro */
/** @endcond */

#include "Hid.h"
#include <stdbool.h>

#if !defined(HID_I2C__EXT_READ_WRITE)
    /** Default value for EXT Read/write command */
#define HID_I2C__EXT_READ_WRITE 1
#endif

#if !defined(HID_I2C__EXT_READ_WRITE_RAW)
    /** Default value for EXT Read/write RAW command */
#define HID_I2C__EXT_READ_WRITE_RAW 1
#endif


/** An enumeration containing the register addresses that can be used
 *  in the HID over I2C protocol. These are not part of the standard
 *  but are the convention chosen for our code. */
enum HidOverI2cRegisters
{
    //HID_ADDR_DESCRIPTOR                 = 0x0001, // made into CFG variable
    HID_ADDR_REPORT_DESCRIPTOR_REGISTER = 0x0002,
    HID_ADDR_INPUT_REGISTER = 0x0003,
    HID_ADDR_OUTPUT_REGISTER = 0x0004,
    HID_ADDR_COMMAND_REGISTER = 0x0005,
    HID_ADDR_DATA_REGISTER = 0x0006,
#if (HID_I2C__EXT_READ_WRITE == 1)
    HID_ADDR_EXT_WRITE_REGISTER = 0x0900,
    HID_ADDR_EXT_READ_REGISTER = 0x0901,
#endif
#if (HID_I2C__EXT_READ_WRITE_RAW == 1)
    HID_ADDR_EXT_WRITE_RAW_REGISTER = 0x0902,
    HID_ADDR_EXT_READ_RAW_REGISTER = 0x0903,
#endif
};

/** Library-provided set of HID functions communicated over I2C */
extern const CRQ_HidHwFunctions_t Cirque_HidHw_I2c;

/** Set the reset response flag after initialization
 *  @param handle An initialized I2C HW handle
 *  @param suppress If set to true, then no reset response will be sent. Set to false, a response will be sent.
 */
void HidOverI2c_SuppressResetResponse(CRQ_HidHw_t handle, bool suppress);

#endif //__HID_OVER_I2C_H__

#ifdef __cplusplus
}
#endif

