/** @file */ 
 
#ifndef __CIRQUE_TP_DISABLE_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_TP_DISABLE_API_H__ /**< Guard macro */
/** @endcond */

#include "CirqueApi.h"

#if (HID_TP_DISABLE_FEATURE == 1)
/** A callback to be called after a HID TPDisable command is received
 *  @param asserted represents the TPDisable state
 */
void TPDisableHIDCallback(bool asserted);
#endif //HID_TP_DISABLE_FEATURE

#endif  //__CIRQUE_TP_DISABLE_API_H__
