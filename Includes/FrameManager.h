/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __FRAME_MANAGER_H__
/** @cond GUARD_MACRO */
#define __FRAME_MANAGER_H__ /**< Guard macro */
/** @endcond */

/** Frame types to be requested */
typedef enum
{
    FrameType_FullMeas,
    FrameType_FullAndNoiseMeas,
    FrameType_CompensationMeas,
    FrameType_IdleMeas,
    FrameType_NoiseMeas,
    FrameType_EnterLowPower,
    FrameType_Calibration,
    FrameType_Off,
    FrameType_Exit,
    FrameType_Wait,                     /**< Used to test priority Push */
} FrameManager_FrameType_t;

/** Measurement stages */
typedef enum {
    MeasStage_NothingInProgress,            /**< AFE is idle */
    MeasStage_MeasurementInProgress,        /**< AFE is currently gathering frame data */
    MeasStage_MeasurementNeedProcessing,    /**< AFE has finished gathering data and needs it to be processed */
    MeasStage_Abort,                        /**< AFE needs to immediately stop the current frame request and*/
} MeasurementStage_t;

/** Structure to handle multiple @glossary{AFE} configurations */
typedef struct _FrameManager_AdcConfig_t FrameManager_AdcConfig_t;
/** Frame request structure */
typedef struct _FrameManager_Request_t FrameManager_Request_t;
/** Frame Manager context handle */
typedef void * FrameManager_Ctx_t;


#include "cmsis_os.h"


/** A function to handle interrupts from the AFE
 *  @param argument An argument to be defined by implementation
 */
typedef void(*FrameManager_Isr_t) (void *argument);

/** Deinitialize a FrameManager instance
 *  @param handle An initialized handle
 */
typedef osStatus(*FrameManager_Deinit_t)(FrameManager_Ctx_t *handle);

/** Get memory for submitting a frame request
 *  @param handle An initialized handle
 *  @return NULL if error, non-NULL if success
 */
typedef FrameManager_Request_t * (*FrameManager_GetMemory_t)(FrameManager_Ctx_t handle);

/** Push a frame request to the FrameManager
 *  @param handle An initialized handle
 *  @param request A pointer to a frame request structure that has been filled out.
 *                 Memory for this should be allocated using FrameManager_GetMemory_t
 */
typedef osStatus(*FrameManager_Push_t)(FrameManager_Ctx_t handle, FrameManager_Request_t *request);

/** Push a frame request to the FrameManager at the front of the queue
 *  @param handle An initialized handle
 *  @param request A pointer to a frame request structure that has been filled out.
 *                 Memory for this should be allocated using FrameManager_GetMemory_t
 */
typedef osStatus(*FrameManager_PushPriority_t)(FrameManager_Ctx_t handle, FrameManager_Request_t *request);

/** Push a frame request to the FrameManager at the front of the queue and abort the current frame.
 *  @param handle An initialized handle
 *  @param request A pointer to a frame request structure that has been filled out.
 *                 Memory for this should be allocated using FrameManager_GetMemory_t
 */
typedef osStatus(*FrameManager_PushUrgent_t)(FrameManager_Ctx_t handle, FrameManager_Request_t *request);

/** Setup any gathered data to be processed and start the next frame.
 *
 *  This performs the actions of FrameManager_CheckForPendingData_t and
 *  FrameManager_CheckForNextFrameRequest_t, in that order. If the operations can be
 *  done together, this function is more convienient.
 *
 *  @param handle An initialized handle
 */
typedef osStatus(*FrameManager_CheckForWork_t)(FrameManager_Ctx_t handle);

/** Check for any gathered data and set it up to be processed.
 *
 *  This function and FrameManager_CheckForNextFrameRequest_t are separated out for system architectures that
 *  don't work well with the standard while(1) loop that checks and advances the status of each component.
 *
 *  @param handle An initialized handle
 *  @param wasTherePendingData A return boolean to show if any frame request was completed and set up to be processed.
 */
typedef osStatus(*FrameManager_CheckForPendingData_t)(FrameManager_Ctx_t handle, bool *wasTherePendingData);

/** Check if the AFE is not busy and setup the next frame request to start gathering data.
 *
 *  This function and FrameManager_CheckForPendingData_t are separated out for system architectures that
 *  don't work well with the standard while(1) loop that checks and advances the status of each component.
 *
 *  @param handle An initialized handle
 */
typedef osStatus(*FrameManager_CheckForNextFrameRequest_t)(FrameManager_Ctx_t handle);

/** Callback function to call before starting a frame of measurements
 *  
 *  @param request Frame Request structure being acted upon
 */
typedef void(*FrameManager_MeasPreCall_t)(FrameManager_Request_t *request );


/** Functions that make up a Frame Manager */
typedef struct
{
    FrameManager_Deinit_t                       Deinit;                     /**< Delete Frame Manager instance */
    FrameManager_GetMemory_t                    GetRequestMemory;           /**< Get Frame Request structure */
    FrameManager_Push_t                         Push;                       /**< Push a request to the FrameManager's queue */
    FrameManager_PushPriority_t                 PushPriority;               /**< Push a request to the front of the FrameManager's queue */
    FrameManager_PushUrgent_t                   PushUrgent;                 /**< Stop current request and start this one. */
    FrameManager_CheckForWork_t                 CheckForWork;               /**< Check for completed frames and start the next one */
    FrameManager_CheckForPendingData_t          CheckForPendingData;        /**< Check for completed frames */
    FrameManager_CheckForNextFrameRequest_t     CheckForNextFrameRequest;   /**< Start the next frame if possible */
} FrameManager_FunctionTable_t;


#include "PatternGen.h"
#include "CRQ_AfeDataReadyApi.h"
#include "PwrMgmt.h"
#include "Sensor.h"

/** Structure to handle multiple @glossary{AFE} configurations */
struct _FrameManager_AdcConfig_t
{
    uint8_t     adcConfigCount;     /**< The total number of configs in adcConfigs */
    uint8_t     requestedIndex;     /**< The index of adcConfigs to use */
    void        *adcConfigs;        /**< An array of ADC Config sets. The type is dereferenced based on AFE type */
};

/** Frame request structure */
struct _FrameManager_Request_t
{
    FrameManager_FrameType_t    type;               /**< The type of frame being requested */
    bool                        repeat;             /**< When this is completed, should the FrameManager push it back into the queue? */
    bool                        randomOrder;        /**< Randomizes the order of patterns requested by the FrameManager */
    const PatternGenFuncTable_t *patternFunc;       /**< PatternGen function set for this request */
    PatternGenHandle_t          pattern;            /**< The PatternGen instance handle to use with patternFunc calls */
    osPoolId                    dataPool;           /**< Pool item size must be big enough for the given frame type */
    void                        *dataBuffer;        /**< This can be NULL when pushed, but must be returned to pool once processing is finished */
    osMailQId                   processQueue;       /**< The FrameRequest should be submitted to this queue when ready for processing */
    uint32_t                    timestamp;          /**< Timestamp, in micro-seconds, of when the measurement finished */
    void                        *extraData;         /**< Data to be carried around with request. Can be used to extend features. */
    FrameManager_AdcConfig_t    adcConfig;          /**< Configuration setting to be applied before patterns are run */
    FrameManager_MeasPreCall_t  measPreCallFunc;    /**< Optional function to be called before starting a frame's measurements */
    void                        *calibration;       /**< An AFE-specific structure to be used for extra calibration settings. */
    bool                        isNoisy;            /**< A boolean to indicate whether or not the contained data is noisy */
};


#endif //__FRAME_MANAGER_H__

/**
 *  @page quick_start_frame_manager Setting up a Frame Manager
 *  
 *  The frame manager is responsible for taking in frame requests and communicating with the
 *  sensor chip in order to get the measurement data back. Once the frame manager is initialized,
 *  like the example below using @ref FrameManager_Rushmore, you can submit @ref FrameManager_Request_t
 *  structures. See @subpage quick_start_frame_manager_request for more details.
 *  
 *  @snippet FrameManager_RushmoreTest.c include rushmore frame manager header
 *  @snippet FrameManager_RushmoreTest.c setup sensor fields
 *  @snippet FrameManager_RushmoreTest.c init frame manager
 *  
 *  @note If you implement a @ref FrameManager_FunctionTable_t, you may get a missing symbol
 *  linker error for something like @ref Cirque_AfeDrApi or @ref Cirque_SpiExchangeBytes. It
 *  means that the frame manager you are using requires those hardware API functions to be
 *  implemented. Please refer to the respective APIs to resolve the error.
 */
 
 /**
  *  @page quick_start_frame_manager_request How to send a measurement request
  *  
  *  
  */

#ifdef __cplusplus
}
#endif
