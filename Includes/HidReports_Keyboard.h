/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_REPORTS_KEYBOARD_H__
/** @cond GUARD_MACRO */
#define __HID_REPORTS_KEYBOARD_H__ /**< Guard macro */
/** @endcond */

#include "HidReports.h"

/** Report descriptor for Keyboard data */
#define HID_REPORTS_DESCRIPTOR_KEYBOARD        \
    0x05, 0x01,                      /* usage page (generic desktop)                     */  \
    0x09, 0x06,                      /* usage (keyboard)                                 */  \
    0xA1, 0x01,                      /* collection (application)                         */  \
    0x85, HID_Rep_ID_Keyboard,       /* REPORT_ID (Keyboard)                             */  \
    0x05, 0x07,                      /* usage page (key codes)                           */  \
    0x19, 0xE0,                      /* usage min (224)                                  */  \
    0x29, 0xE7,                      /* usage max (231)                                  */  \
    0x15, 0x00,                      /* logical min (0)                                  */  \
    0x25, 0x01,                      /* logical max (1)                                  */  \
    0x75, 0x01,                      /* report size (1)                                  */  \
    0x95, 0x08,                      /* report count (8)                                 */  \
    0x81, 0x02,                      /* input (data, variable, absolute) [modifier byte] */  \
    0x95, 0x01,                      /* report count (1)                                 */  \
    0x75, 0x08,                      /* report size (8)                                  */  \
    0x81, 0x01,                      /* input (constant) [reserved byte]                 */  \
    0x95, 0x05,                      /* report count (5)                                 */  \
    0x75, 0x08,                      /* report size (8)                                  */  \
    0x15, 0x00,                      /* logical min (0)                                  */  \
    0x25, 0x65,                      /* logical max (101)                                */  \
    0x05, 0x07,                      /* usage page (key codes)                           */  \
    0x19, 0x00,                      /* usage min (0)                                    */  \
    0x29, 0x65,                      /* usage max (101)                                  */  \
    0x81, 0x00,                      /* input (data, array)                              */  \
    0xC0                             /* end collection                                   */

/** HID report formatter for Keyboard data */
extern const Hid_InputFormatter_t   HidReports_Keyboard;


#endif // __HID_REPORTS_KEYBOARD_H__


#ifdef __cplusplus
}
#endif
