/** @file
 *  An interface describing how to control the power state of an AFE.
 *
 *  This interface specifies how interactions with all AFE power management should
 *  be done, with a status type in @ref AfePwrMgmtStatus_t and two functions,
 *  @ref SetPower_Interface to set a state, and @ref GetPower_Interface to
 *  get the current power state.
 *
 *  The void pointer values in the function calls are intended to be
 *  implementation-specific and will probably need to be initialized in an
 *  implementation-specific way.
 *
 *  The structure @ref AfePwrMgmtInterface is intended for compile-time checking
 *  and not necessarily for embedded FW use. If this interface changes, it should
 *  cause errors and/or warnings for all components that implement this interface.
 */

#ifndef _AFE_POWER_MANAGEMENT_H_
#define _AFE_POWER_MANAGEMENT_H_

/** Status types for AFE Power Management */
typedef enum AfePwrMgmtStatus_t
{
    AfePwrMgmtStatus_LowPower,  /**< AFE's power state is set to low power*/
    AfePwrMgmtStatus_Ready,     /**< AFE's power state is ready for measurements */
    AfePwrMgmtStatus_InProcess, /**< AFE's power state is transitioning to requested state */
    AfePwrMgmtStatus_Error,     /**< Error occurred */
} AfePwrMgmtStatus_t;

/** Interface function to set an AFE's power state
 *  @param context A pointer to an initialized context structure, specific to an AFE
 *  @param status A power state to transition to, specific to an AFE
 *  @return An appropriate @ref AfePwrMgmtStatus_t status
 */
typedef AfePwrMgmtStatus_t(*SetPower_Interface)(
    void *context,
    AfePwrMgmtStatus_t status
    );

/** Interface function to get an AFE's current power state
 *  @param context A pointer to an initialized context structure, specific to an AFE
 *  @return An appropriate @ref AfePwrMgmtStatus_t status
 */
typedef AfePwrMgmtStatus_t(*GetPower_Interface)(
    void *context
    );


/** A structure defining what is involved in an AFE Power Management interface
 *
 *  @note This is primarily used to ensure an implementation of this
 *  interface is complete. If it is used in project code, the ease
 *  of debugability may be lost when going through the function pointer.
 */
typedef struct AfePwrMgmtInterface
{
    SetPower_Interface  SetPower;   /**< Function pointer to set a power state */
    GetPower_Interface  GetPower;   /**< Function pointer to get a power state */
} AfePwrMgmtInterface;

#endif //_AFE_POWER_MANAGEMENT_H_
