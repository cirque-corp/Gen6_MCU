/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_MANUAL_MEAS_H__
/** @cond GUARD_MACRO */
#define __CONFIG_MANUAL_MEAS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"
#include "MeasEngine_Olympus.h"


/** Schema value */
#define CONFIG_MANUAL_MEAS_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_MANUAL_MEAS_INIT_HEADER(nonPersistData) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_NON_PERSIST(CfgId_ManualMeas, 0, sizeof(Config_ManualMeas_RO_t), CONFIG_MANUAL_MEAS_SCHEMA_VALUE, nonPersistData)}

/** Possible states for "command" member of @ref Config_ManualMeas_NonPersist_t */
enum manual_meas_commands
{
    manual_meas_cmd_start_meas  = 0x01,
    manual_meas_in_progress     = 0x02,
    manual_meas_results_ready   = 0x04,

};

//#pragma pack(1)
/** Structure for holding volatile/non-persistent RW values.
  * For different AFEs, this structure may be used as a base with
  * other data following it.
  */


typedef struct {

    uint8_t   command;                      /**< Manual meas command bit mask */
    
    // 3 bytes of alignment buffer
    uint8_t alignment[3];                   /**< Reserved space to keep 4-byte alignment */

    Olympus_PatternVector_t Pattern;        /**< Pointer to the base of pattern data */
    Olympus_ElectrodeVector_t Electrode;    /**< Pointer to the base of electrode configurations */
    Olympus_OffsetVector_t Offset;          /**< Pointer to the base of offset calibration settings structure */
    Olympus_Offset2Vector_t Offset2;        /**< Pointer to the base of offset 2 settings structure */
    Olympus_MiscVector_t Misc;              /**< Pointer to the base of miscellaneous settings structure */
    
    Olympus_MeasurementResult_t Results;    /**< Measurement result buffer */

} Config_ManualMeas_NonPersist_t;

/** Const data pertaining to a set of ManualMeas settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_ManualMeas_RO_t;
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_ManualMeas_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_ManualMeas_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

//#pragma pack()

#endif //__CONFIG_MANUAL_MEAS_H__


#ifdef __cplusplus
}
#endif
