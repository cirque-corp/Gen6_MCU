/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_SENSOR_OLYMPUS_H__
/** @cond GUARD_MACRO */
#define __CONFIG_SENSOR_OLYMPUS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config_Sensor.h"
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_SENSOR_OLYMPUS_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_SENSOR_OLYMPUS_INIT_HEADER(instance) { \
		INIT_CFG_DATA_HEADER_ONLY(CfgId_Sensor, instance, sizeof(Config_Sensor_Olympus_RO_t), CONFIG_SENSOR_OLYMPUS_SCHEMA_VALUE) \
    }  

/** Configuration data init helper for primary meas set data */
#define CONFIG_SENSOR_INIT_PRIMARY_MEAS_SET(primaryMeasSet) \
    .primaryMeasSetAddr = (uint32_t)&(primaryMeasSet),      \
    .primaryMeasSetLen = sizeof(primaryMeasSet)

/** Configuration data init helper for secondary meas set data */
#define CONFIG_SENSOR_INIT_SECONDARY_MEAS_SET(seconaryMeasSet)  \
    .secondaryMeasSetAddr = (uint32_t)&(seconaryMeasSet),       \
    .secondaryMeasSetLen = sizeof(seconaryMeasSet)

/** Configuration data init helper for pattern data */
#define CONFIG_SENSOR_INIT_DEMUX_PATTERN(patternData)   \
    .patternAddr = (uint32_t)&(patternData),            \
    .patternLen = sizeof(patternData)

// This macro depends on certain global variables existing with a specific name.
// If this assumption is not valid, you can't use CONFIG_SENSOR_INIT_VALUES and
// must instead separately call at least the _BASIC_VALUES macro. The _PRIMARY_MEAS_SET,
// _SECONDARY_MEAS_SET, and _DEMUX_PATTERN macros can be called if they apply.
#undef CONFIG_SENSOR_INIT_VALUES // Override the macro in Config_Sensor.h
#if (OLYMPUS_TASK_NOISE == 1)
/** Configuration data init helper */
#define CONFIG_SENSOR_INIT_VALUES(physX, physY, electrodeX, electrodeY, afe)    \
    CONFIG_SENSOR_INIT_BASIC_VALUES(physX, physY, electrodeX, electrodeY, afe), \
    CONFIG_SENSOR_INIT_PRIMARY_MEAS_SET(ActivePattern_MeasSet),                 \
    CONFIG_SENSOR_INIT_SECONDARY_MEAS_SET(NoisePattern_MeasSet),                \
    CONFIG_SENSOR_INIT_DEMUX_PATTERN(DPCfg)

#else
/** Configuration data init helper */
#define CONFIG_SENSOR_INIT_VALUES(physX, physY, electrodeX, electrodeY, afe)    \
    CONFIG_SENSOR_INIT_BASIC_VALUES(physX, physY, electrodeX, electrodeY, afe), \
    CONFIG_SENSOR_INIT_PRIMARY_MEAS_SET(ActivePattern_MeasSet),                 \
    CONFIG_SENSOR_INIT_DEMUX_PATTERN(DPCfg)

#endif

#pragma pack(1)

/** Const data pertaining to a given sensor */
typedef struct {
    Config_Sensor_RO_t sensorCommon;    /**< Config settings common to sensors */

} Config_Sensor_Olympus_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Sensor_Olympus_RO_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_SENSOR_OLYMPUS_H__


#ifdef __cplusplus
}
#endif
