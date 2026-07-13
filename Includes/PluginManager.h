/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLUGIN_MANAGER_H__
/** @cond GUARD_MACRO */
#define __PLUGIN_MANAGER_H__ /**< Guard macro */
/** @endcond */

// Provide forward declarations of types to avoid
// circular dependencies with other include files.

/** A set of plugin function sets */
typedef struct _PluginSet_t PluginSet_t;
/** Plugin execution details */
typedef struct _PluginExecute_t PluginExecute_t;

/** Data type to pass to InterPluginCallback */
typedef void * InterPluginCallbackData_t;
/** A function to be called in between plugin processing */
typedef void (*InterPluginCallback) (InterPluginCallbackData_t pCallbackData);

#include "cmsis_os.h"
#include "Plugin.h"
#include "Sensor.h"
#include "ContactAndGestureData.h"

/** An entry in the plugin execution order array.
 *  This is used to help reduce RAM usage by keeping non-varying data
 *  stored in flash space.
 */
struct _PluginExecute_t {
    Plugin_Stage_t  stage;  /**< Stage function of plugin to call */
    uint8_t         index;  /**< Index of plugin to use. This is an index into the pluginArray */
};

/** This structure aggregates the various pieces needed to track, manage, and use
 *  plugins in a system.
 */
struct _PluginSet_t {
    const size_t                    pluginCount;            /**< The number of plugins in pluginArray */
    const Plugin_Functions_t *const *pluginArray;           /**< An array of plugin function pointer sets */
    uint8_t                         *disabledBitmaskArray;  /**< (PluginIndex / 8) is the index, (PluginIndex % 8) is the bit corresponding to the plugin */
    PluginHandle                    *pluginHandlesArray;    /**< An array of plugin handles. Size of array is equal to pluginCount. Each handle matches the plugin with the same index in pluginArray */

    const size_t                    executionOrderCount;    /**< Number of elements in executionOrderArray */
    const PluginExecute_t           *executionOrderArray;   /**< Array describing the processing execution order of the various plugin processing functions */
};

/** Initialize the plugin manager and all plugins in the set
 *  @param set A pointer to plugin data that should be initialized
 *  @param sensor A pointer to the relative sensor data
 */
osStatus PluginManager_Init(
    PluginSet_t     *set,
    Sensor_t        *sensor
    );

/** Reset all plugins in the plugin set
 *  @param set A pointer to plugin data
 */
osStatus PluginManager_Reset(
    PluginSet_t     *set
    );

/** Delete all plugins in the plugin set
 *  @param set A pointer to plugin data
 */
osStatus PluginManager_Delete(
    PluginSet_t     *set
    );

/** Process data from the given Mail queue. The wait time can be specified
 *  so this can run in a blocking manner or immediately return if there is
 *  nothing to do.
 *
 *  @param set A pointer to plugin data
 *  @param completedFrameQueue A queue to check for a complete frame
 *  @param contactData Output, on status being osOK, this is a completed contacts structure
 *  @param waitTimeMs How many milliseconds should the function wait on the completedFrameQueue
 *  @param interPluginCallback A function to be called between each plugin. Can be NULL.
 *  @param interPluginCallbackData Data value to pass into the interPluginCallback, if available.
 *  @return If osOK, then contactData has valid data in it. If osEventTimeout, then no frame
 *      data is ready yet.
 */
osStatus PluginManager_ProcessData(
    PluginSet_t     *set,
    osMailQId       completedFrameQueue,
    Contacts_t      *contactData,
    uint32_t        waitTimeMs,
    InterPluginCallback interPluginCallback,
    InterPluginCallbackData_t interPluginCallbackData
    );

#endif //__PLUGIN_MANAGER_H__


#ifdef __cplusplus
}
#endif
