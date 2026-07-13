/** @file */

#ifndef __CIRQUE_AFE_DATA_READY_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_AFE_DATA_READY_API_H__ /**< Guard macro */
/** @endcond */

#include <stdbool.h>

/** @page quick_start_afe_dr_api Implementing the CRQ_AfeDataReadyApi
 *  @tableofcontents
 *  
 *  This API is designed to provide a @ref FrameManager_FunctionTable_t set,
 *  like @ref FrameManager_Rushmore, access to the sensing chip's data ready
 *  pin, usually through a GPIO. It essentially registers an interrupt
 *  service routine to a GPIO edge condition as well as a piece of data that
 *  the ISR will use when called and allows some simple control over the interrupt.
 *
 *  See @ref CRQ_AfeDataReadyApi.c for an example.
 *  
 *  @section quick_start_afe_dr_api_structure Structure Definition
 *  The API structure will need to be defined: @snippet AfeDataReady_Virtual.c AfeDataReady structure definition
 *  If needed, it can be exposed in a header file like this: @snippet AfeDataReady_Virtual.h AfeDataReady structure declaration
 *  You'll need to create @ref Cirque_AfeDrApi somewhere in your project and assign your implementation to it. @snippet PlatformFunctions.c Assign AfeDrApi
 *  
 *  
 *  @section quick_start_afe_dr_api_functions Function Implementations
 *  @subsection quick_start_afe_dr_api_init Init
 *  @snippet AfeDataReady_Virtual.c AfeDataReady Init function start
 *  Interpret the handle value according to your system. This handle value will be passed
 *  into the @ref FrameManager_Rushmore_InitInfo_t structure when you initialize your frame manager.
 *  In this example, it is being interpreted as a 0-based index value.
 *  @note A handle value equivalent to NULL will be interpreted as an error.
 *  
 *  Since 0 is an invalid handle value, we've added 1 to the index value.
 *  @snippet AfeDataReady_Virtual.c AfeDataReady interpret handle value
 *  
 *  You'll want to somehow save the input parameters of isr and isrArgument so
 *  they can be used later when the pin's interrupt occurs. This example uses a private context (ctx)
 *  structure to accomplish this. @snippet AfeDataReady_Virtual.c AfeDataReady save isr and arg
 *  
 *  Lastly, you'll setup the GPIO to act as a triggered input. You will need to verify the data ready
 *  line's characteristics to know what condition to trigger on. @snippet AfeDataReady_Virtual.c AfeDataReady register gpio
 *  
 *  
 *  @subsection quick_start_afe_dr_api_deinit Deinit
 *  @snippet AfeDataReady_Virtual.c AfeDataReady Deinit function start
 *  Deinit would simply be undoing what was done in the Init routine, like disabling a GPIO, unregistering
 *  its ISR, and freeing any memory that may have been allocated. This is typically not used on a system
 *  unless it is being used by unit tests.
 *  @snippet AfeDataReady_Virtual.c AfeDataReady Deinit function body
 *  
 *  
 *  @subsection quick_start_afe_dr_api_clear_interrupt Clear Interrupt
 *  @snippet AfeDataReady_Virtual.c AfeDataReady ClearInterrupt function start
 *  This function will be called from code like the ISR function passed in during the Init routine
 *  in order to clear the active status, if any, of the pin's interrupt. This can also be used to
 *  clear the status of the pin while the interrupt is masked.
 *  @note A special case to be aware of is when the GPIO interrupt is masked and a triggering event
 *  occurs. When unmasked the interrupt will be called. However, if Clear is called before it is
 *  unmasked, the interrupt should not be called unless another triggering event occurred.
 *  
 *  @snippet AfeDataReady_Virtual.c AfeDataReady ClearInterrupt clear gpio
 *  
 *  
 *  @subsection quick_start_afe_dr_api_unmask Unmask Interrupt
 *  @snippet AfeDataReady_Virtual.c AfeDataReady UnmaskInterrupt function start
 *  The unmask function will cause the GPIO interrupt to be fully active and await a triggering
 *  condition.
 *  @snippet AfeDataReady_Virtual.c AfeDataReady UnmaskInterrupt enable gpio
 *  
 *  
 *  @subsection quick_start_afe_dr_api_mask Mask Interrupt
 *  @snippet AfeDataReady_Virtual.c AfeDataReady MaskInterrupt function start
 *  The umask function will cause the GPIO interrupt to be paused. In this state, an interrupt triggering
 *  condition will still be detected and pended, but not acted upon until Unmask is called.
 *  @snippet AfeDataReady_Virtual.c AfeDataReady MaskInterrupt disable gpio
 */

/** 
 *  @example CRQ_AfeDataReadyApi.c An example of the AFE data ready API implemented with a GPIO
 *  driver. Source for the GPIO driver was not included since this is merely an example of how
 *  the API could be implemented.
 */
 
 
/** Handle for an AfeDr instance. A value equivalent to NULL is considered invalid. */
typedef void * CRQ_AfeDr_t;

/** Callback function to be called when the AFE's DR pin triggers. */
typedef void(*CRQ_AfeDrIsr_t)(void *);

/** API Return status */
typedef enum
{
    CRQ_AfeDr_OK,
    CRQ_AfeDr_Error,
} CRQ_AfeDrStatus_t;


/** Initialize the AFE Data Ready pin by providing an ISR callback.
 *  This should setup the ISR but not unmask the interrupt.
 *
 *  @param handle Handle representing this AFE DR pin to the system.
 *  @param isr Function to call when trigger occurs
 *  @param isrArgument Optional argument to pass to ISR when triggered
 */
typedef
CRQ_AfeDrStatus_t(*CRQ_AfeDr_Init_t)(
    CRQ_AfeDr_t     handle,
    CRQ_AfeDrIsr_t  isr,
    void            *isrArgument
    );

/** Deinitialize a previously initialized AFE Data Ready pin
 *  @param handle Handle to previously initialized hardware
 */
typedef
CRQ_AfeDrStatus_t(*CRQ_AfeDr_Deinit_t)(
    CRQ_AfeDr_t     handle
    );

/** Clear the AFE DR pin's interrupt status
 *  This can also clear the interrupt status of a masked event so that
 *  it won't call the registered ISR after being unmasked.
 *  @param handle Handle to previously initialized hardware
 */
typedef
CRQ_AfeDrStatus_t(*CRQ_AfeDr_ClearInterrupt_t)(
    CRQ_AfeDr_t     handle
    );

/** Unmask the AFE DR pin's interrupt
 *  After unmasking, any interrupts that came in, which have not been
 *  cleared, will take place and cause the registered ISR to be called.
 *  @param handle Handle to previously initialized hardware
 */
typedef
CRQ_AfeDrStatus_t(*CRQ_AfeDr_UnmaskInterrupt_t)(
    CRQ_AfeDr_t     handle
    );

/** Mask the AFE DR pin's interrupt
 *  Masking implies that interrupts can still happen, but they will
 *  remain in a pending state until it is unmasked.
 *  @param handle Handle to previously initialized hardware
 */
typedef
CRQ_AfeDrStatus_t(*CRQ_AfeDr_MaskInterrupt_t)(
    CRQ_AfeDr_t     handle
    );



/**
 *  Functions which form the AFE Data Ready API
 */
typedef struct
{
    CRQ_AfeDr_Init_t            Init;   /**< Register @glossary{DR} callback */
    CRQ_AfeDr_Deinit_t          Deinit; /**< Unregister */
    CRQ_AfeDr_ClearInterrupt_t  Clear;  /**< Clear interrupt */
    CRQ_AfeDr_UnmaskInterrupt_t Unmask; /**< Unmask interrupt */
    CRQ_AfeDr_MaskInterrupt_t   Mask;   /**< Mask interrupt */
} CRQ_AfeDrApi_t;

/**
 *  An interface to the hardware provided by each project. Please see @ref quick_start_afe_dr_api for
 *  more details on how to implement this API.
 */
extern const CRQ_AfeDrApi_t *Cirque_AfeDrApi;






/** Assert or deassert the AFE DR pin associated with the given handle for unit
 *  testing purposes. This function could toggle another pin that is physically
 *  tied to the AFE DR pin.
 *
 *  @param handle Handle to previously initialized hardware
 *  @param assertPin If true, switch pin to the asserted position. Otherwise deassert.
 */
typedef
void (*CRQ_AfeDrTest_ChangePin_t)(
    CRQ_AfeDr_t     handle,
    bool            assertPin
    );

/**
 *  Information needed for unit testing
 */
typedef struct {
    CRQ_AfeDr_t                 testHandle;     /**< The handle to the @glossary{AFE} @glossary{DR} to be tested. */
    CRQ_AfeDr_t                 loopbackHandle; /**< The handle to the test-controled output @glossary{GPIO} connected to the testHandle pin. */
    CRQ_AfeDrTest_ChangePin_t   ChangePin;      /**< A function that will accept the loobackHandle value to set the output pin high or low. */
}CRQ_AfeDrTest_t;

/** Platform-provided structure used in unit testing. */
extern const CRQ_AfeDrTest_t *Cirque_AfeDrTest;


#endif  //__CIRQUE_AFE_DATA_READY_API_H__
