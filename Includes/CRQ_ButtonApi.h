/** @file */ 
 
#ifndef __CIRQUE_BUTTON_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_BUTTON_API_H__ /**< Guard macro */
/** @endcond */

#include "CirqueApi.h"
#include <stdint.h>

/** A set of bit masks to indicate active buttons. */
typedef enum {
    CRQ_ButtonLeft = (1 << 0),
    CRQ_ButtonRight = (1 << 1),
    CRQ_ButtonMiddle = (1 << 2),
    CRQ_ButtonLeft_StickPointer = (1 << 3),
    CRQ_ButtonRight_StickPointer = (1 << 4),
    CRQ_ButtonMiddle_StickPointer = (1 << 5),

    CRQ_ButtonX = (1 << 7), /**< ButtonX refers to a click-pad's button. In PTP applications, its meaning is determined by where the finger contact is when pressed. */
} CRQ_ButtonMask_t;

/** Check the assertion status of the Data Ready signal
 *  Button signals should be debounced before their status is
 *  reflected in the return status of this function.
 *  @return Bitmask of active buttons using @ref CRQ_ButtonMask_t
 */
typedef uint16_t(*CRQ_GetButtonApi_t) (void);


/** Project-defined API function */
extern CONST_API CRQ_GetButtonApi_t Cirque_GetButtons;

#endif  //__CIRQUE_BUTTON_API_H__
