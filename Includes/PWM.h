/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PWM_H__
/** @cond GUARD_MACRO */
#define __PWM_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>


/** Data describing a PWM sequence, like for LED control */
typedef struct PWM_Sequence_t
{
    uint32_t	fullCycleCount;			/**< Number of CPU clock cycles for a full low-high cycle */
    uint32_t	startHighCycleCount;	/**< Cycle count to define the starting duty-cycle. Must be less-than or equal to fullCycleCount */
    uint32_t	stopHighCycleCount;		/**< Cycle count to define the ending duty-cycle. Must be less-than or equal to fullCycleCount */
    uint32_t	cyclesPerIteration;		/**< The number of low-high cycles per iteration */
    int32_t		iterationDelta;			/**< The cycle count to alter duty-cycle by after each iteration. */
} PWM_Sequence_t;

/** Start a PWM sequence for a given GPIO/PWM output
 *  @param sequence A pointer to data describing how this PWM should act
 *  @param pwmGpio An enumerated value representing a GPIO that is PWM capable. @note This is platform-specific.
 *  @param runInReverse Run the sequence in reverse. This is useful for using the same sequence to turn on a PWM as well as turn it off.
 */
void PWM_StartSequence( const PWM_Sequence_t *sequence, uint8_t pwmGpio, bool runInReverse );

/** Inquire whether or not the PWM is free to perform another sequence
 *  @return True if PWM is available, otherwise false.
 */
bool PWM_IsSequenceDone( void );

/** Returns whether the PWM is active. Can be used to know if we can turn
 *  off the underlying clock to the PWM for power saving measures.
 *  @return True if PWM clock is being used, False otherwise.
 */
bool PWM_IsPwmActive( void );

#endif //__PWM_H__


#ifdef __cplusplus
}
#endif
