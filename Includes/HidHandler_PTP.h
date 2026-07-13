/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER__PTP_H__
/** @cond GUARD_MACRO */
#define HID_HANDLER__PTP_H__    /**< Guard macro */
/** @endcond */

#include "Hid.h"
#include "HidReports.h"

#if (HAPTIC_FEATURE == 1)
#include "HidHandler_WindowsHaptic.h"
#else
/** Guard statement for including the haptic intensity in the report descriptor*/
#define HID_REPORTS_WINDOWS_HAPTIC_INTENSITY
#endif

#if !defined(PTP_INPUT_REPORT__CONTACTS_PER_REPORT)
/** Default report configuration of 1 contact per report.
 *  To change, define this differently in project symbols */
#define PTP_INPUT_REPORT__CONTACTS_PER_REPORT (1)
#endif

#if (HAPTIC_PTP_DISPLAY_PTP_FORCE == 1)
#define PTP_INPUT_REPORT_SIZE (2 + 1 + ( PTP_INPUT_REPORT__CONTACTS_PER_REPORT * (1 + 2 + 2 + 2)) + 2 + 1 + 1) /**< PTP Input Report size. Length(2), ReportID, 3*(Tip/Confidence/ContactID, X(2), Y(2), Force(2)), scan time(2), Contact count, button */
#else
#define PTP_INPUT_REPORT_SIZE (2 + 1 + ( PTP_INPUT_REPORT__CONTACTS_PER_REPORT * (1 + 2 + 2)) + 2 + 1 + 1) /**< PTP Input Report size. Length(2), ReportID, 3*(Tip/Confidence/ContactID, X(2), Y(2)), scan time(2), Contact count, button */
#endif

/** Macro containing report descriptor information for the button configuration
*   of a PTP DiscretePad. Used in the macro @ref HID_REPORTS_PTP as the 
*   PadButtonInfo parameter.
*/
#define HID_REPORTS_DISCRETE_PAD_BUTTONS \
        0x05, 0x09,                         /* USAGE_PAGE (Button)                            */ \
        0x25, 0x01,                         /* LOGICAL_MAXIMUM (1)                            */ \
        0x75, 0x01,                         /* REPORT_SIZE (1)                                */ \
        0x95, 0x01,                         /* REPORT_COUNT (1)                               */ \
        0x81, 0x03,                         /* INPUT (Cnst,Var,Abs)                           */ \
        0x09, 0x02,                         /* USAGE_(Button 2)                               */ \
        0x09, 0x03,                         /* USAGE_(Button 3)                               */ \
        0x95, 0x02,                         /* REPORT_COUNT (2)                               */ \
        0x81, 0x02,                         /* INPUT (Data,Var,Abs)                           */ \
        0x95, 0x05,                         /* REPORT_COUNT (5)                               */ \
        0x81, 0x03                          /* INPUT (Cnst,Var,Abs)                           */ \

/** Macro containing report descriptor information for the button configuration
*   of a PTP Click or Pressure Pad. Used in the macro @ref HID_REPORTS_PTP as the
*   PadButtonInfo parameter.
*/
#define HID_REPORTS_CLICK_OR_PRESSURE_PAD_BUTTONS \
        0x05, 0x09,                         /* USAGE_PAGE (Button)                            */ \
        0x09, 0x01,                         /* USAGE_(Button 1)                               */ \
        0x25, 0x01,                         /* LOGICAL_MAXIMUM (1)                            */ \
        0x75, 0x01,                         /* REPORT_SIZE (1)                                */ \
        0x95, 0x01,                         /* REPORT_COUNT (1)                               */ \
        0x81, 0x02,                         /* INPUT (Data,Var,Abs)                           */ \
        0x95, 0x07,                         /* REPORT_COUNT (7)                               */ \
        0x81, 0x03                          /* INPUT (Cnst,Var,Abs)                           */ \

#if (HAPTIC_PTP_DISPLAY_PTP_FORCE == 1)
/** Helper macro for a single finger logical collection */
#define HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y) \
		0x05, 0x0d,                         /* USAGE_PAGE (Digitizers)                        */ \
        0x09, 0x22,                         /* USAGE (Finger)                                 */ \
        0xa1, 0x02,                         /* COLLECTION (Logical)                           */ \
            0x15, 0x00,                     /* LOGICAL_MINIMUM (0)                            */ \
            0x25, 0x01,                     /* LOGICAL_MAXIMUM (1)                            */ \
            0x09, 0x47,                     /* USAGE (Confidence)                             */ \
            0x09, 0x42,                     /* USAGE (Tip switch)                             */ \
            0x95, 0x02,                     /* REPORT_COUNT (2)                               */ \
            0x75, 0x01,                     /* REPORT_SIZE (1)                                */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0x95, 0x01,                     /* REPORT_COUNT (1)                               */ \
            0x75, 0x03,                     /* REPORT_SIZE (3)                                */ \
            0x25, 0x05,                     /* LOGICAL_MAXIMUM (5)                            */ \
            0x09, 0x51,                     /* USAGE (Contact Identifier)                     */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0x81, 0x03,                     /* INPUT (Cnst,Var,Abs) padding                   */ \
            0x05, 0x01,                     /* USAGE_PAGE (Generic Desktop)                   */ \
            0x15, 0x00,                     /* LOGICAL_MINIMUM (0)                            */ \
            0x26, LogicalMax_X & 0xFF, (LogicalMax_X >> 8) & 0xFF, /* LOGICAL_MAXIMUM (X)     */ \
            0x75, 0x10,                     /* REPORT_SIZE (16)                               */ \
            0x55, 0x0e,                     /* UNIT_EXPONENT (-2)                             */ \
            0x65, 0x11,                     /* UNIT(SI Lin:Distance)                          */ \
            0x09, 0x30,                     /* USAGE (X)                                      */ \
            0x35, 0x00,                     /* PHYSICAL_MINIMUM (0)                           */ \
            0x46, PhysMax_X & 0xFF, (PhysMax_X >> 8) & 0xFF, /* PHYSICAL_MAXIMUM (?)  ??.?mm  */ \
            0x95, 0x01,                     /* REPORT_COUNT (1)                               */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0x26, LogicalMax_Y & 0xFF, (LogicalMax_Y >> 8) & 0xFF, /* LOGICAL_MAXIMUM (Y)     */ \
            0x46, PhysMax_Y & 0xFF, (PhysMax_Y >> 8) & 0xFF, /* PHYSICAL_MAXIMUM (?)  ??.?mm  */ \
            0x09, 0x31,                     /* USAGE (Y)                                      */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
			0x05, 0x0d,                     /* USAGE_PAGE (Digitizers)                        */ \
			0x95, 0x01,                     /* REPORT_COUNT (1)                               */ \
			0x75, 0x10,                     /* REPORT_SIZE (16)                               */ \
			0x26, 0xFF, 0x7F,               /* LOGICAL_MAXIMUM (32767)                        */ \
			0x46, 0xFF, 0x7F,               /* PHYSICAL_MAXIMUM (32767)                       */ \
			0x09, 0x30,                     /* USAGE (Tip Pressure)                           */ \
			0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0xc0                            /* END_COLLECTION                                 */
#else
/** Helper macro for a single finger logical collection */
#define HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y) \
		0x05, 0x0d,                         /* USAGE_PAGE (Digitizers)                        */ \
        0x09, 0x22,                         /* USAGE (Finger)                                 */ \
        0xa1, 0x02,                         /* COLLECTION (Logical)                           */ \
            0x15, 0x00,                     /* LOGICAL_MINIMUM (0)                            */ \
            0x25, 0x01,                     /* LOGICAL_MAXIMUM (1)                            */ \
            0x09, 0x47,                     /* USAGE (Confidence)                             */ \
            0x09, 0x42,                     /* USAGE (Tip switch)                             */ \
            0x95, 0x02,                     /* REPORT_COUNT (2)                               */ \
            0x75, 0x01,                     /* REPORT_SIZE (1)                                */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0x95, 0x01,                     /* REPORT_COUNT (1)                               */ \
            0x75, 0x03,                     /* REPORT_SIZE (3)                                */ \
            0x25, 0x05,                     /* LOGICAL_MAXIMUM (5)                            */ \
            0x09, 0x51,                     /* USAGE (Contact Identifier)                     */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0x81, 0x03,                     /* INPUT (Cnst,Var,Abs) padding                   */ \
            0x05, 0x01,                     /* USAGE_PAGE (Generic Desktop)                   */ \
            0x15, 0x00,                     /* LOGICAL_MINIMUM (0)                            */ \
            0x26, LogicalMax_X & 0xFF, (LogicalMax_X >> 8) & 0xFF, /* LOGICAL_MAXIMUM (X)     */ \
            0x75, 0x10,                     /* REPORT_SIZE (16)                               */ \
            0x55, 0x0e,                     /* UNIT_EXPONENT (-2)                             */ \
            0x65, 0x11,                     /* UNIT(SI Lin:Distance)                          */ \
            0x09, 0x30,                     /* USAGE (X)                                      */ \
            0x35, 0x00,                     /* PHYSICAL_MINIMUM (0)                           */ \
            0x46, PhysMax_X & 0xFF, (PhysMax_X >> 8) & 0xFF, /* PHYSICAL_MAXIMUM (?)  ??.?mm  */ \
            0x95, 0x01,                     /* REPORT_COUNT (1)                               */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0x26, LogicalMax_Y & 0xFF, (LogicalMax_Y >> 8) & 0xFF, /* LOGICAL_MAXIMUM (Y)     */ \
            0x46, PhysMax_Y & 0xFF, (PhysMax_Y >> 8) & 0xFF, /* PHYSICAL_MAXIMUM (?)  ??.?mm  */ \
            0x09, 0x31,                     /* USAGE (Y)                                      */ \
            0x81, 0x02,                     /* INPUT (Data,Var,Abs)                           */ \
            0xc0                            /* END_COLLECTION                                 */
#endif // HAPTIC_PTP_DISPLAY_PTP_FORCE

/** Helper macro for standard start to PTP report descriptor */
#define HID_REPORTS_PTP_BOILERPLATE_PRE_FINGERS         \
    0x05, 0x0d,                             /* USAGE_PAGE (Digitizers)                        */ \
    0x09, 0x05,                             /* USAGE (Touch Pad)                              */ \
    0xa1, 0x01,                             /* COLLECTION (Application)                       */ \
                                            /* ------------------------------  PTP_Mode       */ \
        0x85, HID_Rep_ID_Touchpad           /* REPORT_ID (Touch pad)                          */

/** Helper macro for standard end to PTP report descriptor */
#define HID_REPORTS_PTP_BOILERPLATE_POST_FINGERS(...) \
        0x55, 0x0c,                         /* UNIT_EXPONENT (-4)                             */ \
        0x66, 0x01, 0x10,                   /* UNIT (Seconds)                                 */ \
        0x47, 0xff, 0xff, 0x00, 0x00,       /* PHYSICAL_MAXIMUM (65535)                       */ \
        0x27, 0xff, 0xff, 0x00, 0x00,       /* LOGICAL_MAXIMUM (65535)                        */ \
        0x75, 0x10,                         /* REPORT_SIZE (16)                               */ \
        0x95, 0x01,                         /* REPORT_COUNT (1)                               */ \
        0x05, 0x0d,                         /* USAGE_PAGE (Digitizers)                        */ \
        0x09, 0x56,                         /* USAGE (Scan Time)                              */ \
        0x81, 0x02,                         /* INPUT (Data,Var,Abs)                           */ \
        0x09, 0x54,                         /* USAGE (Contact count)                          */ \
        0x25, 0x05,                         /* LOGICAL_MAXIMUM (5)                            */ \
        0x95, 0x01,                         /* REPORT_COUNT (1)                               */ \
        0x75, 0x08,                         /* REPORT_SIZE (8)                                */ \
        0x81, 0x02,                         /* INPUT (Data,Var,Abs)                           */ \
                                                                                                 \
        __VA_ARGS__,                      /* Bytestream describing touchpad's buttons       */ \
                                                                                                 \
        0x05, 0x0d,                         /* USAGE_PAGE (Digitizer)                         */ \
                                            /* ------------------------------  PTP_Capability */ \
        0x85, HID_Rep_ID_DeviceCapabilities,/* REPORT_ID (Feature)                            */ \
        0x09, 0x55,                         /* USAGE(Contact Count Maximum)                   */ \
        0x75, 0x08,                         /* REPORT_SIZE (8)                                */ \
        0x95, 0x01,                         /* REPORT_COUNT (1)                               */ \
        0x25, 0x05,                         /* LOGICAL_MAXIMUM (5)                            */ \
        0xb1, 0x02,                         /* FEATURE (Data,Var,Abs)                         */ \
        0x09, 0x59,                         /* USAGE(Pad Type)                                */ \
        0xb1, 0x02,                         /* FEATURE (Data,Var,Abs)                         */ \
                                                                                                 \
        0x06, 0x00, 0xff,                   /* USAGE PAGE (Vendor Defined)                    */ \
                                            /* ------------------------------  PTP_Blob       */ \
        0x85, HID_Rep_ID_PTP_HQA,           /* REPORT_ID (PTPHQA)                             */ \
        0x09, 0xc5,                         /* USAGE (Vendor Usage 0xC5)                      */ \
        0x15, 0x00,                         /* LOGICAL_MINIMUM (0)                            */ \
        0x26, 0xff, 0x00,                   /* LOGICAL_MAXIMUM (0xFF)                         */ \
        0x75, 0x08,                         /* REPORT_SIZE (8)                                */ \
        0x96, 0x00, 0x01,                   /* REPORT_COUNT (0x100 (256))                     */ \
        0xb1, 0x02,                         /* FEATURE (Data,Var,Abs)                         */ \
        HID_REPORTS_WINDOWS_HAPTIC_INTENSITY \
        0xc0,                               /* END_COLLECTION                                 */ \
                                                                                                 \
                                            /* Config                                         */ \
    0x05, 0x0d,                             /* USAGE_PAGE (Digitizer)                         */ \
    0x09, 0x0e,                             /* USAGE (Configuration)                          */ \
    0xa1, 0x01,                             /* COLLECTION (Application)                       */ \
                                            /* ------------------------------  PTP_InputMode  */ \
        0x85, HID_Rep_ID_InputMode,         /* REPORT_ID (Feature)                            */ \
        0x09, 0x22,                         /* USAGE (Finger)                                 */ \
        0xa1, 0x02,                         /* COLLECTION (logical)                           */ \
            0x09, 0x52,                     /* USAGE (Input Mode)                             */ \
            0x15, 0x00,                     /* LOGICAL_MINIMUM (0)                            */ \
            0x25, 0x0a,                     /* LOGICAL_MAXIMUM (10)                           */ \
            0x75, 0x08,                     /* REPORT_SIZE (8)                                */ \
            0x95, 0x01,                     /* REPORT_COUNT (1)                               */ \
            0xb1, 0x02,                     /* FEATURE (Data,Var,Abs)                         */ \
            0xc0,                           /* END_COLLECTION                                 */ \
        0x09, 0x22,                         /* USAGE (Finger)                                 */ \
        0xa1, 0x00,                         /* COLLECTION (physical)                          */ \
                                            /* ------------------------------  PTP_Select     */ \
            0x85, HID_Rep_ID_ReportSelect,  /* REPORT_ID (Feature)                            */ \
            0x09, 0x57,                     /* USAGE(Surface switch)                          */ \
            0x09, 0x58,                     /* USAGE(Button switch)                           */ \
            0x75, 0x01,                     /* REPORT_SIZE (1)                                */ \
            0x95, 0x02,                     /* REPORT_COUNT (2)                               */ \
            0x25, 0x01,                     /* LOGICAL_MAXIMUM (1)                            */ \
            0xb1, 0x02,                     /* FEATURE (Data,Var,Abs)                         */ \
            0x95, 0x06,                     /* REPORT_COUNT (6)                               */ \
            0xb1, 0x03,                     /* FEATURE (Cnst,Var,Abs)                         */ \
            0xc0,                           /* END_COLLECTION                                 */ \
        0xc0                                /* END_COLLECTION                                 */

/** Report descriptor for PTP support reports.
 *  LogicalMax for X and Y is the maximum coordinate value for those dimentions
 *  as reported in the PTP mode packets.
 *
 *  PhysMax, for X and Y, are the physical dimensions of the touch pad, represented
 *  in tenths of a millimeter. For example 101.5 mm would require 1015.
 *
 *  PadButtonInfo are the report descriptor bytes detailing button usage. This must be
 *  one of the above macros, that then gets evaluated to the string of bytes.
 */
#if PTP_INPUT_REPORT__CONTACTS_PER_REPORT == 1
#define HID_REPORTS_PTP(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y, ...)         \
		HID_REPORTS_PTP_BOILERPLATE_PRE_FINGERS, \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
		HID_REPORTS_PTP_BOILERPLATE_POST_FINGERS(__VA_ARGS__)
#elif PTP_INPUT_REPORT__CONTACTS_PER_REPORT == 2
#define HID_REPORTS_PTP(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y, ...)         \
		HID_REPORTS_PTP_BOILERPLATE_PRE_FINGERS, \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
		HID_REPORTS_PTP_BOILERPLATE_POST_FINGERS(__VA_ARGS__)
#elif PTP_INPUT_REPORT__CONTACTS_PER_REPORT == 3
#define HID_REPORTS_PTP(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y, ...)         \
		HID_REPORTS_PTP_BOILERPLATE_PRE_FINGERS, \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
		HID_REPORTS_PTP_BOILERPLATE_POST_FINGERS(__VA_ARGS__)
#elif PTP_INPUT_REPORT__CONTACTS_PER_REPORT == 4
#define HID_REPORTS_PTP(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y, ...)         \
		HID_REPORTS_PTP_BOILERPLATE_PRE_FINGERS, \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
		HID_REPORTS_PTP_BOILERPLATE_POST_FINGERS(__VA_ARGS__)
#elif PTP_INPUT_REPORT__CONTACTS_PER_REPORT == 5
#define HID_REPORTS_PTP(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y, ...)         \
		HID_REPORTS_PTP_BOILERPLATE_PRE_FINGERS, \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
        HID_RPORTS_PTP_FINGER_LOGICAL_COLLECTION(LogicalMax_X, LogicalMax_Y, PhysMax_X, PhysMax_Y), \
		HID_REPORTS_PTP_BOILERPLATE_POST_FINGERS(__VA_ARGS__)
#endif //PTP_INPUT_REPORT__CONTACTS_PER_REPORT

/** Types of PTP touchpad implementations.
 *  Types and values taken from Microsoft's documentation page
 *  https://docs.microsoft.com/en-us/windows-hardware/design/component-guidelines/touchpad-windows-precision-touchpad-collection
 */
typedef enum PTP_ButtonImplementation_t
{
    PTP_ClickPad = 0,       // Depressible
    PTP_PressurePad = 1,    // Non-Depressible
    PTP_DiscretePad = 2,    // Non-Clickable
} PTP_ButtonImplementation_t;


/** A helper macro to correctly populate the PTP Device Capabilities data array
 *  MaxContacts must be between 3 and 5, according to PTP specification.
 */
#define HID_PTP_FORMAT_DEV_CAP_ARRAY(MaxContacts, ButtonImplementation) { 0x05, 0x00, \
    HID_Rep_ID_DeviceCapabilities, \
    MaxContacts, \
    ButtonImplementation \
    }

/** The Microsoft default PTP certification blob */
#define HID_PTP_DEFAULT_CERT_STATUS_DATA 0xfc, 0x28, 0xfe, 0x84, 0x40, 0xcb, 0x9a, 0x87, 0x0d, 0xbe, 0x57, 0x3c, 0xb6, 0x70, 0x09, 0x88, 0x07, 0x97, 0x2d, 0x2b, 0xe3, 0x38, 0x34, 0xb6, 0x6c, 0xed, 0xb0, 0xf7, 0xe5, 0x9c, 0xf6, 0xc2, 0x2e, 0x84, 0x1b, 0xe8, 0xb4, 0x51, 0x78, 0x43, 0x1f, 0x28, 0x4b, 0x7c, 0x2d, 0x53, 0xaf, 0xfc, 0x47, 0x70, 0x1b, 0x59, 0x6f, 0x74, 0x43, 0xc4, 0xf3, 0x47, 0x18, 0x53, 0x1a, 0xa2, 0xa1, 0x71, 0xc7, 0x95, 0x0e, 0x31, 0x55, 0x21, 0xd3, 0xb5, 0x1e, 0xe9, 0x0c, 0xba, 0xec, 0xb8, 0x89, 0x19, 0x3e, 0xb3, 0xaf, 0x75, 0x81, 0x9d, 0x53, 0xb9, 0x41, 0x57, 0xf4, 0x6d, 0x39, 0x25, 0x29, 0x7c, 0x87, 0xd9, 0xb4, 0x98, 0x45, 0x7d, 0xa7, 0x26, 0x9c, 0x65, 0x3b, 0x85, 0x68, 0x89, 0xd7, 0x3b, 0xbd, 0xff, 0x14, 0x67, 0xf2, 0x2b, 0xf0, 0x2a, 0x41, 0x54, 0xf0, 0xfd, 0x2c, 0x66, 0x7c, 0xf8, 0xc0, 0x8f, 0x33, 0x13, 0x03, 0xf1, 0xd3, 0xc1, 0x0b, 0x89, 0xd9, 0x1b, 0x62, 0xcd, 0x51, 0xb7, 0x80, 0xb8, 0xaf, 0x3a, 0x10, 0xc1, 0x8a, 0x5b, 0xe8, 0x8a, 0x56, 0xf0, 0x8c, 0xaa, 0xfa, 0x35, 0xe9, 0x42, 0xc4, 0xd8, 0x55, 0xc3, 0x38, 0xcc, 0x2b, 0x53, 0x5c, 0x69, 0x52, 0xd5, 0xc8, 0x73, 0x02, 0x38, 0x7c, 0x73, 0xb6, 0x41, 0xe7, 0xff, 0x05, 0xd8, 0x2b, 0x79, 0x9a, 0xe2, 0x34, 0x60, 0x8f, 0xa3, 0x32, 0x1f, 0x09, 0x78, 0x62, 0xbc, 0x80, 0xe3, 0x0f, 0xbd, 0x65, 0x20, 0x08, 0x13, 0xc1, 0xe2, 0xee, 0x53, 0x2d, 0x86, 0x7e, 0xa7, 0x5a, 0xc5, 0xd3, 0x7d, 0x98, 0xbe, 0x31, 0x48, 0x1f, 0xfb, 0xda, 0xaf, 0xa2, 0xa8, 0x6a, 0x89, 0xd6, 0xbf, 0xf2, 0xd3, 0x32, 0x2a, 0x9a, 0xe4, 0xcf, 0x17, 0xb7, 0xb8, 0xf4, 0xe1, 0x33, 0x08, 0x24, 0x8b, 0xc4, 0x43, 0xa5, 0xe5, 0x24, 0xc2

/** A macro to help fill in the @ref HidPTP_CertificationStatus_Data structure.
 *  The only input are the 256 bytes of the PTP certification blob. During development
 *  the default blob may be used by using @ref HID_PTP_DEFAULT_CERT_STATUS_DATA
 */
#define HID_PTP_FORMAT_CERT_STATUS_ARRAY(...) {0x03, 0x01, HID_Rep_ID_PTP_HQA, __VA_ARGS__}


/** Structure to be allocated by the project. The address of this structure
 *  is to be passed into @ref HidPTP_Init which will initialize the memory and
 *  place it in the @ref HidReports_PTP hFormatterContext member so the PTP input
 *  report has a place to store needed information.
 */
typedef struct {
    Contacts_t  previousContacts;   /**< Data recorded from the previous contacts structure */
    uint16_t    previousButtons;    /**< State of physical buttons from previous call */
    uint16_t    cellSize_mm;        /**< Physical cell size in mm^2 */
    uint16_t    previousScantime;   /**< Previous value used as reported scantime */
    uint8_t     missedLiftoffMask;  /**< A bit mask of contacts that missed their liftoff packet */
} HidReports_PTP_Ctx_t;




/** Project-provided PTP Device Capabilities
 *  Use the macro @ref HID_PTP_FORMAT_DEV_CAP_ARRAY to populate the array.
 *  This should be created along with @ref HidPTP_DeviceCapabilities_Size.
 *  For example:
 *  @code
 *  static const uint8_t PTPDeviceCapabilities[] = HID_PTP_FORMAT_DEV_CAP_ARRAY(5, PTP_ClickPad);
 *  const uint8_t * CONST_API HidPTP_DeviceCapabilities_Data = PTPDeviceCapabilities;
 *  CONST_API uint16_t  HidPTP_DeviceCapabilities_Size = sizeof(PTPDeviceCapabilities);
 *  @endcode
 */
extern const uint8_t * CONST_API HidPTP_DeviceCapabilities_Data;

/** Project-provided size of PTP Device Capabilities.
 *  This should be created along with @ref HidPTP_DeviceCapabilities_Data.
 */
extern CONST_API uint16_t  HidPTP_DeviceCapabilities_Size;

/** Project-provided PTP certification status report */
extern const uint8_t HidPTP_CertificationStatus_Data[2 + 1 + 256];



extern const HidHandler_IdHandlerPair_t HidHandler_PTP_DeviceCapabilities;  /**< Library-provided HID report handler for PTP Feature support device capabilities */
extern const HidHandler_IdHandlerPair_t HidHandler_PTP_CertificationStatus; /**< Library-provided HID report handler for PTP Feature support certificattion status */
extern const HidHandler_IdHandlerPair_t HidHandler_PTP_InputMode;           /**< Library-provided HID report handler for PTP Feature support Input Mode */
extern const HidHandler_IdHandlerPair_t HidHandler_PTP_SelectiveReporting;  /**< Library-provided HID report handler for PTP Feature support Selective Reporting */

extern const Hid_InputFormatter_t HidReports_PTP; /**< Library-provided HID input report formatter */

/** Initialization function for the PTP system.
 *  @param projectAllocatedPTPContext Address to permanent memory that will act as the PTP input report's context structure.
 *  @param formatterPair A pointer to a @ref Hid_Input_ContextFormatterPair_t structure so this function can populate its members
 *  @param cellSize_mm The size, in milli-meters squared, of a single cell.
 *  @return osOK if successful. Otherwise, error.
 */
osStatus HidPTP_Init( HidReports_PTP_Ctx_t *projectAllocatedPTPContext, Hid_Input_ContextFormatterPair_t *formatterPair, uint16_t cellSize_mm );

/** Reset PTP state
 *  @param projectAllocatedPTPContext Address to permanent memory that will act as the PTP input report's context structure.
 *  */
void HidPTP_Reset( HidReports_PTP_Ctx_t *projectAllocatedPTPContext );

/** Get current status of PTP reporting of contacts
 *  @return True if contacts are enabled, otherwise False
 */
bool HidPTP_GetEnableContactReport(void);

#endif //HID_HANDLER__PTP_H__


#ifdef __cplusplus
}
#endif
