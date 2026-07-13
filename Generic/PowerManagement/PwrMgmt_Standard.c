#include "PwrMgmt_Standard.h"
#include "CirqueApi.h"
#include "Utils.h"
#include <stddef.h>
#include <string.h>
#include "Config_PowerManagement.h"
#include "CRQ_TimestampApi.h"
#include "CRQ_PowerApi.h"

typedef struct
{
    PwrMgmt_Notify_t    Notify;
    void                *data;
} PwrMgmt_NotifyNode_t;

struct _PwrMgmt_Ctx_t
{
    Config_PowerManagement_RW_t *configRW;          /**< Configuration data for power management */
    uint32_t                lastTimestamp;          /**< Timestamp taken, in us, the last time update was called */
    uint32_t                suspendTimeout;         /**< A countdown value, after which it is OK to suspend */
    uint32_t                suspendLowPowerTimeout; /**< A countdown value, after which it is OK to supend with low power */
    PwrMgmt_State_t         currentState;           /**< The current power state of the system */
    bool                    noSuspend:1;            /**< A flag which is checked periodically that shows if components need to remain active for a bit longer */
    bool                    noSuspendLowPower:1;    /**< A flag which is checked periodically that shows if components need to stay out of supsend for a bit longer */
    uint8_t                 notifyMax;              /**< The maximum available places in notifyList */
    uint8_t                 notifyCount;            /**< The current number of items in notifyList */
    PwrMgmt_NotifyNode_t    notifyList[];           /**< The head of the list of PwrMgmt_NotifyNode_t structures. */
};


/************* Forward Declarations **********/
static PwrMgmt_Ctx_t * Init(
    uint8_t         maxNotifyRegistration
    );
static void Deinit(
    PwrMgmt_Ctx_t       *power
    );
static osStatus RegisterForTransitions(
    PwrMgmt_Ctx_t       *power,
    PwrMgmt_Notify_t    notify,
    void                *data
    );
static osStatus DontSuspend(
    PwrMgmt_Ctx_t       *power
    );
static osStatus DontSuspendLowPower(
    PwrMgmt_Ctx_t       *power
    );
static PwrMgmt_State_t GetCurrentState(
    PwrMgmt_Ctx_t       *power
    );
static osStatus CheckForUpdate(
    PwrMgmt_Ctx_t       *power
    );
static osStatus TransitionTo(
    PwrMgmt_Ctx_t       *power,
    PwrMgmt_State_t     state
    );
/*********************************************/


/************* Helper functions **************/
static void UpdateSuspendCount(PwrMgmt_Ctx_t *power);
static PwrMgmt_State_t GetDeepestSuspendState(PwrMgmt_Ctx_t *power);
/*********************************************/


static PwrMgmt_Ctx_t *
Init(
    uint8_t         maxNotifyRegistration
    )
{
    PwrMgmt_Ctx_t   *power;
    size_t          structureSize;
    ConfigDataHeader_t const    *config;

    config = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_PowerManagement, 0));
    if ((config == NULL) ||
        (config->rwData == NULL) ||
        (config->rwLength == 0))
    {
        return NULL;
    }

    structureSize = sizeof(*power) + (maxNotifyRegistration * sizeof(power->notifyList[0]));

    power = (PwrMgmt_Ctx_t*)osAllocMemory(structureSize);
    if (power == NULL) return NULL;

    // Initialize structure members
    memset(power, 0, structureSize);
    power->currentState = pwr_active;
    power->noSuspend = true;
    power->noSuspendLowPower = true;
    power->configRW = (Config_PowerManagement_RW_t*)config->rwData;
    power->suspendTimeout = power->configRW->waitBeforeEnteringIdleOne_100ms * ( 100U * 1000U );
    power->suspendLowPowerTimeout = power->configRW->waitBeforeEnteringIdleTwo_100ms * ( 100U * 1000U );
    power->notifyMax = maxNotifyRegistration;


    return power;
}

static void
Deinit(
    PwrMgmt_Ctx_t   *power
    )
{
    if (power != NULL)
    {
        // Free general structure memory
        osFreeMemory(power);
    }
}

static osStatus
RegisterForTransitions(
    PwrMgmt_Ctx_t       *power,
    PwrMgmt_Notify_t    notify,
    void                *data
    )
{
    if ((power == NULL) ||
        (notify == NULL)
        )
    {
        return osErrorParameter;
    }

    // Check for available space
    if (power->notifyCount >= power->notifyMax)
    {
        return osErrorNoMemory;
    }

    // Register function and data
    power->notifyList[power->notifyCount].Notify = notify;
    power->notifyList[power->notifyCount].data = data;
    ++power->notifyCount;

    return osOK;
}

static osStatus
DontSuspend(
    PwrMgmt_Ctx_t       *power
    )
{
    if (power == NULL) return osErrorParameter;

    power->noSuspend = true;
    power->noSuspendLowPower = true;

    return osOK;
}

static osStatus
DontSuspendLowPower(
    PwrMgmt_Ctx_t       *power
    )
{
    if (power == NULL) return osErrorParameter;

    power->noSuspendLowPower = true;

    return osOK;
}

static PwrMgmt_State_t
GetCurrentState(
    PwrMgmt_Ctx_t       *power
    )
{
    if (power == NULL) return pwr_error;

    return power->currentState;
}

static osStatus
CheckForUpdate(
    PwrMgmt_Ctx_t       *power
    )
{
    osStatus            status = osOK;
    PwrMgmt_State_t     lowestPossibleState;

    if (power == NULL) return osErrorParameter;

    UpdateSuspendCount(power);

    lowestPossibleState = GetDeepestSuspendState(power);

    if (power->currentState != lowestPossibleState)
    {
        status = TransitionTo(power, lowestPossibleState);
    }

    // Call HW routines to affect power state change
    if (status == osOK)
    {
        if (lowestPossibleState == pwr_active)
        {
            // Nothing to do here
        }
        else if (lowestPossibleState == pwr_idle)
        {
            // Call HW-layer suspend routine
            Cirque_PowerApi->SuspendCPU_Normal(power->configRW->timeSpentInIdleOne_100us * 100U);
        }
        else if (lowestPossibleState == pwr_deep)
        {
            // Call HW-layer low power suspend routine
            Cirque_PowerApi->SuspendCPU_LowPower(power->configRW->timeSpentInIdleTwo_100us * 100U);

            // After returning from SuspendCPU_LowPower(), set the system to idle
            // in order to allow components a chance to run
            status = TransitionTo(power, pwr_idle);
        }
    }

    return status;
}

/** Transition system to the specified power state

@param power handle returned from Init()
@param state New requested power state
@return status of operation
*/
static osStatus
TransitionTo(
    PwrMgmt_Ctx_t   *power,
    PwrMgmt_State_t state
    )
{
    size_t      i;
    osStatus    status = osOK;

    for (i = 0; i < power->notifyCount; ++i)
    {
        status = power->notifyList[i].Notify(power, state, power->notifyList[i].data);
        if (status != osOK) break;
    }

    if (status == osOK)
    {
        power->currentState = state;
    }

    return status;
}



/************* Helper functions **************/

static void UpdateSuspendCount(PwrMgmt_Ctx_t *power)
{
    uint32_t    timestamp = Cirque_GetTimestampUs();
    uint32_t    timeSinceLastUpdate = timestamp - power->lastTimestamp;
    
    power->lastTimestamp = timestamp;

    if (power->noSuspend == true)
    {
        power->noSuspend = false;
        power->suspendTimeout = power->configRW->waitBeforeEnteringIdleOne_100ms * ( 100U * 1000U );
    }
    else
    {
        if (power->suspendTimeout >= timeSinceLastUpdate)
            power->suspendTimeout -= timeSinceLastUpdate;
        else
            power->suspendTimeout = 0;
    }

    if (power->noSuspendLowPower == true)
    {
        power->noSuspendLowPower = false;
        power->suspendLowPowerTimeout = power->configRW->waitBeforeEnteringIdleTwo_100ms * ( 100U * 1000U );
    }
    else
    {
        if (power->suspendLowPowerTimeout >= timeSinceLastUpdate)
            power->suspendLowPowerTimeout -= timeSinceLastUpdate;
        else
            power->suspendLowPowerTimeout = 0;
    }
}

static PwrMgmt_State_t GetDeepestSuspendState(PwrMgmt_Ctx_t *power)
{
    // Progressively check sleep states.
    // If we can't enter one, then we can't enter any state deeper than it as well.
    if (power->suspendTimeout > 0)
    {
        return pwr_active;
    }
    else if (power->suspendLowPowerTimeout > 0)
    {
        return pwr_idle;
    }
    else
    {
        return pwr_deep;
    }
}

const Cirque_PwrMgmtFunctions_t PwrMgmt_Standard = 
{
    .Init                       = Init,
    .Deinit                     = Deinit,
    .RegisterForTransitions     = RegisterForTransitions,
    .DontSuspend                = DontSuspend,
    .DontSuspendLowPower        = DontSuspendLowPower,
    .GetCurrentState            = GetCurrentState,
    .CheckForUpdate             = CheckForUpdate,
    .TransitionTo               = TransitionTo,
};
