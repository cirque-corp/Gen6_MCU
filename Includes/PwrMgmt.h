/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __POWER_MANAGEMENT_H__
/** @cond GUARD_MACRO */
#define __POWER_MANAGEMENT_H__ /**< Guard macro */
/** @endcond */

#include "cmsis_os.h"
#include "CirqueApi.h"

/** Power management states */
typedef enum
{
    pwr_active,     /**< Full speed */
    pwr_idle,       /**< Low latency power savings */
    pwr_deep,       /**< High latency, high power savings */
    pwr_to_active,
    pwr_to_idle,
    pwr_to_deep,
    pwr_error,
}PwrMgmt_State_t;

// Forward declaration of ctx structure
/** Power management context handle */
typedef struct _PwrMgmt_Ctx_t PwrMgmt_Ctx_t;

/** Function which is registered with the power manager for state transitions.
 *  
 *  All notify functions must handle the case where it is called to transition
 *  to the same state 2 or more times. On the second and subsequent calls, no
 *  extra work should be done but simply return with successful status.
 *  
 *  @param power The handle returned from PwrMgmt_Init_t()
 *  @param state Power state that is being transitioned to
 *  @param data Optional extra data item passed in when registering for notifications
 */
typedef
osStatus (*PwrMgmt_Notify_t)(
    PwrMgmt_Ctx_t       *power,
    PwrMgmt_State_t     state,
    void                *data
);




/** Initialize a power management instance
 *  
 *  @param maxNotifyRegistration Max number of components that will register for notifications.
 *  @return A handle to be used is further PwrMgmt_* functions
 */
typedef
PwrMgmt_Ctx_t *
(*PwrMgmt_Init_t)(
    uint8_t         maxNotifyRegistration
    );

/** De-initialize a power management instance
 *
 *  @param power handle returned from PwrMgmt_Init_t()
 */
typedef
void
(*PwrMgmt_Deinit_t)(
    PwrMgmt_Ctx_t   *power
    );

/** Register for power management transition events
 *  
 *  @param power handle returned from PwrMgmt_Init_t()
 *  @param notify Function to call when a state transition occurs
 *  @param data Optional extra data to pass to notification function
 *  @return status of operation
 */
typedef
osStatus
(*PwrMgmt_RegisterForTransitions_t)(
    PwrMgmt_Ctx_t       *power,
    PwrMgmt_Notify_t    notify,
    void                *data
    );

/** Delays transition to any suspend state
 *  
 *  @param power handle returned from PwrMgmt_Init_t()
 *  @return status of operation
 */
typedef
osStatus
(*PwrMgmt_DontSuspend_t)(
    PwrMgmt_Ctx_t       *power
    );

/** Delays transition to low power suspend state
 *  
 *  @param power handle returned from PwrMgmt_Init_t()
 *  @return status of operation
 */
typedef
osStatus
(*PwrMgmt_DontSuspendLowPower_t)(
    PwrMgmt_Ctx_t       *power
    );

/** Get the system's current power state
 *  
 *  @param power handle returned from PwrMgmt_Init_t()
 *  @return Current power state
 */
typedef
PwrMgmt_State_t
(*PwrMgmt_GetCurrentState_t)(
    PwrMgmt_Ctx_t       *power
    );

/** Periodic call to process power state transitions
 *  
 *  The main loop or thread will call this function periodically
 *  to give power management the chance to evaluate whether or not
 *  to transition to supend. If it does decide to suspend, it will
 *  transition registered components, start a wake timer, and call
 *  the HW layer to put the system into the appropriate suspend state.
 *  
 *  @param power handle returned from PwrMgmt_Init_t()
 *  @return status of operation
 */
typedef
osStatus
(*PwrMgmt_CheckForUpdate_t)(
    PwrMgmt_Ctx_t       *power
    );

/** Transition system to the specified power state
 *  
 *  @param power handle returned from PwrMgmt_Init_t()
 *  @param state New requested power state
 *  @return status of operation
 */
typedef
osStatus
(*PwrMgmt_TransitionTo_t)(
    PwrMgmt_Ctx_t       *power,
    PwrMgmt_State_t     state
    );


/** Set of power management function pointers */
struct _Cirque_PwrMgmtFunctions_t
{
    PwrMgmt_Init_t                      Init;                   /**< Initialize power management */
    PwrMgmt_Deinit_t                    Deinit;                 /**< Delete power management */
    PwrMgmt_RegisterForTransitions_t    RegisterForTransitions; /**< Register callback for power transitions */
    PwrMgmt_DontSuspend_t               DontSuspend;            /**< Don't go into suspend */
    PwrMgmt_DontSuspendLowPower_t       DontSuspendLowPower;    /**< Don't go into low power suspend */
    PwrMgmt_GetCurrentState_t           GetCurrentState;        /**< Get current power state */
    PwrMgmt_CheckForUpdate_t            CheckForUpdate;         /**< Periodic call to advance power management state machine */
    PwrMgmt_TransitionTo_t              TransitionTo;           /**< Transition to power state */
};

#endif //__POWER_MANAGEMENT_H__


#ifdef __cplusplus
}
#endif
