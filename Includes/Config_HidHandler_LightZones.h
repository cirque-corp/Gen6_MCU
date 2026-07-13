/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_HID_HANDLER_LIGHT_ZONES_H__
/** @cond GUARD_MACRO */
#define __CONFIG_HID_HANDLER_LIGHT_ZONES_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "ContactAndGestureData.h"
#include "PWM.h"

/** Schema value */
#define CONFIG_HID_HANDLER_LIGHT_ZONES_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_HID_HANDLER_LIGHT_ZONES_INIT_HEADER(rwData, nonPersist) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_HidHandler_LightZones, 0, sizeof(Config_HidHandler_LightZones_RO_t), CONFIG_HID_HANDLER_LIGHT_ZONES_SCHEMA_VALUE, rwData, nonPersist)}



/** State machine values for PWM light status */
typedef enum LightZoneState_t
{
    LightZoneState_AllOff,
    LightZoneState_LeftZone_On,
    LightZoneState_RightZone_On,
} LightZoneState_t;

/** Button action types */
typedef enum LightZoneButtonAction_t
{
	LightZoneButtonAction_Tap,
	LightZoneButtonAction_TapAndHold,
} LightZoneButtonAction_t;



/** Non-persistant RAM that will act as the context structure for the LightZones */
typedef struct Config_HidHandler_LightZones_NonPersist_t
{
    ContactData_t trackingContacts[NUM_OF_TRACKABLE_CONTACTS];	/**< X and Y coordinates for contacts LightZone is tracking for activation */
    uint32_t trackingTimestampUs[NUM_OF_TRACKABLE_CONTACTS];	/**< Timestamp for actively tracked contacts */
    LightZoneState_t pwmState;									/**< Current state of the PWM lighting */
    LightZoneState_t nextPwmState;								/**< Target state of the PWM lighting */
    uint8_t prevContactMask;									/**< State of previous contact mask */
    uint8_t trackingContactMask;								/**< Mask of contacts that are currently being tracked as possible for activation */
    uint8_t forcedLiftoffMask;									/**< Mask of contacts to force a lift-off on the next iteration.
    																	This helps to support the ability to invalidate a lift-off in PTP */
} Config_HidHandler_LightZones_NonPersist_t;

/** RAM data pertaining to a set of LightZones settings */
typedef struct {
    PWM_Sequence_t  lightUpSequence;        /**< Light up sequence for PWM lighting */
    uint16_t        buttonDurationMs;       /**< Time duration for button action, in milliseconds */
    uint8_t			buttonAction;           /**< Describes the button action. Uses @ref LightZoneButtonAction_t */
    uint8_t			reserved;				/**< Reserved */
    int16_t         buttonBoundary_LessThanY;       /**< Max Y value of active button area */
    int16_t         buttonBoundary_ZoneLeft_LessThanX;      /**< Max X value of active button area for left button */
    int16_t         buttonBoundary_ZoneRight_GreaterThanX;      /**< Min X value of active button area for right button */
    uint8_t         ZoneLeftGpioId;     /**< Platform-specific ID for the GPIO controlling the PWM for the left zone */
    uint8_t         ZoneRightGpioId;    /**< Platform-specific ID for the GPIO controlling the PWM for the right zone */
} Config_HidHandler_LightZones_RW_t;

#pragma pack(1)

/** Const data pertaining to a set of LightZones settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_HidHandler_LightZones_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_LightZones_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_LightZones_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_LightZones_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_HID_HANDLER_LIGHT_ZONES_H__


#ifdef __cplusplus
}
#endif
