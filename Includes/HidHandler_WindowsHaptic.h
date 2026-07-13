/* 
 * HidHandler_WindowsHaptic.h
 *
 * Copyright (c) 2022 Cirque Corp. Restrictions apply.
 * See: www.cirque.com/sw-license
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER_WINDOWSHAPTIC_H_
/** @cond GUARD_MACRO */
#define HID_HANDLER_WINDOWSHAPTIC_H_    /**< Guard macro */
/** @endcond */

#include "Hid.h"
#include "HidReports.h"
#include "HapticService.h"

//Taken from https://docs.microsoft.com/en-us/windows-hardware/design/component-guidelines/windows-precision-touchpad-sample-report-descriptors#sample-report-descriptor-excerpt---haptic-intensity-feature-report
/** Guard statement for including the haptic intensity in the report descriptor*/
#define HID_REPORTS_WINDOWS_HAPTIC_INTENSITY \
        0x05, 0x0E,                       /*   Usage Page (Haptics)              */ \
        0x09, 0x01,                       /*   Usage (Simple Haptics Controller) */ \
        0xA1, 0x02,                       /*   Collection (Logical)              */ \
        0x85, HID_Rep_ID_WindowsHaptic,   /*     Report ID (19)                  */ \
        0x09, 0x23,                       /*     Usage (Intensity)               */ \
        0x15, 0x00,                       /*     Logical Minimum (0)             */ \
        0x25, 0x64,                       /*     Logical Maximum (100)           */ \
        0x75, 0x08,                       /*     Report Size (8)                 */ \
        0x95, 0x01,                       /*     Report Count (1)                */ \
        0xB1, 0x02,                       /*     Feature (Data,Var,Abs)          */ \
        0xC0,                             /*   End Collection ()                 */

typedef void(*HIDGetFeatureHandler)(CRQ_HidData_t *hidData);
typedef void(*HIDSetFeatureHandler)(uint8_t *data, uint16_t length);

extern const HidHandler_IdHandlerPair_t HidHandler_WindowsHaptic_FeatureReport;

void WindowsHaptic_RegisterCallbacks(
		HIDGetFeatureHandler get,
		HIDSetFeatureHandler set);

#endif //HID_HANDLER_WINDOWSHAPTIC_H_

#ifdef __cplusplus
}
#endif
