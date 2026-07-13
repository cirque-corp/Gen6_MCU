/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_SENSOR_H__
/** @cond GUARD_MACRO */
#define __CONFIG_SENSOR_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

    // Mention CfgId_Sensor so that the MemMapTool will pick up this file

/** Configuration data init helper */
#define CONFIG_SENSOR_INIT_VALUES(physX, physY, electrodeX, electrodeY, afe) \
    CONFIG_SENSOR_INIT_BASIC_VALUES(physX, physY, electrodeX, electrodeY, afe)

/** Configuration data init helper */
#define CONFIG_SENSOR_INIT_BASIC_VALUES(physX, physY, electrodeX, electrodeY, afe) \
    .physicalLengthX = physX,                                           \
    .physicalLengthY = physY,                                           \
    .electrodeCountX = electrodeX,                                      \
    .electrodeCountY = electrodeY,                                      \
    .afeType = afe


/** Enumerations for various AFE types */
typedef enum {
    Afe_Invalid = 0,
    Afe_Rushmore = 1,
    Afe_Flare = 2,      /**< Deprecated */
    Afe_Olympus = 3,
    Afe_G6P = 4,
    /* Add new AFE type here, at the end of the list */

    Afe_Max
} Config_Sensor_AfeTypes_t;


#pragma pack(1)
/** Const data pertaining to a given sensor */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

    uint16_t            physicalLengthX;    /**< Physical length along X dimension measured in 10ths of a mm (eg 40.5 mm == 405) */
    uint16_t            physicalLengthY;    /**< Physical length along Y dimension measured in 10ths of a mm (eg 65.8 mm == 658) */
    uint8_t             electrodeCountX;    /**< The number of X electrodes */
    uint8_t             electrodeCountY;    /**< The number of Y electrodes */

    uint8_t             afeType;            /**< Indicates the type of AFE this sensor is driven by. (must use values of type @ref Config_Sensor_AfeTypes_t) */

    uint8_t             reserved[1];        /**< Reserved for alignment */

    uint32_t            primaryMeasSetAddr; /**< Address of primary meas set structure for the given afeType */
    uint32_t            secondaryMeasSetAddr;/**< Address of secondary meas set structure for the given afeType */
    uint32_t            patternAddr;        /**< Address of pattern data used to "demux" a hadamard drive pattern image */
    uint16_t            primaryMeasSetLen;  /**< Length of structure at primaryMeasSetAddr */
    uint16_t            secondaryMeasSetLen;/**< Length of structure at secondaryMeasSetAddr */
    uint16_t            patternLen;         /**< Length of pattern data at patternAddr */

    uint8_t             reserved2[2];       /**< Reserved for alignment */
} Config_Sensor_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Sensor_RO_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_SENSOR_H__


#ifdef __cplusplus
}
#endif
