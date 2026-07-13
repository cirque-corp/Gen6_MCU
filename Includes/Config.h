/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_H__
/** @cond GUARD_MACRO */
#define __CONFIG_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "cmsis_os.h"
#include "Sensor.h"
#include "HidHandler_ExtendedAccess.h"
#include "CirqueAPI.h"
#include "Utils.h"
#include "Config_Types.h"
#include "Config_SysInfo.h"

#if !defined(DISABLE_CONFIG_SAVE) && !defined(CONFIG_CAN_PERSIST)
/** Default state is to be able to persist config */
#define CONFIG_CAN_PERSIST (1)
#endif

/** Initialize a config structure
 *  @param readOnlySetHeader A pointer to the ConfigSetHeader_t value in your project's
 *         main config structure. This should have pointers to any read-write config
 *         variables if they exist
 *  @param GlobalRWSetHeader Pointer to RAM where the global config set header for RW config data should be.
 *  @param FactorySetHeader Pointer to the factory config set header for RW config data.
 *  @param sysInfoRO Pointer to the read-only SysInfo structure.
 *
 *  @ref quick_start_config
 */
osStatus Config_Initialize(const ConfigSetHeader_t *readOnlySetHeader, ConfigSetHeader_t *GlobalRWSetHeader, const ConfigSetHeader_t *FactorySetHeader, const Config_SysInfo_RO_t *sysInfoRO );

/** Initialize a config structure without RW restore
 *  @param readOnlySetHeader A pointer to the ConfigSetHeader_t value in your project's
 *         main config structure. This should have pointers to any read-write config
 *         variables if they exist
 *  @param GlobalRWSetHeader Pointer to RAM where the global config set header for RW config data should be.
 *  @param FactorySetHeader Pointer to the factory config set header for RW config data.
 *  @param sysInfoRO Pointer to the read-only SysInfo structure.
 *
 *  @ref quick_start_config
 */
osStatus Config_Initialize__No_RW_Restore(const ConfigSetHeader_t *readOnlySetHeader, ConfigSetHeader_t *GlobalRWSetHeader, const ConfigSetHeader_t *FactorySetHeader, const Config_SysInfo_RO_t *sysInfoRO );


/** Get the config data header of the requested baseAddress
 *  @param address Address that should match the config data. Use CONFIG_EXT_ADDRESS() to generate
 *  @return A pointer to the ConfigDataHeader_t requested or NULL if none found.
 */
const ConfigDataHeader_t * Config_GetDataHeader(uint32_t address);

#if (CONFIG_CAN_PERSIST == 1)
/** Save all RW data to persistent storage
 *  @return True if success, otherwise false.
 */
bool Config_Save( void );

/** Restore all RW data from persistent storage
 *  @return True if success, otherwise false.
 */
bool Config_Restore( void );
#endif

/** Restore all RW data from factory settings
 *  @return True if success, otherwise false.
 */
bool Config_RestoreFactorySettings( void );

/** Process config-related commands in SysInfo structure
 */
void Config_ProcessCommands( void );

/** Prototype for RW RAM notify callback function */
typedef void(*RWRamNotifyCallback)(void*, uint32_t, uint16_t);

/** Set the notification callback and context for RW Write events
 *  @param NotifyCallback function to call on RW RAM write
 *  @param pNotifyCallbackContext context pointer passed to RWRamNotifyCallback
 */
void Config_SetRWRamWriteNotify( RWRamNotifyCallback NotifyCallback, void* pNotifyCallbackContext );

/** The callback function to be registered with the Extended Access HID handler
 * 
 *  This must properly handle all Hid_RequestType_t values. If one type is not
 *  applicable, return an error without altering data or size.
 *
 *  @param sensor A pointer to the sensor object associated with this HID instance.
 *  @param requestType The Request type
 *  @param data Data of the transaction
 *  @param size A pointer to the size of data
 *  @param responseData A buffer to put response data into and the length of the
 *      response buffer. On return the length of valid data.
 */
osStatus Config_ExtAccessTopLevelHandler(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );

#endif //__CONFIG_H__

/**
 *  @page quick_start_config Implementing Configuration data
 *  The configuration data structures act as a central location to manage various settings
 *  used by @ref FrameManager_FunctionTable_t or @ref Plugin_Functions_t objects. It provides for separate
 *  read-only data and read-write data that can be stored separately and provide a minimal
 *  burden on RAM resources.
 *  
 *  The configuration system is initialized by calling @ref Config_Initialize and by giving it a
 *  pointer to the @ref ConfigSetHeader_t that should be at the start of your read-only config
 *  structure. Here is an example of structured read-only and read-write data. 
 *  @snippet ConfigTest.c global data structures
 *  @note You can notice in the example above that a read-write structure is not required, but there must be
 *  a read-only structure for every component that wants to store data in the config structure.
 *  
 *  The example component structures are like those for actual components such as @ref Config_Plugin_Comp_RO_t,
 *  @ref Config_Plugin_Comp_RW_t, @ref Config_Sensor_Rushmore_RO_t, and @ref Config_Sensor_Rushmore_RW_t
 *  @note Just the read-only structures need to be packed together in order for the data to be parsed correctly
 *  by @ref Config_Initialize. It may be helpful to have the read-write structures together if it is desireable
 *  to save off configuration settings that differ from the default.
 *  
 *  Next, you'll need to initialize each structure. There are helper macros like @ref INIT_READ_WRITE_CFG_SET_HEADER
 *  and @ref INIT_READ_ONLY_CFG_SET_HEADER to setup the @ref ConfigSetHeader_t structures in both ExampleGlobal
 *  structures. Most real components also have helper macros to initialize their headers and some of their settings
 *  as well, like @ref CONFIG_PLUGIN_COMP_INIT_HEADER and @ref CONFIG_PLUGIN_COMP_INIT_ENABLE_FLAGS.
 *  @snippet ConfigTest.c global data init
 *  
 *  Once you have your data setup, you just need to call @ref Config_Initialize when your system starts up.
 *  @snippet ConfigTest.c call init
 */

#ifdef __cplusplus
}
#endif
