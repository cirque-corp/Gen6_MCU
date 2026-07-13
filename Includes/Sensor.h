/** @file */ 
 
#ifndef __SENSOR_H__
/** @cond GUARD_MACRO */
#define __SENSOR_H__ /**< Guard macro */
/** @endcond */

// Provide forward declarations of types to avoid
// circular dependencies with other include files.

/** Data related to a sensor */
typedef struct _Sensor_t Sensor_t;

#include "CirqueApi.h"
#include "FrameManager.h"
#include "PluginManager.h"
#include "PwrMgmt.h"
#include "NFCDetect.h"

/** Data related to a sensor */
struct _Sensor_t{
    uint8_t                             instance;           /**< The sensor instance. Used to know which configuration to retrieve. (0-based) */

    FrameManager_Ctx_t                  frameReqMgr;        /**< Frame manager handle */
    const FrameManager_FunctionTable_t  *frameMgrFuncs;     /**< The frame manager functions to use for this sensor */

    PwrMgmt_Ctx_t                       *powerManager;      /**< Power managememnt handle */
    const Cirque_PwrMgmtFunctions_t     *powerMgrFuncs;     /**< The function table used for power management. */

    // Config data
    const Cirque_Settings_t             *cirqueSettings;    /**< Cirque settings structure */
    
    int16_t                             *compMatrix;        /**< Pointer to the [primary] and current comp matrix */
    uint16_t                            compMatrixSize;     /**< Length, in bytes, of the compMatrix pointer. Can be multiple matrices and the Size should reflect that. */
    
    NFCDetectData						*pNFCDetectData;	/**< Pointer to the NFCDetect data*/
};

/**
 *  @page quick_start_sensor Setting up the Sensor_t structure
 *  
 *  The @ref Sensor_t structure contains data pertaining to a single sensor in the system
 *  particularly the @ref FrameManager_FunctionTable_t to be used, the power manager, various
 *  settings, and the instance number. The instance number is typically used by components
 *  when they request their config structures via @ref Config_GetDataHeader and it references
 *  the instance the config structures were initialized with. If you only have one sensor,
 *  then just choose 0 as your instance number.
 *  
 *  The @ref Sensor_t structure is used in several initialization functions so it will need to
 *  be filled out as much as possible before being used. In particular, when initializing the
 *  @ref FrameManager_Rushmore, you need to have @ref Sensor_t.instance and @ref Sensor_t.frameMgrFuncs
 *  filled out. The return value of the Init function (@ref FrameManager_Rushmore_Init) is then saved in @ref Sensor_t.frameReqMgr.
 *  @snippet FrameManager_RushmoreTest.c setup sensor fields
 *  @snippet FrameManager_RushmoreTest.c init frame manager
 */

#endif //__SENSOR_H__
