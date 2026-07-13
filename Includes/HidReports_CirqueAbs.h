/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_REPORTS_CIRQUE_ABS_H__
/** @cond GUARD_MACRO */
#define __HID_REPORTS_CIRQUE_ABS_H__ /**< Guard macro */
/** @endcond */

#include "HidReports.h"
#include "Config_HidReports_CirqueAbs.h"

/** Report descriptor for Cirque Absolute data */
#define HID_REPORTS_DESCRIPTOR_CIRQUE_ABS        \
    0x06, 0x00, 0xff,              /*  USAGE_PAGE (Vendor Defined) */           \
    0x09, 0x01,                    /*  USAGE (IO device) */                     \
    0xa1, 0x01,                    /*  COLLECTION (Application) */              \
    0x85, HID_Rep_ID_AbsoluteMode, /*    REPORT_ID (HID_Rep_ID_AbsoluteMode) */ \
    0x19, 0x01,                    /*    USAGE_MINIMUM */                       \
    0x29, 0x08,                    /*    USAGE_MAXIMUM */                       \
    0x15, 0x80,                    /*    LOGICAL_MINIMUM (-128) */              \
    0x25, 0x7f,                    /*    LOGICAL_MAXIMUM (127) */               \
    0x75, 0x08,                    /*    REPORT_SIZE (8) */                     \
    0x95, 0x32,                    /*    REPORT_COUNT (50) */                   \
    0x81, 0x02,                    /*    INPUT (data,Var,Abs) */                \
    0xc0                           /*  END_COLLECTION */

/** HID report formatter for Cirque Absolute data */
extern const Hid_InputFormatter_t   HidReports_CirqueAbs;

/** Internal context structure for the Cirque ABS report handler */
typedef struct CirqueAbsReport_Ctx_t
{
    uint8_t lastReportWasValid;                     /**< Boolean to prevent continually sending empty packets */
    Config_HidReports_CirqueAbs_RW_t*   configRW;   /**< Pointer to config RW data */
} CirqueAbsReport_Ctx_t;

#endif //__HID_REPORTS_CIRQUE_ABS_H__


#ifdef __cplusplus
}
#endif
