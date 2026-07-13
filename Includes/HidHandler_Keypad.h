/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_HANDLER__KEYPAD_H__
/** @cond GUARD_MACRO */
#define __HID_HANDLER__KEYPAD_H__    /**< Guard macro */
/** @endcond */

#include <stdbool.h>
#include "Hid.h"
#include "HidReports.h"
#include "Config_HidHandler_Keypad.h"

#define KEYPAD_NumberOfCodesInReport 1 /**< Number of codes that can be sent per report */

#define KEYCODE_INVALID 0x00 /**< Invalid Keycode value */

#define KEYCODE_KEYBOARD_BACKSPACE 0x2A /**< Keycode */

#define KEYCODE_KEYBOARD_DELETE 0x4C /**< Keycode */

#define KEYCODE_A 0x04 /**< Keycode */
#define KEYCODE_E 0x08 /**< Keycode */
#define KEYCODE_H 0x0B /**< Keycode */
#define KEYCODE_M 0x10 /**< Keycode */
#define KEYCODE_N 0x11 /**< Keycode */
#define KEYCODE_O 0x12 /**< Keycode */
#define KEYCODE_S 0x16 /**< Keycode */
#define KEYCODE_V 0x19 /**< Keycode */

#define KEYCODE_KEYPAD_NUM_LOCK 0x53 /**< Keycode */
#define KEYCODE_KEYPAD_DIV 0x54 /**< Keycode */
#define KEYCODE_KEYPAD_STAR 0x55 /**< Keycode */
#define KEYCODE_KEYPAD_MINUS 0x56 /**< Keycode */
#define KEYCODE_KEYPAD_PLUS 0x57 /**< Keycode */
#define KEYCODE_KEYPAD_ENTER 0x58 /**< Keycode */
#define KEYCODE_KEYPAD_1_END 0x59 /**< Keycode */
#define KEYCODE_KEYPAD_2_DOWN_ARROW 0x5A /**< Keycode */
#define KEYCODE_KEYPAD_3_PAGEDN 0x5B /**< Keycode */
#define KEYCODE_KEYPAD_4_LEFT_ARROW 0x5C /**< Keycode */
#define KEYCODE_KEYPAD_5 0x5D /**< Keycode */
#define KEYCODE_KEYPAD_6_RIGHT_ARROW 0x5E /**< Keycode */
#define KEYCODE_KEYPAD_7_HOME 0x5F /**< Keycode */
#define KEYCODE_KEYPAD_8_UP_ARROW 0x60 /**< Keycode */
#define KEYCODE_KEYPAD_9_PAGEUP 0x61 /**< Keycode */
#define KEYCODE_KEYPAD_0_INSERT 0x62 /**< Keycode */
#define KEYCODE_KEYPAD_PERIOD_DELETE 0x63 /**< Keycode */

#define KEYCODE_KEYBOARD_LEFT_CONTROL 0xE0 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_LEFT_SHIFT 0xE1 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_LEFT_ALT 0xE2 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_LEFT_GUI 0xE3 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_RIGHT_CONTROL 0xE4 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_RIGHT_SHIFT 0xE5 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_RIGHT_ALT 0xE6 /**< Keycode Dynamic Flag (DV) */
#define KEYCODE_KEYBOARD_RIGHT_GUI 0xE7 /**< Keycode Dynamic Flag (DV) */

#define KEYCODE_MIN_CODE 0 /**< Minimum code used in report */
#define KEYCODE_MAX_CODE 101 /**< Maximum code used in report */

#define KEY_MOD_LCTRL  0x01 /**< Keycode Modifier (Left Control) */
#define KEY_MOD_LSHIFT 0x02 /**< Keycode Modifier (Left Chift) */
#define KEY_MOD_LALT   0x04 /**< Keycode Modifier (Left Alt) */
#define KEY_MOD_LMETA  0x08 /**< Keycode Modifier (Left Meta) */
#define KEY_MOD_RCTRL  0x10 /**< Keycode Modifier (Right control) */
#define KEY_MOD_RSHIFT 0x20 /**< Keycode Modifier (Right Shift) */
#define KEY_MOD_RALT   0x40 /**< Keycode Modifier (Right Alt) */
#define KEY_MOD_RMETA  0x80 /**< Keycode Modifier (Right Meta) */

#define KEYPAD_INPUT_REPORT_SIZE (2 + 1 + 2 + KEYPAD_NumberOfCodesInReport) /**< Keypad Input Report size. Length(2), ReportID, Key modifiers (2), key codes (@ref KEYPAD_NumberOfCodesInReport) */

/** HID Report descriptor for Keypad */
#define HID_REPORTS_KEYPAD \
0x05, 0x01,        /* Usage Page (Generic Desktop Ctrls) */    \
    0x09, 0x06,        /* Usage (Keyboard) */                  \
        0xA1, 0x01,        /* Collection (Application) */      \
        0x85, HID_Rep_ID_Keyboard,/*   Report ID (HID_Rep_ID_Keyboard) */ \
        0x05, 0x07,        /*   Usage Page (Kbrd/Keypad) */    \
        0x19, KEYCODE_KEYBOARD_LEFT_CONTROL,/*   Usage Minimum (KEYCODE_KEYBOARD_LEFT_CONTROL) */ \
        0x29, KEYCODE_KEYBOARD_RIGHT_GUI,/*   Usage Maximum (KEYCODE_KEYBOARD_RIGHT_GUI) */ \
        0x15, 0x00,        /*   Logical Minimum (0) */         \
        0x25, 0x01,        /*   Logical Maximum (1) */         \
        0x95, 0x08,        /*   Report Count (8) */            \
        0x75, 0x01,        /*   Report Size (1) */             \
        0x81, 0x02,        /*   Input (Data,Var,Abs) */        \
        0x95, 0x01,        /*   Report Count (1) */            \
        0x75, 0x08,        /*   Report Size (8) */             \
        0x81, 0x01,        /*   Input (Const,Array,Abs) */     \
        0x95, KEYPAD_NumberOfCodesInReport,/*   Report Count (KEYPAD_NumberOfCodesInReport) */ \
        0x75, 0x08,        /*   Report Size (8) */             \
        0x15, KEYCODE_MIN_CODE,/*   Logical Minimum (KEYCODE_MIN_CODE) */ \
        0x25, KEYCODE_MAX_CODE,/*   Logical Maximum (KEYCODE_MAX_CODE) */ \
        0x19, KEYCODE_MIN_CODE,/*   Usage Minimum (KEYCODE_MIN_CODE) */ \
        0x29, KEYCODE_MAX_CODE,/*   Usage Maximum (KEYCODE_MAX_CODE) */ \
        0x81, 0x00,        /*   Input (Data,Array,Abs) */      \
        0x15, 0x00,        /*   Logical Minimum (0) */         \
        0x25, 0x01,        /*   Logical Maximum (1) */         \
        0x95, 0x03,        /*   Report Count (3) */            \
        0x75, 0x01,        /*   Report Size (1) */             \
        0x05, 0x08,        /*   Usage Page (LEDs) */           \
        0x19, 0x01,        /*   Usage Minimum (Num Lock) */    \
        0x29, 0x03,        /*   Usage Maximum (Scroll Lock) */ \
        0x91, 0x02,        /*   Output (Data,Var,Abs) */       \
        0x95, 0x05,        /*   Report Count (5) */            \
        0x75, 0x01,        /*   Report Size (1) */             \
        0x91, 0x01,        /*   Output (Const,Array,Abs) */    \
        0xC0               /* End Collection */

    /** The current status of NumLock @note This is provided for testing purposes */
    extern bool Keypad_NumLockStatus;

    /** Library-provided HID input report formatter */
    extern const Hid_InputFormatter_t HidReports_Keypad;

    /** Library-provided HID ouput report hanlder */
    extern const HidHandler_IdHandlerPair_t HidHandler_Keypad_OutputReport;

/** Initialization function for the Keypad HID system.
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param formatterPair A pointer to a @ref Hid_Input_ContextFormatterPair_t structure so this function can populate its members
 *  @return osOK if successful. Otherwise, error.
 */
osStatus HidKeypad_Init( const Config_HidHandler_Keypad_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair );

/** Enable the keypad functionality
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param hidHwContext The context pointer to the HID HW layer
 */
void HidKeypad_Enable( const Config_HidHandler_Keypad_RO_t *configRO, CRQ_HidHw_t hidHwContext );

/** Disable the keypad functionality
 *  @param configRO A pointer to the initialized Read-only config structure.
 */
void HidKeypad_Disable( const Config_HidHandler_Keypad_RO_t *configRO );



/** A Project-provided function to receive notification of when NumLock changes.
 *  This is primarily for when NumLock is turned off so the project can turn off
 *  Keypad and LEDs.
 */
void HidKeypad_NumLockChanged_Callback( bool numLockState );

/** Sends a KeyPress to HID
 *  @param hidHwContext Initialized context for the HID hardware layer
 *  @param outputBuffer Pointer to buffer of sufficient size for keypad report
 *  @param bufferLength Pointer to the size of the buffer
 *  @param keyCode Key Code value to send in report
 *  @param keyModifier Bit mask of modifier keys
 */
void HidKeypad_SendKeyPress( CRQ_HidHw_t hidHwContext, uint8_t *outputBuffer, uint16_t *bufferLength, uint8_t keyCode, uint8_t keyModifier);


#endif //__HID_HANDLER__KEYPAD_H__


#ifdef __cplusplus
}
#endif
