/** @file
 *  Implementation of @ref AfePwrMgmtInterface for the Gen6 AFE.
 *
 *  For more details, see detailed description on AfePwrMgmt.h.
 */

#ifndef _AFE_POWER_MANAGEMENT__GEN6_H_
#define _AFE_POWER_MANAGEMENT__GEN6_H_

#include "AfePwrMgmt.h"

/** Initializes Gen6 AFE state variables */
void AfePwrMgmt_Init_Gen6(void);

/** Set the Gen6 AFE's power state
*  @param unused An unused parameter
*  @param status A power state to transition to, specific to an AFE
*  @return An appropriate @ref AfePwrMgmtStatus_t status
*/
AfePwrMgmtStatus_t AfePwrMgmt_SetPower_Gen6(
    void *unused,
    AfePwrMgmtStatus_t status
    );

/** Get the Gen6 AFE's current power state
*  @param unused An unused parameter
*  @return An appropriate @ref AfePwrMgmtStatus_t status
*/
AfePwrMgmtStatus_t AfePwrMgmt_GetPower_Gen6(
    void *unused
    );



/** A interface providing the Gen6 AFE Power Management interface
*
*  @note This is primarily used to ensure an implementation of this
*  interface is complete. If it is used in project code, the ease
*  of debugability may be lost when going through the function pointer.
*/
extern AfePwrMgmtInterface AfePwrMgmt_Gen6;

#endif //_AFE_POWER_MANAGEMENT__GEN6_H_
