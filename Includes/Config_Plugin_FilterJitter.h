/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_FILTER_JITTER_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_FILTER_JITTER_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_PLUGIN_FILTER_JITTER_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_PLUGIN_FILTER_JITTER_INIT_HEADER(instance, rwData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_JitterFilter, instance, sizeof(Config_Plugin_FilterJitter_RO_t), CONFIG_PLUGIN_FILTER_JITTER_SCHEMA_VALUE, rwData)}

/** Configuration data init helper */
#define CONFIG_PLUGIN_FILTER_JITTER_INIT_RW(EngageThreshold, OppositeMax, SameMax) \
    .engageThreshold = EngageThreshold, \
    .oppositeMax = OppositeMax, \
    .sameMax = SameMax

/** Configuration data default settings */
#define CONFIG_PLUGIN_FILTER_JITTER_DEFAULT_RW \
    CONFIG_PLUGIN_FILTER_JITTER_INIT_RW(3,16,16)

#pragma pack(1)

/** Const data pertaining to a set of Jitter Filter settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_Plugin_FilterJitter_RO_t;

/** RW data pertaining to a set of Jitter Filter settings */
typedef struct {
    uint8_t     engageThreshold;    /**< When the magnitude difference of two points is above this level, jitter starts to be averaged out. */
    uint8_t     oppositeMax;        /**< Affects the weight calculation for jitter averaging */
    uint8_t     sameMax;            /**< Affects the weight calculation for jitter averaging */

    uint8_t     reserved[1];        /**< 32-bit alignment */
} Config_Plugin_FilterJitter_RW_t;
#pragma pack()

#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_FilterJitter_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_FilterJitter_RW_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_PLUGIN_FILTER_JITTER_H__


#ifdef __cplusplus
}
#endif
