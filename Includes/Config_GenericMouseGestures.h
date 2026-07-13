/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_GENERIC_MOUSE_GESTURES_H__
/** @cond GUARD_MACRO */
#define __CONFIG_GENERIC_MOUSE_GESTURES_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"

/** Schema value */
#define CONFIG_GENERIC_MOUSE_GESTURES_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_GENERIC_MOUSE_GESTURES_INIT_HEADER(instance, rw)    \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_GenericMouseGestures, instance, sizeof(Config_GenericMouseGestures_RO_t), CONFIG_GENERIC_MOUSE_GESTURES_SCHEMA_VALUE, rw)}
    
/** Macro to set scroll and pan delta thresholds */
#define CONFIG_GENERIC_MOUSE_GESTURES__DELTA_THRESHOLDS(xScroll, yScroll, xPan, yPan)   \
    .xDeltaThreshold = xScroll,     \
    .yDeltaThreshold = yScroll,     \
    .xPanDeltaThreshold = xPan,     \
    .yPanDeltaThreshold = yPan

/** Macro to set expected X/Y Min/Max values */
#define CONFIG_GENERIC_MOUSE_GESTURES__XY_MIN_MAX(XMin, XMax, YMin, YMax)   \
    .sensorMaxX = XMax,     \
    .sensorMinX = XMin,     \
    .sensorMaxY = YMax,     \
    .sensorMinY = YMin

/** Macro to set misc values */
#define CONFIG_GENERIC_MOUSE_GESTURES__MISC(RightTapZone_XEngage)   \
    .rightTapZoneXEngage = RightTapZone_XEngage

/** Macro to set gesture timing values */
#define CONFIG_GENERIC_MOUSE_GESTURES__GESTURE_TIMING(Settle, Recovery, Reject, SuppressTap, TouchToCursor, BetweenToIdle, Resettle, RetouchToDrag, SuppressDeltaOnButton) \
    .gestureSettle = Settle,                    \
    .gestureRecovery = Recovery,                \
    .gestureReject = Reject,                    \
    .palmDetect_GPSuppressTap = SuppressTap,    \
    .gestureTouchToCursor = TouchToCursor,      \
    .gestureBetweenToIdle = BetweenToIdle,      \
    .gestureResettle = Resettle,                \
    .gestureRetouchToDrag = RetouchToDrag,      \
    .suppressDeltasOnButtonChange = SuppressDeltaOnButton

/** Macro to set tap movement values */
#define CONFIG_GENERIC_MOUSE_GESTURES__TAP_MOVEMENT_THRESHOLDS(SingleTapMovementThreshold, TwoFingerTapMovementThreshold)   \
    .tapMaxPosDiff_x8 = SingleTapMovementThreshold / 8,             \
    .tapTwoMaxPosDiff_x8 = TwoFingerTapMovementThreshold / 8

/** Macro to set axis scalar values */
#define CONFIG_GENERIC_MOUSE_GESTURES__AXIS_SCALARS(xScalar, yScalar)   \
    .xAxisScalar = xScalar,         \
    .yAxisScalar = yScalar

/** Macro to set button region values */
#define CONFIG_GENERIC_MOUSE_GESTURES__BUTTON_REGION(LimitYIn, LimitYOut, LimitLeft, LimitRight)    \
    .buttonRegionLimitYIn = LimitYIn,   \
    .buttonRegionLimitYOut = LimitYOut, \
    .buttonRegionLimitL = LimitLeft,    \
    .buttonRegionLimitR = LimitRight

/** Macro to set resting motion values */
#define CONFIG_GENERIC_MOUSE_GESTURES__RESTING_MOTION(MotionTiming, MotionLimit)    \
    .restingMotionTime = MotionTiming,      \
    .restingMotionLimit = MotionLimit

/** Macro to set scrolling values */
#define CONFIG_GENERIC_MOUSE_GESTURES__SCROLL(XEngage)  \
    .scrollZoneXEngage = XEngage


/** Macro to help translate milliseconds into a count of the number of frames */
#define MS_TO_ITERATION_COUNTER(ms, fps) (uint8_t)(ms * fps / 1000)

/** Macro to set default values for Generic mouse gestures (read-only settings) */
#define CONFIG_GENERIC_MOUSE_GESTURES__DEFAULT(nominalFramesPerSecond, minX, maxX, minY, maxY, xScaling, yScaling)	\
	CONFIG_GENERIC_MOUSE_GESTURES__DELTA_THRESHOLDS(1, 1, 10, 10), \
	CONFIG_GENERIC_MOUSE_GESTURES__XY_MIN_MAX(minX, maxX, minY, maxY), \
	CONFIG_GENERIC_MOUSE_GESTURES__MISC((maxX) * 85 / 100), \
	CONFIG_GENERIC_MOUSE_GESTURES__GESTURE_TIMING(1, MS_TO_ITERATION_COUNTER(120, nominalFramesPerSecond), MS_TO_ITERATION_COUNTER(400, nominalFramesPerSecond), 0, MS_TO_ITERATION_COUNTER(150, nominalFramesPerSecond), MS_TO_ITERATION_COUNTER(240, nominalFramesPerSecond), 2, MS_TO_ITERATION_COUNTER(120, nominalFramesPerSecond), MS_TO_ITERATION_COUNTER(200, nominalFramesPerSecond)), \
	CONFIG_GENERIC_MOUSE_GESTURES__TAP_MOVEMENT_THRESHOLDS((maxX) * 3 / 100, (maxX) * 4 / 100), \
	CONFIG_GENERIC_MOUSE_GESTURES__AXIS_SCALARS(xScaling, yScaling), \
	CONFIG_GENERIC_MOUSE_GESTURES__BUTTON_REGION((maxY) * 25 / 100, ((maxY) * 25 / 100) + 20, (maxX) / 2 - 20, (maxX) / 2 + 20), \
	CONFIG_GENERIC_MOUSE_GESTURES__RESTING_MOTION(MS_TO_ITERATION_COUNTER(150, nominalFramesPerSecond), 80), \
	CONFIG_GENERIC_MOUSE_GESTURES__SCROLL((maxX) * 95 / 100)

/** Macro to set default values for Generic mouse gestures (read-write settings) */
#define CONFIG_GENERIC_MOUSE_GESTURES__DEFAULT_RW()	\
	.featureControl = 0, \
	.gestureControl = \
			GestureControl_SEC_OVER | \
			GestureControl_SEC_TAP_TWO | \
			GestureControl_SIMULTANEITY | \
			GestureControl_PRI_TAP

















/** Bitmask values for gestureControl */
typedef enum {
    FeatureControl_EDGE_SCROLL_ZONE_ENABLE  = 0x01,
    FeatureControl_RIGHT_TAP_ZONE_ENABLE    = 0x02,
    FeatureControl_INTELLIMOUSE_MODE        = 0x04,
    FeatureControl_ENABLE_GLIDE_EXTEND      = 0x08,     /**< Enable the glide extend feature */
    FeatureControl_ENABLE_PINCH_GESTURE     = 0x10,
    //FeatureControl_                         = 0x20,
    //FeatureControl_                         = 0x40,
    //FeatureControl_                         = 0x80,
} Config_GenericMouseGestures_Feature_t;

/** Bitmask values for gestureControl */
typedef enum {
    GestureControl_SEC_OVER             = 0x01,
    GestureControl_SEC_TAP_TWO          = 0x02,
    GestureControl_PAN                  = 0x04,
    GestureControl_SIMULTANEITY         = 0x08,
    GestureControl_KILROY_RESTING       = 0x10,
    GestureControl_MAX_PALM_REJECT      = 0x20,
    GestureControl_BUTTON_SUPPRESS_ALL  = 0x40,
    GestureControl_PRI_TAP              = 0x80,
} Config_GenericMouseGestures_Control_t;

/** Bitmask values for palmControl */
typedef enum {
    //PalmControl_CURSOR_RESTORES_TAP_KBD     = 0x01,
    //PalmControl_CURSOR_RESTORES_TAP_PALM    = 0x02,
    PalmControl_PALM_TIME_SETTLE_MASK       = 0x03,
    PalmControl_CORNER_ALLOW_EDGE_MOVEMENT  = 0x04,
    PalmControl_CORNER_ALLOW_MULTI          = 0x08,
    PalmControl_STICKY_NORMAL               = 0x10,
    PalmControl_CURSOR_RESTORES_TAP_KBD     = 0x20,
    PalmControl_CURSOR_RESTORES_TAP_PALM    = 0x40,
    PalmControl_DISABLE_REJECTION           = 0x80,
} Config_GenericMouseGestures_Palm_t;

#pragma pack(1)

/** RW data pertaining to mouse gesture settings */
typedef struct {
    uint8_t         featureControl;         /**< Bitmask to control various features. Use @ref Config_GenericMouseGestures_Feature_t as mask values */
    uint8_t         gestureControl;         /**< Bitmask to control various gesture features. Use @ref Config_GenericMouseGestures_Control_t as mask values */
    uint8_t         palmControl;            /**< Bitmask to control various palm handlingfeatures. Use @ref Config_GenericMouseGestures_Palm_t as mask values */

    uint8_t         reserved[1];            /**< 32-bit alignment */
} Config_GenericMouseGestures_RW_t;

/** Const data pertaining to mouse gesture settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;       /**< Header */

    uint16_t            sensorMaxX;             /**< Maximum value of a coordinate in the X-axis */
    uint16_t            sensorMinX;             /**< Minimum value of a coordinate in the X-axis */
    uint16_t            sensorMaxY;             /**< Maximum value of a coordinate in the Y-axis */
    uint16_t            sensorMinY;             /**< Minimum value of a coordinate in the Y-axis */

    uint16_t            rightTapZoneXEngage;    /**< X value the right of which is a tap zone */

    uint16_t            glideExtendMarginSize;  /**< Margin size used for glide extend feature. If 0, do drag lock behavior */
    uint8_t             glideExtendTimeout;     /**< Glide extend timeout */

    uint8_t             gestureSettle;          /**< Gesture settle timer */
    uint8_t             gestureRecovery;        /**< Gesture recovery timer */
    uint8_t             gestureReject;          /**< Gesture reject timer */
    uint8_t             palmDetect_GPSuppressTap;   /**< Tap suppress timer after palm detect */
    uint8_t             gestureTouchToCursor;   /**< Time between touchdown and cursoring behavior */
    uint8_t             gestureBetweenToIdle;   /**< Time between gesture and idle */
    uint8_t             gestureResettle;        /**< Time allowing a double tap's 2nd contact to settle */
    uint8_t             gestureRetouchToDrag;   /**< Time to determine between double tap and tap and drag */

    uint8_t             suppressDeltasOnButtonChange;   /**< Timer to suppress mouse movements when a button state changes */

    uint8_t             tapTwoMaxPosDiff_x8;    /**< Threshold determining if two fingers have moved too far apart. Multiplied by 8 before used as a comparison */
    uint8_t             tapMaxPosDiff_x8;       /**< Threshold determining how far apart two taps can be. Multiplied by 8 before used as a comparison */
    uint16_t            xAxisScalar;            /**< Relative Axis Scaling */
    uint16_t            yAxisScalar;            /**< Relative Axis Scaling */
    uint16_t            buttonRegionLimitYIn;   /**< Counts below which designate the button region. */
    uint16_t            buttonRegionLimitYOut;  /**< Counts above which designate outside the button region. */
    uint16_t            buttonRegionLimitL;     /**< Value an X coordinate must be less than to be a left button */
    uint16_t            buttonRegionLimitR;     /**< Value an X coordinate must be greater than to be a right button */

    uint8_t             restingMotionTime;      /**< Timer that determines how long a contact is to remain still before being considered resting */
    uint8_t             restingMotionLimit;     /**< A measure of distance a contact must stay within to be considered resting */

    uint16_t            scrollZoneXEngage;      /**< An X value a point must be greater than or equal to be considered in the scroll zone */

    uint8_t             xDeltaThreshold;        /**< Threshold value to determine how many counts are a single step when scrolling */
    uint8_t             yDeltaThreshold;        /**< Threshold value to determine how many counts are a single step when scrolling */
    uint8_t             xPanDeltaThreshold;     /**< Threshold value to determine how many counts are a single step when panning */
    uint8_t             yPanDeltaThreshold;     /**< Threshold value to determine how many counts are a single step when panning */

} Config_GenericMouseGestures_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_GenericMouseGestures_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_GenericMouseGestures_RO_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_GENERIC_MOUSE_GESTURES_H__


#ifdef __cplusplus
}
#endif
