/** @file
 *  Implementation of @ref AfePwrMgmtInterface for the Olympus AFE.
 *
 *  For more details, see detailed description on AfePwrMgmt.h.
 */

#ifndef _AFE_POWER_MANAGEMENT__OLYMPUS_H_
#define _AFE_POWER_MANAGEMENT__OLYMPUS_H_

#include "AfePwrMgmt.h"

/** Initializes Olympus AFE state variables */
void AfePwrMgmt_Init_Olympus(void);

/** Set the Olympus AFE's power state
*  @param unused An unused parameter
*  @param status A power state to transition to, specific to an AFE
*  @return An appropriate @ref AfePwrMgmtStatus_t status
*/
AfePwrMgmtStatus_t AfePwrMgmt_SetPower_Olympus(
    void *unused,
    AfePwrMgmtStatus_t status
    );

/** Get the Olympus AFE's current power state
*  @param unused An unused parameter
*  @return An appropriate @ref AfePwrMgmtStatus_t status
*/
AfePwrMgmtStatus_t AfePwrMgmt_GetPower_Olympus(
    void *unused
    );



/** A interface providing the Olympus AFE Power Management interface
*
*  @note This is primarily used to ensure an implementation of this
*  interface is complete. If it is used in project code, the ease
*  of debugability may be lost when going through the function pointer.
*/
extern AfePwrMgmtInterface AfePwrMgmt_Olympus;

#endif //_AFE_POWER_MANAGEMENT__OLYMPUS_H_
