/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CIRQUE_POWER_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_POWER_API_H__ /**< Guard macro */
/** @endcond */

/**
 *  @example CRQ_PowerApi_Null.c An empty implementation. This could be used as a starting point
 *  for a new implementation.
 */

#include <stdint.h>
#include "CirqueApi.h"

/** A HW layer function call to put the system into a sleep state
*  that saves power but can quickly be exited from and return to
*  normal operation.
*
*  The system must be resume due to interrupts such as the AFE or
*  at the expiration of a timer set to maxSleepTimeInUs
*  @param maxSleepTimeInUs Timer value to wake up the system
*/
typedef void (*CRQ_PowerSuspendCPU_t)(uint32_t maxSleepTimeInUs);

/** Functions forming the Power API set */
typedef struct {
	CRQ_PowerSuspendCPU_t    SuspendCPU_Normal;   /**< Put CPU into suspend mode */
	CRQ_PowerSuspendCPU_t    SuspendCPU_LowPower; /**< Put CPU into deep suspend mode */
}CRQ_PowerFunctions_t;

/** Project-defined API function set */
extern const CRQ_PowerFunctions_t * CONST_API Cirque_PowerApi;

#endif  //__CIRQUE_POWER_API_H__


#ifdef __cplusplus
}
#endif
