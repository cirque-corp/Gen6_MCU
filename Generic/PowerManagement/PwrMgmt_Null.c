#include "PwrMgmt_Null.h"


/************* Forward Declarations **********/
static PwrMgmt_Ctx_t * Init(
    uint8_t         maxNotifyRegistration
    );
static PwrMgmt_State_t GetCurrentState(
    PwrMgmt_Ctx_t   *power
    );
static osStatus VoidFunction(void);
/*********************************************/


static PwrMgmt_Ctx_t *
Init(
    uint8_t         maxNotifyRegistration
    )
{
    (void)maxNotifyRegistration;
    return (PwrMgmt_Ctx_t*)1;
}

static osStatus VoidFunction(void)
{
    return osOK;
}

static PwrMgmt_State_t
GetCurrentState(
    PwrMgmt_Ctx_t       *power
    )
{
    (void)power;
    return pwr_active;
}

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"
#endif
const Cirque_PwrMgmtFunctions_t     PwrMgmt_Null =
{
    .Init                       = Init,
    .Deinit                     = (PwrMgmt_Deinit_t)VoidFunction,
    .RegisterForTransitions     = (PwrMgmt_RegisterForTransitions_t)VoidFunction,
    .DontSuspend                = (PwrMgmt_DontSuspend_t)VoidFunction,
    .DontSuspendLowPower        = (PwrMgmt_DontSuspendLowPower_t)VoidFunction,
    .GetCurrentState            = GetCurrentState,
    .CheckForUpdate             = (PwrMgmt_CheckForUpdate_t)VoidFunction,
    .TransitionTo               = (PwrMgmt_TransitionTo_t)VoidFunction,
};
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
