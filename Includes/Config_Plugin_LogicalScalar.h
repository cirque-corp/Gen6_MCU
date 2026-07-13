/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_LOGICAL_SCALAR_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_LOGICAL_SCALAR_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_PLUGIN_LOGICAL_SCALAR_SCHEMA_VALUE    (1)


#if (LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF == 1)
/** Configuration header init helper with Non Persist */
#define CONFIG_PLUGIN_LOGICAL_SCALAR_INIT_HEADER_WITH_NON_PERSIST(instance, rwData, nonPersist) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_LogicalScalar, instance, sizeof(Config_Plugin_LogicalScalar_RO_t), CONFIG_PLUGIN_LOGICAL_SCALAR_SCHEMA_VALUE, rwData, nonPersist)}

#else
/** Configuration header init helper */
#define CONFIG_PLUGIN_LOGICAL_SCALAR_INIT_HEADER(instance, rwData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_LogicalScalar, instance, sizeof(Config_Plugin_LogicalScalar_RO_t), CONFIG_PLUGIN_LOGICAL_SCALAR_SCHEMA_VALUE, rwData)}

#endif // LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF

/** Configuration data init helper */
#define CONFIG_PLUGIN_LOGICAL_SCALAR_INIT_RW(ActualMin, ActualMax, LogicalMin, LogicalMax) \
{   \
    .actualMinimum = ActualMin, \
    .actualMaximum = ActualMax, \
    .logicalMinimum = LogicalMin,   \
    .logicalMaximum = LogicalMax    \
}

/** Bitmask values used to configure general Logical Scalar behavior */
typedef enum {
    LogicalScalar_InvertX           = (1 << 0),
    LogicalScalar_InvertY           = (1 << 1),
    LogicalScalar_SwapXY            = (1 << 2),
    LogicalScalar_DisableScaling    = (1 << 3), /**< This will disable scaling only. Invert and swap functionality are unaffected. */

#if (LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF == 1)
    LogicalScalar_LiftOffOutOfBounds= (1 << 4),
#endif
} LogicalScalarFlags_t;

#pragma pack(1)
/** Structure for holding min and max values for physical and logical scales */
typedef struct LogicalScalarInfo_s
{
    uint16_t actualMinimum;     /**< Range minimum of actual coordinate values */
    uint16_t actualMaximum;     /**< Range maximum of actual coordinate values */

    uint16_t logicalMinimum;    /**< Range minimum of target coordinate values */
    uint16_t logicalMaximum;    /**< Range maximum of target coordinate values */

} LogicalScalarInfo_t;

/** Const data pertaining to a set of Logical Scalar settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_Plugin_LogicalScalar_RO_t;

/** RW data pertaining to a set of Logical Scalar settings */
typedef struct {
    LogicalScalarInfo_t X;  /**< Logical scalar info for the X coordinate system */
    LogicalScalarInfo_t Y;  /**< Logical scalar info for the Y coordinate system */
    uint8_t flags;          /**< Flags of type @ref LogicalScalarFlags_t giving extra information to how contacts should be changed. */

    uint8_t reserved[3];    /**< 32-bit alignment */

} Config_Plugin_LogicalScalar_RW_t;


#if (LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF == 1)
/** NonPersist data pertaining to a set of Logical Scalar settings */
typedef struct
{
    uint8_t prevValidContactMask;   /**< Record of the validContactMask from the last time processing was done. */
    uint8_t	reserved[3]; 			/**< Reserved for byte alignment */
} Config_Plugin_LogicalScalar_NonPersist_t;
#endif //LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_LogicalScalar_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_LogicalScalar_RW_t, 4); /**< config must be aligned to 32-bit boundary */
#if (LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF == 1)
CHECK_STRUCT_ALIGNMENT(Config_Plugin_LogicalScalar_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //LOG_SCALAR_OUT_OF_BOUNDS_LIFT_OFF

#endif //__CONFIG_PLUGIN_LOGICAL_SCALAR_H__


#ifdef __cplusplus
}
#endif
