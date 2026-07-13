/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_HANDLER__SIMPLE_GESTURES_H__
/** @cond GUARD_MACRO */
#define __HID_HANDLER__SIMPLE_GESTURES_H__    /**< Guard macro */
/** @endcond */

#include <stdbool.h>
#include "Hid.h"
#include "HidReports.h"
#include "Config_HidHandler_SimpleGestures.h"

    /** Data structure definition for horizontal swipe */
    typedef union SimpleGesture_HorzSwipe_t
    {
        uint32_t u32;   /**< Data represented as a uint32_t value. Used to pass data in @ref SimpleGestures_HandleGestureComplete callback. */
        /** Struct of horizontal swipe-specific data */
        struct HorzSwipeData
        {
            uint32_t remainingActiveContacts : 4;   /**< The number of active contacts remaining on the touchpad */
            uint32_t maxOtherContacts : 4;          /**< The max number of contacts that existed during this gesture */
            uint32_t isLeftToRight : 1;             /**< Boolean if the swipe was left to right (true) or right to left (false) */
            uint32_t reserved : 23;                 /**< Reserved space */
        } data;         /**< Gesture-specific data */
    } SimpleGesture_HorzSwipe_t;

    /** Library-provided HID input report formatter */
    extern const Hid_InputFormatter_t HidReports_SimpleGestures;

/** Initialization function for the Keypad HID system.
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param formatterPair A pointer to a @ref Hid_Input_ContextFormatterPair_t structure so this function can populate its members
 *  @return osOK if successful. Otherwise, error.
 */
osStatus HidSimpleGestures_Init( const Config_HidHandler_SimpleGestures_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair );

/** Enable active gestures by providing a mask based on @ref SimpleGestures_t
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param gestureMask A bitmask representing the gestures you want to enable.
 */
void HidSimpleGestures_EnableByMask( const Config_HidHandler_SimpleGestures_RO_t *configRO, uint32_t gestureMask );

/** Disable active gestures by providing a mask based on @ref SimpleGestures_t
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param gestureMask A bitmask representing the gestures you want to disable.
 */
void HidSimpleGestures_DisableByMask( const Config_HidHandler_SimpleGestures_RO_t *configRO, uint32_t gestureMask );

/** A project-provided function to perform an action when a gesture is performed
 *  @param gesture An enum of which gesture has been completed.
 *  @param data A data item pertaining to the reported gesture
 */
void SimpleGestures_HandleGestureComplete( SimpleGestures_t gesture, uint32_t data );

#endif //__HID_HANDLER__SIMPLE_GESTURES_H__


#ifdef __cplusplus
}
#endif
