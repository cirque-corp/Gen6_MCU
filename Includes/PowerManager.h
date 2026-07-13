/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __POWER_MANAGER_H__
/** @cond GUARD_MACRO */
#define __POWER_MANAGER_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include "Config_PowerManagement.h"

/** Type of power states */
typedef enum PowerState_t
{
    PowerState_ToSuspend,         /**< Try to get to a suspend state */
    PowerState_ToSuspendLowPower, /**< System is going to low power suspend state */
} PowerState_t;

#endif //__POWER_MANAGER_H__

/** Init the power manager state information
 *  @param maxSuspendTimeUs The max time to spend with the CPU suspended. Is also the default suspend time.
 *  @param configNonPersist Pointer to the Power Management NonPersist structure
 */
void PowerManager_Init( uint32_t maxSuspendTimeUs, Config_PowerManagement_NonPersist_t *configNonPersist );

/** Process power management state */
void PowerManager_Process( void );

/** Retrieve the current power state
 *  @return The current power state
 */
PowerState_t PowerManager_GetState( void );

/** Inform PowerManager not to Idle this iteration */
void PowerManager_CantSuspend( void );

/** Inform PowerManager not to Suspend this iteration */
void PowerManager_CantSuspendLowPower( void );

/** Inform PowerManager that if it suspends, it should wake up at given timestamp
 *  @param wakeupTimestamp A timestamp value (in us) by which to wake up, obtained from @ref Cirque_GetTimestampUs
 */
void PowerManager_SuspendUntil( uint32_t wakeupTimestamp );

/** Inform PowerManager that if it suspends in a low power mode, it should wake up at given timestamp
 *  @param wakeupTimestamp A timestamp value (in us) by which to wake up, obtained from @ref Cirque_GetTimestampUs
 */
void PowerManager_SuspendLowPowerUntil( uint32_t wakeupTimestamp );

/** Force the system into sleep mode */
void PowerManager_ForceSleep( void );

/** Cancel the force sleep mode */
void PowerManager_CancelForceSleep( void );

/** Check if force sleep mode is active */
bool PowerManager_IsForceSleep( void );

#ifdef __cplusplus
}
#endif
