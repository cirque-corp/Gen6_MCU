/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_HID_REPORTS_MOUSE_H__
/** @cond GUARD_MACRO */
#define __CONFIG_HID_REPORTS_MOUSE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"
#include "ContactAndGestureData.h"
#include "Config_GenericMouseGestures.h"
#include "GenericMouseGestures.h"

/** Schema value */
#define CONFIG_HID_REPORTS_MOUSE_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_HID_REPORTS_MOUSE_INIT_HEADER(rwData, nonPersist, gestureConfig) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_HidReport_Mouse, 0, sizeof(Config_HidReports_Mouse_RO_t), CONFIG_HID_REPORTS_MOUSE_SCHEMA_VALUE, rwData, nonPersist)},    \
    .gestureSettings = &gestureConfig

/** Configuration data init helper */
#define CONFIG_HID_REPORTS_MOUSE_RW_INIT(DeltaAccelerationEnabled, InvertX, InvertY) \
    .flags = ((DeltaAccelerationEnabled) ? MouseFlags_DeltaAccelerationEnabled : 0) | \
             ((InvertX) ? MouseFlags_InvertX : 0) | \
             ((InvertY) ? MouseFlags_InvertY : 0)

/** Configuration data init helper */
#define CONFIG_HID_REPORTS_MOUSE_INIT_THRESHOLDS(x,y) \
    .xDeltaThreshold = x,   \
    .yDeltaThreshold = y

/** Configuration data init helper */
#define CONFIG_HID_REPORTS_MOUSE_DEFAULT_TABLE  \
    .accelerationTable = { 0x40, 0x40, 0x46, 0x47, 0x47, 0x47, 0x47, 0x47, 0x4B, 0x4B, 0x4C, 0x4E, 0x51, 0x54, 0x58, 0x5C }

/** Configuration data init helper */
#define CONFIG_HID_REPORTS_MOUSE_INIT_DOUBLE_TAP_TIMING(DoubleTapDelay, DoubleTapDuration) \
    .doubleTapDelayCount = DoubleTapDelay,   \
    .doubleTapHoldCount = DoubleTapDuration


/** Configuration data default settings */
#define CONFIG_HID_REPORTS_MOUSE_DEFAULT    \
    CONFIG_HID_REPORTS_MOUSE_INIT_THRESHOLDS(10,10),    \
    CONFIG_HID_REPORTS_MOUSE_DEFAULT_TABLE,             \
    CONFIG_HID_REPORTS_MOUSE_INIT_DOUBLE_TAP_TIMING(-4, 8), \
    .bInvertYBeforeGestures = 0x00


/**
 *  Bit mask flags used to interpret the flags member of @ref Config_HidReports_Mouse_RW_t
 */
typedef enum {
    MouseFlags_DeltaAccelerationEnabled = 0x01, /**< Enable flag for applying acceleration */
    MouseFlags_InvertX = 0x02,                  /**< Invert the X mouse direction */
    MouseFlags_InvertY = 0x04,                  /**< Invert the Y mouse direction */
    MouseFlags_InvertScroll = 0x08,             /**< Invert the vertical scroll direction */
    MouseFlags_InvertHorzScroll = 0x10,         /**< Invert the horizontal scroll direction */
} HidReports_MouseFlags_t;


/** Non-persistant RAM that will act as the context structure for the Mouse Formatter */
typedef struct Config_HidReports_Mouse_NonPersist_t {
    bool                            lastContactValid;   /**< Boolean stating whether or not the data in LastContact is valid */
    int8_t                          doubleTabCounter;   /**< A signed counter to help with double tap timing. If negative, increment but don't output button. If positive, output button, but only until time limit is reached */
    uint16_t                        lastButtons;        /**< Value of the buttons field the last time contacts were processed */
    ContactData_t                   lastContact;        /**< The coordinates of the last contact. Validity is subject to the lastContactValid field */
    GenericMouseGestures_Data_t     mouseData;          /**< Data structure to pass to gesture handling code */
#if (HID_REPORTS_MOUSE_PACKET_RATE_US > 0)
    uint32_t						lastPacketTimestampUs;/**< The timestamp of when the last mouse packet was sent */
#endif
} Config_HidReports_Mouse_NonPersist_t;

#pragma pack(1)

/** RAM data pertaining to a set of Mouse Report settings */
typedef struct {
    uint8_t     flags;                      /**< Bit flags for various settings. Use @ref HidReports_MouseFlags_t to interpret. */
    uint8_t     reserved[3];                /**< 32-bit alignment */
} Config_HidReports_Mouse_RW_t;

/** Const data pertaining to a set of Mouse Report settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

    uint8_t     xDeltaThreshold;            /**< Counts of position difference to be reported as 1 delta in mouse movement */
    uint8_t     yDeltaThreshold;            /**< Counts of position difference to be reported as 1 delta in mouse movement */
    uint8_t     accelerationTable[16];      /**< Array of multipliers applied to delta values based on X-Y delta vector magnitude */

    int8_t      doubleTapDelayCount;        /**< Number of iterations to wait before depressing the button for the 2nd tap of a double tap. @note This should be a negative number. */
    int8_t      doubleTapHoldCount;         /**< Number of iterations to keep the 2nd tap of a double tap depressed. @note This should be a positive number. */

    const Config_GenericMouseGestures_RO_t	*gestureSettings;   /**< Pointer to gesture config settings */
    uint8_t     bInvertYBeforeGestures;     /**< Invert the Y-axis coordinates before calling gesture code. The gesture code expects the cooridinate origint to be in the bottom left */
    uint8_t     reserved[3];                /**< 32-bit alignment */
} Config_HidReports_Mouse_RO_t;
#pragma pack()

#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_HidReports_Mouse_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidReports_Mouse_RO_t, 4); /**< config must be aligned to 32-bit boundary */
// CHECK_STRUCT_ALIGNMENT(Config_HidReports_Mouse_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_HID_REPORTS_MOUSE_H__

#ifdef __cplusplus
}
#endif
