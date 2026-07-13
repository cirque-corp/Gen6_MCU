/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CIRQUE_DELAY_CALLBACK_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_DELAY_CALLBACK_API_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

/** Function type definition for use in the Cirque_DelayCallback function */
typedef void (*CRQ_DelayCallbackFunc_t)(void *context, void *data);

#if (DELAY_CALLBACK == 1)

#define DELAY_CALLBACK_MAX_TIME_US (60 * 1000 * 1000)

void Cirque_DelayCallback_PowerManagementCheck(void);

/** Issue a function callback after a specified amount of time
 * @param function Function pointer to call when time expires
 * @param context Pointer to be passed to callback
 * @param data Pointer to be passed to callback
 * @param delayUs The amount of delay until call back, in micro-seconds
 * @return True If scheduled, otherwise False.
 */
bool Cirque_DelayCallback( CRQ_DelayCallbackFunc_t function, void *context, void *data, uint32_t delayUs );
bool Cirque_DelayCallback_Cancel( CRQ_DelayCallbackFunc_t function, void *context);

#endif // (DELAY_CALLBACK == 1)

#endif  //__CIRQUE_DELAY_CALLBACK_API_H__

#ifdef __cplusplus
}
#endif
