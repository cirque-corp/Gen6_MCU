/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLUGIN_H__
/** @cond GUARD_MACRO */
#define __PLUGIN_H__ /**< Guard macro */
/** @endcond */

// Provide forward declarations of types to avoid
// circular dependencies with other include files.

/** Plugin context handle */
typedef void * PluginHandle;
/** Plugin function table */
typedef struct _Plugin_Functions Plugin_Functions_t;
/** Plugin processing stages */
typedef enum {
    PluginStage_FrameProcess,
    PluginStage_ContactExtract,
    PluginStage_ContactProcess,
    PluginStage_ContactTranslate
} Plugin_Stage_t;

#include "cmsis_os.h"
#include "FrameManager.h"
#include "ContactAndGestureData.h"
#include "Sensor.h"

/** Initializes a plugin and returns a handle that will be used on subsequent
 *  calls to the reset and process functions.
 *  @param Sensor structure
 */
typedef
PluginHandle(*InitPlugin_t)(
    Sensor_t        *sensor
);

/** Resets any data related to this plugin.
 *  @param handle Instance to initialized plugin
 */
typedef
void(*ResetPlugin_t)(
    PluginHandle    handle
);

/** Frees any memory allocated by plugin.
 *  @param handle Instance to initialized plugin
 */
typedef
void(*DeletePlugin_t)(
    PluginHandle    *handle
);


/** Frame processing plugins will take in a frameRequest structure and modify
 *  its contents, typically the data in the AllocatedPool, to perform its function.
 *  
 *  Note: A plugin should only free allocated memory if replacing it. The
 *  PluginManager will free all memory pool data when needed.
 *
 *  @param handle Instance to initialized plugin
 *  @param frameRequest Acts as both Input and Output. Subsequent Frame Plugins will get
 *      the frameRequest structure, so plugins will build on each other.
*/
typedef
osStatus(*FrameProcessorPlugin_t)(
    PluginHandle            handle,
    FrameManager_Request_t  *frameRequest
);

/** Contact Extraction will take in the processed frameRequest structure, not
 *  modifying it, and will output a Contact extraction structure. Typically, there
 *  will only be one ContactExtractor plugin.
 *  
 *  @param handle Instance to initialized plugin
 *  @param frameRequest Post-processed frame data.
 *  @param contactData data representing extracted Contact data from Frame data.
 */
typedef
osStatus(*ContactExtractorPlugin_t)(
    PluginHandle                    handle,
    const FrameManager_Request_t    *frameRequest,
    Contacts_t                      *contactData
);

/** Contact processor will apply filters to the contact data and process gestures.
 *
 *  @param handle Instance to initialized plugin
 *  @param contactData Extracted contact data ready for filters and gesture processing
 *  @param frameRequest Post-processed frame data. Used as a reference if needed.
 */
typedef
osStatus(*ContactProcessorPlugin_t)(
    PluginHandle                    handle,
    Contacts_t                      *contactData,
    const FrameManager_Request_t    *frameRequest
);

/** Translates the coordinates in contactData to the user's scale.
 *  
 *  @param handle Instance to initialized plugin
 *  @param contactData Acts as both input and output. The translator will simply
 *      modify the coordinate values within contactData and return.
 */
typedef
osStatus(*CoordinateTranslatePlugin_t)(
    PluginHandle    handle,
    Contacts_t      *contactData
);




/** Function pointers containing all plugin actions. */
struct _Plugin_Functions {
    InitPlugin_t                Init;               /**< Initialize plugin */
    ResetPlugin_t               Reset;              /**< Reset plugin's state */
    DeletePlugin_t              Delete;             /**< Delete a plugin instance */
    FrameProcessorPlugin_t      FrameProcess;       /**< Process frame data */
    ContactExtractorPlugin_t    ContactExtract;     /**< Extract contacts from frame data */
    ContactProcessorPlugin_t    ContactProcess;     /**< Process contacts */
    CoordinateTranslatePlugin_t ContactTranslate;   /**< Translate contacts */
};


// Default implementations

/** Default Reset function
 *  @param handle An initialized plugin handle
 */
void Plugin_NullReset( PluginHandle handle );


/** Default Delete function for non-heap-allocated handle
 *  @param handle Pointer to an initialized plugin handle
 */
void Plugin_NullDelete( PluginHandle *handle );

/** Default Delete function for heap-allocated handle
 *  @param handle Pointer to an initialized plugin handle
 */
void Plugin_HeapFreeDelete( PluginHandle *handle );


#endif //__PLUGIN_H__


#ifdef __cplusplus
}
#endif
