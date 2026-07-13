/* 
 * HidHandler_AdaptiveTouchMode.h
 *
 * Copyright (c) 2025 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER__ADAPTIVETOUCHMODE_H__
/** @cond GUARD_MACRO */
#define HID_HANDLER__ADAPTIVETOUCHMODE_H__    /**< Guard macro */
/** @endcond */

#include "Hid.h"
#include "HidReports.h"
#include "HapticService.h"

#define HID_REPORTS_ADAPTIVE_TOUCH_MODE \
        0x06, 0x02, 0xFF,                          /* Usage Page (Vendor Defined 0xFF00) */ \
        0x09, 0x01,                                /* Usage (0x01)                       */ \
        0xA1, 0x01,                                /* Collection (Application)           */ \
        0x85, HID_Rep_ID_AdaptiveTouchMode,        /*   Report ID (25)                   */ \
        0x15, 0x00,                                /*   Logical Minimum (0)              */ \
        0x26, 0xFF, 0x00,                          /*   Logical Maximum (255)            */ \
        0x75, 0x08,                                /*   Report Size (8)                  */ \
        0x95, 0x01,                                /*   Report Count (1)                 */ \
        0x09, 0x01,                                /*   Usage (0x01)                     */ \
        0xb1, 0x02,                                /*   Feature (Data,Var,Abs)           */ \
        0xC0                                       /* End Collection                     */

extern const HidHandler_IdHandlerPair_t HidHandler_AdaptiveTouchMode_FeatureReport;


void ApplyAdaptiveTouchMode(Contacts_t *contactData);

#endif //HID_HANDLER__ADAPTIVETOUCHMODE_H__

#ifdef __cplusplus
}
#endif
