/** @file
 *  These functions represent platform implementations that the library needs
 *  in order to operate. They should be supplied by a project-specific file
 *  that then links with the library to resolve these dependencies.
 */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLATFORM_FUNCTIONS_H__
/** @cond GUARD_MACRO */
#define __PLATFORM_FUNCTIONS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "BL.h"


/** Setup platform hardware */
void Platform_Setup(void);

/** Disable interrupts
 *  @return Interrupt state before being disabled
 */
uint32_t Platform_DisableInterrupts(void);

/** Enable interrupts
 *  @param x State to enable interrupts to
 */
void Platform_EnableInterrupts(uint32_t x);

/** Current run context
 *  @return true if in interrupt context. false otherwise.
 */
bool Platform_InIsrContext(void);

/** Delay by spinning in a loop for the given time
 *  
 *  @param millisec Number of milliseconds to delay
 *  @return true if success
 */
bool Platform_SpinWait( uint32_t millisec );

/** Delay by spinning in a loop for the given time
 *  
 *  @param microsec Number of microseconds to delay
 *  @return true if success
 */
bool Platform_SpinWaitMicro(uint32_t microsec);

/** Retrieve the project's I2C settings.
 *  This function is implemented by the platform.
 */
BL_I2C_config GetI2cSettings( void );

/** Determine if address is somewhere in RAM
 *  @param addr A pointer
 *  @return true if addr points to RAM
 */
bool Platform_IsRamAddress( void *addr );

#if (UPDATE_INHIBIT_FEATURE == 1)
/** Get status of update inhibit signal
 *  @return True if update should be prevented, otherwise False */
bool Platform_IsUpdateInhibitAsserted(void);
#endif

#endif  //__PLATFORM_FUNCTIONS_H__


#ifdef __cplusplus
}
#endif
