/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"
#include "HadamardAutoGen.h"

/** Schema value */
#define CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_INIT_HEADER(instance) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_ONLY(CfgId_FastHadamardDemuxQuads, instance, sizeof(Config_Plugin_FastHadamardDemuxQuads_RO_t), CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_SCHEMA_VALUE)}

/** Configuration data init helper */
#define CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_INIT_RO(RawMeasGainShift) \
    .rawMeasurementGainShift = RawMeasGainShift 

#pragma pack(1)
/** Const data pertaining to a set of Fast Hadamard Demux Quad settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

    uint8_t             rawMeasurementGainShift;    /**< Performs a right shift by this value on all raw cell values before the demux process. */
    uint8_t             reserved[3];                /**< Unused. */
    const HadAutoGen_t  *hadAutoGen;                /**< Pointer to structure containing data and functions produced by pattern generator tool */

} Config_Plugin_FastHadamardDemuxQuads_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_FastHadamardDemuxQuads_RO_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_PLUGIN_FAST_HADAMARD_DEMUX_QUADS_H__


#ifdef __cplusplus
}
#endif
