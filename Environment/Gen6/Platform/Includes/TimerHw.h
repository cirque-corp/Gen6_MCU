#ifdef __cplusplus
extern "C" {
#endif

#ifndef __TIMERS_H__
#define __TIMERS_H__

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    TimerType_Periodic,     /**< A timer that runs for the given amount of time, triggers and automatically restarts. */
    TimerType_FreeRun,      /**< A timer that counts up to its maximum value and restarts with no triggering event. */
    TimerType_Oneshot,      /**< A timer that runs for the given amount of time then stops. */
    TimerType_MAX
} TimerType_t;

typedef struct _TimerCtx_t TimerCtx_t;

#define TIMER_MAX_PERIOD_IN_US ((uint32_t)(-1))



/** Timer interrupt handler function */
typedef void(*TimerIsrHandler_t)(void);




/** Initializes the HW to provide a timer of the given type.
 *  
 *  @param timerType Type specifying which kind of timer to initialize
 *  @param timerIsrHandler isr to call when timer event occurs
 *  @param periodInUs Timer period in microseconds
 *  @param mustBeActiveInLowPower Flag specifying the timer's behavior in low-power mode.
 */
TimerCtx_t * Timer_Init(
    TimerType_t         timerType,
    TimerIsrHandler_t   timerIsrHandler,
    uint32_t            periodInUs,
    bool                mustBeActiveInLowPower
    );

/** De-initializes a timer
 *  
 *  @param timer The handle of a timer (returned from Timer_Init)
 */
void Timer_Deinit(
    TimerCtx_t  *timer
    );

/** Sets a new period of for the timer.
 *  
 *  @param timer The handle of a timer (returned from Timer_Init)
 *  @param periodInUs Timer period in microseconds
 */
void Timer_SetPeriod(
    TimerCtx_t  *timer,
    uint32_t    periodInUs
    );

/** Start the timer.
 *  
 *  @param timer The handle of a timer (returned from Timer_Init)
 */
void Timer_Start(
    TimerCtx_t  *timer
    );

/** Stop the timer.
 *  
 *  @param timer The handle of a timer (returned from Timer_Init)
 */
void Timer_Stop(
    TimerCtx_t  *timer
    );

/** Get current timer value.
 *  
 *  @param timer The handle of a timer (returned from Timer_Init)
 *  @return The current timer count value in micro seconds.
 */
uint32_t Timer_GetValue (
    TimerCtx_t  *timer
    );

/** Checks if the timer's interrupt is pending.
 *
 *  @param timer The handle of a timer (returned from Timer_Init)
 *  @return True if pending, false if not.
 */
bool Timer_IsInterruptActive(
    TimerCtx_t  *timer
    );

/** Mask interrupt of timer.
 *
 *  @param timer The handle of a timer (returned from Timer_Init)
 */
void Timer_MaskInterrupt(
    TimerCtx_t  *timer
    );

/** Unmask interrupt of timer.
 *
 *  @param timer The handle of a timer (returned from Timer_Init)
 */
void Timer_UnMaskInterrupt(
    TimerCtx_t  *timer
    );

#endif //__TIMERS_H__


#ifdef __cplusplus
}
#endif
