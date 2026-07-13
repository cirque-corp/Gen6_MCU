/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_POWER_MANAGEMENT_H__
/** @cond GUARD_MACRO */
#define __CONFIG_POWER_MANAGEMENT_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_POWER_MANAGEMENT_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_POWER_MANAGEMENT_INIT_HEADER(rwData, nonPersist) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_PowerManagement, 0, sizeof(Config_PowerManagement_RO_t), CONFIG_POWER_MANAGEMENT_SCHEMA_VALUE, rwData, nonPersist)}

/** Configuration data init helper */
#define CONFIG_POWER_MANAGEMENT_INIT_RW(WaitBeforeIdleOne_100ms, WaitInIdleOne_100us, WaitBeforeIdleTwo_100ms, WaitInIdleTwo_100us) \
    .waitBeforeEnteringIdleOne_100ms = WaitBeforeIdleOne_100ms, \
    .timeSpentInIdleOne_100us = WaitInIdleOne_100us, \
    .waitBeforeEnteringIdleTwo_100ms = WaitBeforeIdleTwo_100ms,   \
    .timeSpentInIdleTwo_100us = WaitInIdleTwo_100us
    
/** Settings data init helper */
#define CONFIG_POWER_MANAGEMENT_INIT_SETTINGS(DisableIdleTwo, DisableIdleOne, DontWakeOnTouch, DontWakeOnButton) \
    .settings = ( (DisableIdleTwo) ? PowerSetting_DisableIdleTwo : 0 ) | \
        ( (DisableIdleOne) ? PowerSetting_DisableIdleOne : 0 ) | \
        ( (DontWakeOnTouch) ? PowerSetting_DontWakeFromTouch : 0 ) | \
        ( (DontWakeOnButton) ? PowerSetting_DontWakeFromButton : 0 )

/** Configuration data default settings */
#define CONFIG_POWER_MANAGEMENT_RW_DEFAULT \
    CONFIG_POWER_MANAGEMENT_INIT_RW(100, 300, 1200, 5000),   /* 10s until Idle, 120s until sleep. Idle is 30ms pause, sleep is 500ms pause */ \
    CONFIG_POWER_MANAGEMENT_INIT_SETTINGS( false, false, false, false )

/** Bitmasks for Power Command values */
typedef enum Config_PowerMgmt_PowerCmd_t {
    PowerCmd_ForceSleep = 0x01,         /**< Force sleep mode */
    PowerCmd_CancelForceSleep = 0x02,   /**< Cancel force sleep mode */
} Config_PowerMgmt_PowerCmd_t;

/** Bitmasks for Power Setting values */
typedef enum Config_PowerMgmt_Settings_t
{
    PowerSetting_DisableIdleTwo = 0x01,
    PowerSetting_DisableIdleOne = 0x02,
    PowerSetting_DontWakeFromTouch = 0x04,
    PowerSetting_DontWakeFromButton = 0x08,
} Config_PowerMgmt_Settings_t;

/** Non-persist RAM data pertaining to a set of Power Management settings */
typedef struct {
    uint8_t     powerCommand;	/**< Send power-related command. Use @ref Config_PowerMgmt_PowerCmd_t values */
    uint8_t		reserved[3]; 	/**< Reserved for byte alignment */

} Config_PowerManagement_NonPersist_t;

#pragma pack(1)

/** Const data pertaining to a set of Power Management settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_PowerManagement_RO_t;

/** RW data pertaining to a set of Power Management settings */
typedef struct {
    uint16_t    waitBeforeEnteringIdleOne_100ms;  /**< Time, in 100 milliseconds, before entering Idle One once conditions are met. */
    uint16_t    timeSpentInIdleOne_100us;         /**< Time, in 100 microseconds, to be in Idle One mode before searching for a contact. */
    
    uint16_t    waitBeforeEnteringIdleTwo_100ms;  /**< Time, in 100 milliseconds, before entering Idle Two once conditions are met. */
    uint16_t    timeSpentInIdleTwo_100us;         /**< Time, in 100 microseconds, to be in Idle Two mode before searching for a contact. */

    uint8_t     settings;                           /**< Settings to configure power management. Use @ref Config_PowerMgmt_Settings_t values */

    uint8_t     reserved[3];                        /**< 32-bit alignment */
} Config_PowerManagement_RW_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_PowerManagement_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_PowerManagement_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_PowerManagement_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_POWER_MANAGEMENT_H__


#ifdef __cplusplus
}
#endif
