/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_COMP_AND_CORRECTION_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_COMP_AND_CORRECTION_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_PLUGIN_COMP_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_PLUGIN_COMP_INIT_HEADER(instance, rwData, NonPersistData)    \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_Comp, instance, sizeof(Config_Plugin_Comp_RO_t), CONFIG_PLUGIN_COMP_SCHEMA_VALUE, rwData, NonPersistData)}

/** Configuration data init helper */
#define CONFIG_PLUGIN_COMP_INIT_ENABLE_FLAGS(Background, SignalSign, AllSignalPositive, Congruence, OffsetCorrection, ScaleResult, MostSignalNegative) \
    .enableFlags = \
        ((Background) ? COMPFLAG__BCKGND_COMP_ENABLE : 0) | \
        ((SignalSign) ? COMPFLAG__SIGNAL_SIGN_COMP_ENABLE : 0) | \
        ((AllSignalPositive) ? COMPFLAG__ALL_SIGNAL_POS_COMP_ENABLE : 0) | \
        ((Congruence) ? COMPFLAG__CONGRUENCE_COMP_ENABLE : 0) | \
        ((OffsetCorrection) ? COMPFLAG__OFFSET_CORRECTION_ENABLE : 0) | \
        ((ScaleResult) ? COMPFLAG__SCALE_MEAS_RESULTS : 0) | \
        ((MostSignalNegative) ? COMPFLAG__MOST_SIGNAL_NEG_COMP_ENABLE : 0) 

/** Configuration data default settings */
#define CONFIG_PLUGIN_COMP_RW_DEFAULT(x,y)     \
    CONFIG_PLUGIN_COMP_INIT_ENABLE_FLAGS(true, true, true, true, true, false, false), \
    .signalSignAccumNegCounterMax = 20, \
    .signalSignPosThreshold = (int16_t)200, \
    .signalSignNegThreshold = (int16_t)-200, \
    .minNonCongruence = 2000,   \
    .badCongruenceCountMax = 50, \
    .bckGndCompCounterReload = 150, \
    .backgroundCompThreshold_x16 = 800 >> 4, \
    .offsetCorrectionPosThreshold = (int16_t)200, \
    .offsetCorrectionNegThreshold = (int16_t)-200, \
    .offsetCorrectionMaxNewOffset = 50, \
    .minOffsetElementsForCorrection = (x) * (y) * 70 / 100, /* 70% of total XY count */ \
    .offsetCorrectionUpdateInterval = 9, \
    .signalSignCountThreshold = (x) * (y) * 95 / 100 /* 95% of total XY count */

/** Configuration data default settings */
#define CONFIG_PLUGIN_COMP_RO_DEFAULT     \
    .measResultScalar = 256

#ifdef CAL_2P0_TESTING
typedef enum
{
	CAL2FLAGS__ENABLE	= 0x01, /**< Enable */
} CAL2FLAGS;
#endif // CAL_2P0_TESTING


/** Compensation mask definitions */
typedef enum COMPFLAG
{
    COMPFLAG__SCALE_MEAS_RESULTS                = 0x01, /**< Enable image result scaling */
    COMPFLAG__OFFSET_CORRECTION_ENABLE          = 0x02, /**< Enable Offset Correction */
    COMPFLAG__BCKGND_COMP_ENABLE                = 0x04, /**< Enable Background Compensation */
    COMPFLAG__SIGNAL_SIGN_COMP_ENABLE           = 0x08, /**< Enable Signal Sign Compensation */
    COMPFLAG__CONGRUENCE_COMP_ENABLE            = 0x10, /**< Enable Congruence Compensation */
    COMPFLAG__ALL_SIGNAL_POS_COMP_ENABLE        = 0x20, /**< Enable All Signal Positive Compensation */
    COMPFLAG__MOST_SIGNAL_NEG_COMP_ENABLE       = 0x40, /**< Enable All Signal Negative Compensation */
    COMPFLAG__RESERVED_7                        = 0x80, /**< Reserved */
} COMPFLAG;

/** Commands to send to the Comp and Correction plugin */
typedef enum COMP_CMD
{
    COMP_CMD__SCHEDULE_FULL_COMP                = 0x01, /**< Command: Schedule Full Compensation measurement */
    COMP_CMD__SAVE_FACTORY_COMP                 = 0x02, /**< Command: Save current compensation as Factory Compensation */

    COMP_CMD__ERASE_FACTORY_COMP                 = 0x80, /**< Command: Erase any saved Factory Compensation */
} COMP_CMD;

#pragma pack(1)

/** Non-persistent RAM data pertaining to a set of compensation settings */
typedef struct {
    uint8_t     commandFlags;       /**< A bitmask to contain various command actions. (use @ref COMP_CMD as flags) */
    uint8_t     compCounter_Congruence_Background;  /**< Two compensation counters, top 4-bits for Congruence comp, bottom 4-bits for Background comp */
    uint8_t     compCounter_SignalSign_AllSignalPositive;   /**< Two compensation counters, top 4-bits for Signal Sign comp, bottom 4-bits for All Signal Positive comp */
    uint8_t     compCounter_AllSignalNegative_OffsetCorrection;  /**< Two compensation counters, top 4-bits for All Signal Negative comp, bottom 4-bits for Offset Correction */

    uint8_t     pendingCompRequests;    /**< A bitmask of pending compensation requests coming from the various algorithms. Use @ref COMPFLAG as bitmasks */
    uint8_t		reserved[3]; 	/**< Reserved for byte alignment */
} Config_Plugin_Comp_NonPersist_t;

/** Const data pertaining to a set of compensation settings */
typedef struct {
    ConfigDataHeader_t              configDataHeader;   /**< Header */

    uint16_t                        measResultScalar;   /**< Q8 formatted value to scale image results by. (eg 1.5 scale factor == 1.5 * 256 == 384) */

    uint8_t                         reserved[2];        /**< 32-bit alignment */

} Config_Plugin_Comp_RO_t;

/** RW data pertaining to a set of compensation settings */
typedef struct {
    uint8_t     enableFlags;                    /**< Flags to enable or disable features (Use @ref COMPFLAG as bitmasks) */

    uint8_t     signalSignAccumNegCounterMax;   /**< Max consecutive times the signal comps must trigger before a comp is taken */
    int16_t     signalSignPosThreshold;         /**< Signal threshold to trigger a positive signal sign comp. (All pixels must be above this limit.) */
    int16_t     signalSignNegThreshold;         /**< Over half of pixels must be below this threshold compared to the number above the positive threshold */

    uint16_t    minNonCongruence;               /**< If image congruence is above this value badCongruenceCountMax times, a new comp will be taken. */
    uint16_t    badCongruenceCountMax;          /**< The number of consecutive images with congruence larger than minNonCongruence before a comp is taken. */

    uint16_t    bckGndCompCounterReload;        /**< The number of frames to reload into the Background comp count-down counter */
    uint8_t     backgroundCompThreshold_x16;    /**< Limit of cell value from zero. (Multiply this value by 16) Once bckGndCompCounterReload consecutive passes of this limit, a comp is scheduled. */

    uint8_t     offsetCorrectionUpdateInterval; /**< The interval number of frames to wait before processing offset correction */
    int16_t     offsetCorrectionPosThreshold;   /**< Threshold value must be below in order to apply to offset correction */
    int16_t     offsetCorrectionNegThreshold;   /**< Threshold value must be above in order to apply to offset correction */
    uint16_t    offsetCorrectionMaxNewOffset;   /**< The maximum change offset correction will do when activated */
    uint16_t    minOffsetElementsForCorrection; /**< The minimum number of elements needed that meet threshold limits */

    uint16_t    signalSignCountThreshold;       /**< The number of cells required to meet the criteria for COMPFLAG__MOST_SIGNAL_NEG_COMP_ENABLE */

#ifdef CAL_2P0_TESTING
    uint16_t	cal2p0Flags;					/**< The Cal2p0 flags */
    uint16_t	negCaptureCorrectionDiff;		/**< The difference for captured neg correction */
    uint16_t	negCaptureCorrectionTimeout;	/**< The timeout for captured neg correction */
    uint16_t    badCongruenceSensorPresenceMin; /**< The minimum cell value for bad congruence presence */
#endif // CAL_2P0_TESTING

} Config_Plugin_Comp_RW_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_Comp_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_Comp_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_Comp_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_PLUGIN_COMP_AND_CORRECTION_H__


#ifdef __cplusplus
}
#endif
