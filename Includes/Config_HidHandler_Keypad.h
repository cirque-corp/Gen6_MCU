/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_HID_HANDLER_KEYPAD_H__
/** @cond GUARD_MACRO */
#define __CONFIG_HID_HANDLER_KEYPAD_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "ContactAndGestureData.h"
#include "ZoneHelpers.h"
#include "ContactModifyUtil.h"

    /** Number of supported keys */
#define CONFIG_HID_HANDLER_KEYPAD_NUM_SUPPORTED_KEYS    (18)

/** Schema value */
#define CONFIG_HID_HANDLER_KEYPAD_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_HID_HANDLER_KEYPAD_INIT_HEADER(rwData, nonPersist) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_HidHandler_Keypad, 0, sizeof(Config_HidHandler_Keypad_RO_t), CONFIG_HID_HANDLER_KEYPAD_SCHEMA_VALUE, rwData, nonPersist)}

    /** States for the internal statemachine */
    typedef enum Config_HidHandler_Keypad_state_t
    {
        KeypadState_LookingForContact = 0,          /**< Actively looking for a new contact */
        KeypadState_TrackingContact = 1,            /**< A contact was found and has not violated keypad tap requirements */
        KeypadState_WaitingForContactsToClear = 2,  /**< A contact has violated kepad tap requirements and we are waiting for all contacts to clear before restarting */
        KeypadState_WaitingForButtonToClear = 3,    /**< A button has been pressed and we are waiting for it to be removed> */
    } Config_HidHandler_Keypad_state_t;


/** Non-persistant RAM that will act as the context structure for the Keypad */
typedef struct Config_HidHandler_Keypad_NonPersist_t
{
    uint32_t trackingTimestamp;     /**< Initial timestamp of the tracking contact */
    uint32_t keyDisableMask;        /**< A mask indicating keys that are disabled. Bit 0 correlates to keyLocations and keyCodes index 0 */
    uint8_t enableKeypad;           /**< Enable keypad logic. Defaults to off */
    uint8_t prevContactMask;        /**< Contact mask from previous frame */
    uint8_t prevContactValidMask;/**< Contact valid mask from previous frame */
    uint8_t state;                  /**< Current state. Uses values from @ref Config_HidHandler_Keypad_state_t */
    uint8_t trackingContactNumber;  /**< The zero-based index of the contact that is actively being tracked */
    int8_t trackingButtonIndex;     /**< The index of the keypad button the X/Y coordinates fall within */
    ContactMod_t contactModStateCtx;/**< State data for PTP modification functions */
} Config_HidHandler_Keypad_NonPersist_t;

#pragma pack(1)

/** Read-write data pertaining to a set of Keypad settings */
typedef struct Config_HidHandler_Keypad_RW_t
{
    uint32_t buttonTapDurationUs;       /**< Max contact life duration to be considered a tap, in microseconds */
    bool     allowTapsOutsideButtons;   /**< Allow a PTP tap gesture if outside the bounds of a button area */
    bool     combineTapDurations;       /**< If true, buttons using minTapButtonMask will look for taps (not tap-and-hold)
                                             gestures with buttonMinTapDurationUs and buttonTapDurationUs forming
                                             min and max, respectively, tap duration bounds. */
    uint8_t  reserved[2];               /**< Maintain alignment */
    uint32_t minTapButtonMask;          /**< Buttons that should observe the minimum tap and hold button behavior */
    uint32_t buttonMinTapDurationUs;    /**< Minimum button tap time for tap and hold button behavior */

} Config_HidHandler_Keypad_RW_t;

/** Function type definition for SendKeyPress action */
typedef void (*Config_HidHandler_SendKeyPress_t)(CRQ_HidHw_t hidHwContext, uint8_t *outputBuffer, uint16_t *bufferLength, uint8_t keyCode, uint8_t keyModifier );

/** Const data pertaining to a set of Keypad settings */
typedef struct Config_HidHandler_Keypad_RO_t
{
    ConfigDataHeader_t  configDataHeader;   /**< Header */
    RectZone_t keyLocations[CONFIG_HID_HANDLER_KEYPAD_NUM_SUPPORTED_KEYS]; /**< Array of key locations */
    uint8_t keyCodes[CONFIG_HID_HANDLER_KEYPAD_NUM_SUPPORTED_KEYS]; /**< Array of key codes for each key location */
    uint8_t reserved[2];    /**< Extra padding for 4-byte alignment */
    Config_HidHandler_SendKeyPress_t sendKeyPressOverride; /**< Optional SendKeyPress override function */

} Config_HidHandler_Keypad_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_Keypad_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_Keypad_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_Keypad_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_HID_HANDLER_KEYPAD_H__


#ifdef __cplusplus
}
#endif
