/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_INIT_HEADER(instance, rwData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_AdaptiveExpFilter, instance, sizeof(Config_Plugin_FilterAdaptiveExp_RO_t), CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_SCHEMA_VALUE, rwData)}

/** Configuration data init helper */
#define CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_INIT_RW(ExponentialDXY) \
    .exponentialDXY = ExponentialDXY


/** Configuration data default settings */
#define CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_DEFAULT_RW \
    CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_INIT_RW(70)

#pragma pack(1)

/** Const data pertaining to a set of Adaptive Exponential Filter settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_Plugin_FilterAdaptiveExp_RO_t;

/** RW data pertaining to a set of Adaptive Exponential Filter settings */
typedef struct {
    uint8_t     exponentialDXY;     /**< Tuning value for filter. Larger value tends to filter more heavily. */

    uint8_t     reserved[3];        /**< 32-bit alignment */
} Config_Plugin_FilterAdaptiveExp_RW_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_FilterAdaptiveExp_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_FilterAdaptiveExp_RW_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_PLUGIN_FILTER_ADAPTIVE_EXP_H__


#ifdef __cplusplus
}
#endif
