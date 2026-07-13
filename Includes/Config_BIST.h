/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_BIST_H__
/** @cond GUARD_MACRO */
#define __CONFIG_BIST_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"


/** Schema value */
#define CONFIG_BIST_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_BIST_INIT_HEADER(nonPersistData) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_NON_PERSIST(CfgId_BIST, 0, sizeof(Config_BIST_RO_t), CONFIG_BIST_SCHEMA_VALUE, nonPersistData)}

/** Structure for holding volatile/non-persistent RW values.
  */
typedef struct {

	uint32_t command;                       /**< BIST command bit mask */
	uint32_t results;					    /**< Measurement result buffer */

} Config_BIST_NonPersist_t;

/** Possible states for "command" member of @ref Config_BIST_NonPersist_t */
enum bist_commands
{
	bist_cmd_avcc_decay  = 0x01,
};

/** Const data pertaining to a set of ManualBIST settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_BIST_RO_t;
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_BIST_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_BIST_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_BIST_H__


#ifdef __cplusplus
}
#endif
