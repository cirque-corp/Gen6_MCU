/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER__FIRMWARE_UPDATE_H__
/** @cond GUARD_MACRO */
#define HID_HANDLER__FIRMWARE_UPDATE_H__    /**< Guard macro */
/** @endcond */

#include "Hid.h"
#include "HidReports.h"
#include <stdbool.h>


#define HID_FWUPDATE_REPORT_SIZE    (530)   /**< The data byte count in a FW update report */
#define FWUPDATE_TOTAL_REPORT_LENGTH (2 + 1 + HID_FWUPDATE_REPORT_SIZE) /**< Total HID report length. Length bytes, ReportID, Report data */

#define BL_READ_MAX_BYTES   (HID_FWUPDATE_REPORT_SIZE - sizeof(BL_status) - 4 - 2 - 2) /**< Max memory read size. (Max size - (BL_status structure + address + length + checksum16) */
#define BL_WRITE_MAX_BYTES  (HID_FWUPDATE_REPORT_SIZE - 1 - 4 - 2 - 2)  /**< Max memory write size. (Max size - (cmd + address + length + checksum16) */


/** Beginning to a basic FW Update report descriptor */
#define BASIC_FW_UPDATE_REPORT_BEGIN        \
0x06, 0x01, 0xff,                   /*  USAGE_PAGE (Vendor Defined Page 1) */ \
0x09, 0x02,                         /*  USAGE (Vendor Usage 0x02)          */ \
0xa1, 0x01,                         /*  COLLECTION (Application)           */ \
0x09, 0x00,                         /*      USAGE (Vendor Usage 0x00)      */ \
0x85, HID_Rep_ID_FWUpdate,          /*      REPORT_ID                      */ \
0x15, 0x00,                         /*      LOGICAL_MINIMUM(0)             */ \
0x26, 0xff, 0x00,                   /*      LOGICAL_MAXIMUM(255)           */ \
0x75, 0x08,                         /*      REPORT_SIZE (8)                */ \
0x96,                               /*      REPORT_COUNT (530)             */ \
HID_FWUPDATE_REPORT_SIZE & 0xFF,                                              \
    (HID_FWUPDATE_REPORT_SIZE >> 8) & 0xFF,                                   \
0xb1, 0x02                          /*      FEATURE (Data,Var,Abs)         */

/** Addition of a status INPUT report for FW Update's report descriptor */
#define FW_UPDATE_STATUS_INPUT_REPORT       \
0x09, 0x05,                         /*      USAGE (Vendor Usage 0x05)      */ \
0x95, 0x02,                         /*      REPORT_COUNT (2) [Selector status, BL last_err]	*/ \
0x81, 0x02                          /*      INPUT (Data,Var,Abs)           */

/** Ending to a basic FW Update report descriptor */
#define BASIC_FW_UPDATE_REPORT_END          \
0xc0                                /*  END_COLLECTION                     */


/** Report descriptor for Firmware Update */
#if (HID_BL_STATUS_INPUT_REPORT == 1)
#define HID_REPORTS_FW_UPDATE CONCATENATE_HID_REPORTS_NO_BRACES(BASIC_FW_UPDATE_REPORT_BEGIN, FW_UPDATE_STATUS_INPUT_REPORT, BASIC_FW_UPDATE_REPORT_END)
#else
#define HID_REPORTS_FW_UPDATE CONCATENATE_HID_REPORTS_NO_BRACES(BASIC_FW_UPDATE_REPORT_BEGIN, BASIC_FW_UPDATE_REPORT_END)
#endif



/** Library-provided HID report handler for FW update feature */
extern const HidHandler_IdHandlerPair_t HidHandler_FwUpdate;


#if (SECURE_BL_MODE == 1)
#include "Selector_FwHeader.h"

/** Initialize the FW Update HID Handler with knowledge of its buffer.
 *  @note This buffer won't be used until after Platform_HidHandler_FwUpdate_BufferControl
 *  is called.
 *  @param buffer A pointer to the byte buffer FW Update should use for Selector messages
 *  @param bufferLength Size, in bytes, of buffer
 *  @return osErrorParameter is buffer is too short
 */
osStatus HidHandler_FwUpdate_Init(uint8_t *buffer, uint16_t bufferLength);

/** A platform-supplied function to assert/deassert control over a shared
 *  buffer that FW Update can use.
 *  @param SetToFwUpdateControl True to switch control to FW Update, False
 *         when FW Update doesn't need the buffer any longer
 */
void Platform_HidHandler_FwUpdate_BufferControl(bool SetToFwUpdateControl);

/** Minimum buffer length for Selector message buffer */
#define MIN_SELECTOR_MESSAGE_BUFFER_LENGTH (sizeof(Selector_BLHeader_t) + sizeof(Selector_SecureHeader_t) + /* Max keystore size */ 0x200 + sizeof(Selector_Signature_t))
#endif // (SECURE_BL_MODE == 1)

#if (HID_FW_UPDATE_USE_EVENT_HANDLING == 1)
void HidHandler_FwUpdate_ProcessEvents(void);
#endif

#endif //HID_HANDLER__FIRMWARE_UPDATE_H__


#ifdef __cplusplus
}
#endif
