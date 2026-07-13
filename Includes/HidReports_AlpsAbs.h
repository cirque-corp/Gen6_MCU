/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_REPORTS_ALPS_ABS_H__
/** @cond GUARD_MACRO */
#define __HID_REPORTS_ALPS_ABS_H__ /**< Guard macro */
/** @endcond */

#include "HidReports.h"

/** Report descriptor for Alps Absolute data */
#define HID_REPORTS_DESCRIPTOR_ALPS_ABS        \
0x06, 0x01, 0xff,               	/* USAGE_PAGE (Vendor Defined Page 1)           */ \
0x09, 0x01,                     	/* USAGE (Vendor Usage 0x01)                    */ \
0xa1, 0x01,                     	/* COLLECTION (Application)                     */ \
                                	/* ------------------------------  ID:9 XYZ     */ \
    0x85, HID_Rep_ID_AbsoluteMode,	/*   REPORT_ID (Vendor_Abs)                     */ \
    0x09, 0x01,                 	/*   USAGE (Vendor Usage 1)                     */ \
    0x15, 0x00,                 	/*   LOGICAL_MINIMUM (0)                        */ \
    0x26, 0xff, 0x00,           	/*   LOGICAL_MAXIMUM (255)                      */ \
    0x75, 0x08,                 	/*   REPORT_SIZE (8)                            */ \
    0x95, 27,                   	/*   REPORT_COUNT (27)                          */ \
    0x81, 0x02,                 	/*   INPUT (data,Var,Abs)                       */ \
0xc0                            	/* END_COLLECTION                               */ 

/** HID report formatter for Alps Absolute data */
extern const Hid_InputFormatter_t   HidReports_AlpsAbs;


#endif //__HID_REPORTS_ALPS_ABS_H__


#ifdef __cplusplus
}
#endif
