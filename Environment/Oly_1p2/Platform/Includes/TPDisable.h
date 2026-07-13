#ifndef PLATFORM_INCLUDES_TPDISABLE_H_
#define PLATFORM_INCLUDES_TPDISABLE_H_

#include "ProjectConfig.h"

#if (TP_DISABLE_FEATURE == 1)
void TPDisable_Init();
bool TPDisable_IsAsserted();

#if (HID_TP_DISABLE_FEATURE == 1)
void TPDisableHIDCallback(bool asserted);
#endif

/** A project-supplied function to call when a TPDisable
 *  transition event occurs.
 */
void TPDisableHandler();
#endif

#endif /* PLATFORM_INCLUDES_TPDISABLE_H_ */
