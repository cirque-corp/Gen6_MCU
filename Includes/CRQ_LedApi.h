/** @file */ 
 
#ifndef __CIRQUE_LED_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_LED_API_H__ /**< Guard macro */
/** @endcond */

#include "CirqueApi.h"

#include <stdint.h>
#include <stdbool.h>

/** Function prototype to initialize LEDs to default state */
typedef void(*CRQ_LedInit_t)();

/** Function prototype to turn LEDs on or off */
typedef void(*CRQ_LedSetLedOnOff_t)(uint8_t ledIndex, bool state);

/** Function prototype to start a PWM sequence on an LED */
typedef void (*CRQ_LedSetLedPWM_t)(uint8_t ledIndex, uint8_t pwmSequenceIndex, bool reverse);

/** Function prototype to query if a PWM sequence on an LED is complete */
typedef bool(*CRQ_LedIsDoneChanging_t)(void);

/** Functions comprising the LED API */
typedef struct
{
	CRQ_LedInit_t				Init;			/**< Any setup code needed for the hw Implementation */
	CRQ_LedSetLedOnOff_t 		SetLedOnOff;    /**< Turn an LED on or off */
	CRQ_LedSetLedPWM_t			SetLedPWM;      /**< Start a PWM sequence on an LED */
	CRQ_LedIsDoneChanging_t		IsDoneChanging;	/**< Returns TRUE if the HW is done setting the leds */

} CRQ_LedApi_t;

/** Project-defined API function */
extern CONST_API CRQ_LedApi_t* Cirque_LedApi;


/** Set an LED to a state, giving an optional time span over-which to transition the LED
 * @param ledIndex Index of the LED to change
 * @param dutyCycle Percent duty cycle to end up on (0-255)
 * @param timeUs Duration, in micro-seconds, the transition should take. Set to 0 to change immediately.
 */
void LED_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs);

/** Call this before calling LED_SetTransition several times to make transitions all at once.
 * @note LED_FlushStates must be called at the end.
 */
void LED_QueueStates(void);

/** Call this after calling LED_QueueStates and LED_SetTransition several times to make transitions all at once.
 */
void LED_FlushStates(void);


#endif  //__CIRQUE_LED_API_H__
