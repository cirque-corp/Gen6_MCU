/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_REPORTS_H__
/** @cond GUARD_MACRO */
#define __HID_REPORTS_H__ /**< Guard macro */
/** @endcond */

#include "Hid.h"

/** The standard layout of a HID report */
typedef struct
{
    uint16_t length_LittleEndian;   /**< Total length of report. Bytes must be transmitted in little endian order */
    uint8_t  id;                    /**< Report ID */
    uint8_t  data[];                /**< Report data */

} Hid_Report_t;


/** Macro to stitch HID Report descriptors together without using braces */
#define CONCATENATE_HID_REPORTS_NO_BRACES(...) __VA_ARGS__

/** Macro to stitch HID Report descriptors together if multiple reports are available */
#define CONCATENATE_HID_REPORTS(...) {__VA_ARGS__}

/** Standard return value from  when no report is to be generated */
#define HID_NO_REPORT_RETURN_VALUE osErrorValue

#endif //__HID_REPORTS_H__


#ifdef __cplusplus
}
#endif
