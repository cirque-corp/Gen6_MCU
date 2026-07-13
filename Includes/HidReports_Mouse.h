/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_REPORTS_MOUSE_H__
/** @cond GUARD_MACRO */
#define __HID_REPORTS_MOUSE_H__ /**< Guard macro */
/** @endcond */

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#include "HidReports.h"
#include "Config_HidReports_Mouse.h"

#if (HID_REPORTS_MOUSE_INCLUDE_HORIZONTAL_SCROLL == 1)
#define MOUSE_INPUT_REPORT_LENGTH   8   /**< Mouse Input Report Length */
#else
#define MOUSE_INPUT_REPORT_LENGTH   7   /**< Mouse Input Report Length */
#endif

/** Report descriptor for Mouse data */
#if (HID_REPORTS_MOUSE_INCLUDE_HORIZONTAL_SCROLL == 1)
#define HID_REPORTS_DESCRIPTOR_MOUSE        \
    0x05, 0x01,       /* USAGE_PAGE (Generic Desktop)*/                 \
    0x09, 0x02,       /*  USAGE (Mouse) */                              \
    0xa1, 0x01,       /*  COLLECTION (Application) */                   \
    0x85, HID_Rep_ID_Mouse, /*       REPORT_ID (Mouse) */               \
    0x09, 0x01,       /*    USAGE (Pointer) */                          \
    0xa1, 0x00,       /*    COLLECTION (Physical) */                    \
    0x05, 0x09,       /*      USAGE_PAGE (Button) */                    \
    0x19, 0x01,       /*      USAGE_MINIMUM (Button 1) */               \
    0x29, 0x03,       /*      USAGE_MAXIMUM (Button 3) */               \
    0x15, 0x00,       /*      LOGICAL_MINIMUM (0) */                    \
    0x25, 0x01,       /*      LOGICAL_MAXIMUM (1) */                    \
    0x95, 0x03,       /*      REPORT_COUNT (3) */                       \
    0x75, 0x01,       /*      REPORT_SIZE (1) */                        \
    0x81, 0x02,       /*      INPUT (data,Var,Abs) */                   \
    0x95, 0x01,       /*      REPORT_COUNT (1) */                       \
    0x75, 0x05,       /*      REPORT_SIZE (5) */                        \
    0x81, 0x03,       /*      INPUT (Cnst,Var,Abs) */                   \
    0x05, 0x01,       /*      USAGE_PAGE (Generic Desktop) */           \
    0x09, 0x30,       /*      USAGE (X) */                              \
    0x09, 0x31,       /*      USAGE (Y) */                              \
    0x09, 0x38,       /*      USAGE (Wheel) */                          \
    0x15, 0x81,       /*      LOGICAL_MINIMUM (-127) */                 \
    0x25, 0x7f,       /*      LOGICAL_MAXIMUM (127) */                  \
    0x75, 0x08,       /*      REPORT_SIZE (8) */                        \
    0x95, 0x03,       /*      REPORT_COUNT (3) */                       \
    0x81, 0x06,       /*      INPUT (data,Var,Rel) */                   \
    0x05, 0x0c,       /*      USAGE_PAGE (Consumer Devices) */          \
    0x0a, 0x38, 0x02, /*      USAGE (Undefined) */                      \
    0x95, 0x01,       /*      REPORT_COUNT (1) */                       \
    0x81, 0x06,       /*      INPUT (data,Var,Rel) */                   \
    0xc0,             /*    END_COLLECTION */                           \
    0xc0              /*  END_COLLECTION */

#else
#define HID_REPORTS_DESCRIPTOR_MOUSE         \
    0x05, 0x01,       /* USAGE_PAGE (Generic Desktop)*/                 \
    0x09, 0x02,       /*  USAGE (Mouse) */                              \
    0xa1, 0x01,       /*  COLLECTION (Application) */                   \
    0x85, HID_Rep_ID_Mouse, /*       REPORT_ID (Mouse) */               \
    0x09, 0x01,       /*    USAGE (Pointer) */                          \
    0xa1, 0x00,       /*    COLLECTION (Physical) */                    \
    0x05, 0x09,       /*      USAGE_PAGE (Button) */                    \
    0x19, 0x01,       /*      USAGE_MINIMUM (Button 1) */               \
    0x29, 0x03,       /*      USAGE_MAXIMUM (Button 3) */               \
    0x15, 0x00,       /*      LOGICAL_MINIMUM (0) */                    \
    0x25, 0x01,       /*      LOGICAL_MAXIMUM (1) */                    \
    0x95, 0x03,       /*      REPORT_COUNT (3) */                       \
    0x75, 0x01,       /*      REPORT_SIZE (1) */                        \
    0x81, 0x02,       /*      INPUT (data,Var,Abs) */                   \
    0x95, 0x01,       /*      REPORT_COUNT (1) */                       \
    0x75, 0x05,       /*      REPORT_SIZE (5) */                        \
    0x81, 0x03,       /*      INPUT (Cnst,Var,Abs) */                   \
    0x05, 0x01,       /*      USAGE_PAGE (Generic Desktop) */           \
    0x09, 0x30,       /*      USAGE (X) */                              \
    0x09, 0x31,       /*      USAGE (Y) */                              \
    0x09, 0x38,       /*      USAGE (Wheel) */                          \
    0x15, 0x81,       /*      LOGICAL_MINIMUM (-127) */                 \
    0x25, 0x7f,       /*      LOGICAL_MAXIMUM (127) */                  \
    0x75, 0x08,       /*      REPORT_SIZE (8) */                        \
    0x95, 0x03,       /*      REPORT_COUNT (3) */                       \
    0x81, 0x06,       /*      INPUT (data,Var,Rel) */                   \
    0xc0,             /*    END_COLLECTION */                           \
    0xc0              /*  END_COLLECTION */

#endif //HID_REPORTS_MOUSE_INCLUDE_HORIZONTAL_SCROLL

/** HID report formatter for Mouse data */
extern const Hid_InputFormatter_t   HidReports_Mouse;

/** Initialization function for the Mouse Input report handler
 *  @param configRO A pointer to a populated Mouse configuration structure
 *  @param formatterPair A pointer to an empty input report formatter-context pair structure that will be initialized by this function
 *  @return osOK if no error.
 */
osStatus HidInputReport_Mouse_Init(const Config_HidReports_Mouse_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair);

/** Directly pend a mouse report. This will not do any checking of data
 *  or manage repeated data like button state. That will need to be done
 *  by the calling code.
 *  @param hidHwContext The context structure to access Cirque_HidHw functions. @note This can be retrieved via the @ref GetHidHwContext function
 *  @param mouseData A pointer to mouse data that should be in the HID packet. @note Only delta accumulator values are used.
 *  @param cirqueButtonMask A mask of @ref CRQ_ButtonMask_t values to report. Only those that are part of the buttonControlMask will be reported. @note This function will merge Normal and StickPointer Left, Right, and Middle variants into one.
 *  @param buttonControlMask A mask of @ref CRQ_ButtonMask_t values the caller is in charge of reporting.
 *  @return osOK when report was pended successfully, otherwise error
 */
osStatus HidReports_Mouse_PendReport( CRQ_HidHw_t hidHwContext, const GenericMouseGestures_Data_t *mouseData, uint8_t cirqueButtonMask, uint8_t buttonControlMask );

#endif // __HID_REPORTS_MOUSE_H__


#ifdef __cplusplus
}
#endif
