/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_HID_HANDLER_SIMPLE_GESTURES_H__
/** @cond GUARD_MACRO */
#define __CONFIG_HID_HANDLER_SIMPLE_GESTURES_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "ContactAndGestureData.h"
#include "ZoneHelpers.h"


/** Schema value */
#define CONFIG_HID_HANDLER_SIMPLE_GESTURES_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_HID_HANDLER_SIMPLE_GESTURES_INIT_HEADER(rwData, nonPersist) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_SimpleGestures, 0, sizeof(Config_HidHandler_SimpleGestures_RO_t), CONFIG_HID_HANDLER_SIMPLE_GESTURES_SCHEMA_VALUE, rwData, nonPersist)}

    /** Sequentially-numbered enumeration of simple gestures */
    typedef enum SimpleGestures_t
    {
        SimpleGestures_HorizontalSwipe = 0,

        SimpleGestures_Invalid = 0xFF,
    } SimpleGestures_t;

    /** Structure to contain a point coordinates and timestamp */
    typedef struct PointAndTime_t
    {
        ContactData_t point;    /**< X/Y data */
        uint32_t timestampUs;   /**< Timestamp value in microseconds */
    } PointAndTime_t;

/** Non-persistant RAM that will act as the context structure for the simple gesture recognition code */
typedef struct Config_HidHandler_SimpleGestures_NonPersist_t
{
    uint32_t enableGestureMask;                                 /**< A bit mask for each gesture to be enabled or disabled. Use @ref SimpleGestures_t to shift a bit into the mask. */
    uint32_t candidateGestureMask[NUM_OF_TRACKABLE_CONTACTS];   /**< A mask for each finger tracking which gestures they could be interpreted as. */
    Contacts_t previousContactData;                             /**< Contacts structure from previous call */
    PointAndTime_t touchdownData[NUM_OF_TRACKABLE_CONTACTS];    /**< Data for when an active contact touched down */
    uint8_t maxOtherContacts[NUM_OF_TRACKABLE_CONTACTS];        /**< Max other contacts during the life of a potential gesture */
} Config_HidHandler_SimpleGestures_NonPersist_t;

#pragma pack(1)

/** Read-write data pertaining to a set of Simple Gesture settings */
typedef struct Config_HidHandler_SimpleGestures_RW_t
{
    RectZone_t horzSwipeActiveArea;             /**< A bounding box in which a horizontal swipe can be detected */
    uint16_t horzSwipeMaxTimeMs;                /**< The max time, in milliseconds, that a horizontal swipe gesture can take between touchdown and lift-off */

    uint8_t reserved[2];                        /**< 32-bit alignment */
} Config_HidHandler_SimpleGestures_RW_t;

/** Const data pertaining to a set of Simple Gesture settings */
typedef struct Config_HidHandler_SimpleGestures_RO_t
{
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_HidHandler_SimpleGestures_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_SimpleGestures_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_SimpleGestures_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidHandler_SimpleGestures_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_HID_HANDLER_SIMPLE_GESTURES_H__


#ifdef __cplusplus
}
#endif
