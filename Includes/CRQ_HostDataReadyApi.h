/** @file */ 
 
#ifndef __CIRQUE_HOST_DATA_READY_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_HOST_DATA_READY_API_H__ /**< Guard macro */
/** @endcond */

/**
 *  @example CRQ_HostDataReadyApi_Null.c An empty implementation. This could be used as a starting point
 *  for a new implementation.
 */

#include <stdbool.h>
#include "CirqueApi.h"

/** Initialize the Data Ready signal going to the host */
typedef void(*CRQ_HostDataReady_Init_t) (void);

/** Set the Data Ready signal going to the host */
typedef void(*CRQ_HostDataReady_SetMask_t) (uint32_t mask);

/** Assert the Data Ready signal */
typedef void(*CRQ_HostDataReady_Set_t) (void);

/** Deassert the Data Ready signal */
typedef void(*CRQ_HostDataReady_Clear_t) (void);

/** Check the assertion status of the Data Ready signal
*  @return true if signal is asserted, false if not
*/
typedef bool(*CRQ_HostDataReady_IsSet_t) (void);

#if (HOST_DR_USE_DELAY == 1)
/** Delay setting or clearing the Data Ready signal
 * 	@param setSignal If True it will eventually set DR, if False it will clear DR
 */
typedef void(*CRQ_HostDataReady_DelaySetClear_t) (bool setSignal);
#endif

/** Functions forming the HostDataReady API set */
typedef struct
{
    CRQ_HostDataReady_Init_t    Init;   	/**< Initialize Host @glossary{DR} hardware */
    CRQ_HostDataReady_SetMask_t SetMask; 	/**< Set HostDR mask */
    CRQ_HostDataReady_Set_t     Set;    	/**< Set Host @glossary{DR} */
    CRQ_HostDataReady_Clear_t   Clear;  	/**< Clear Host @glossary{DR} */
    CRQ_HostDataReady_IsSet_t   IsSet;  	/**< Query if Host @glossary{DR} is currently set */
#if (HOST_DR_USE_DELAY == 1)
    CRQ_HostDataReady_DelaySetClear_t   DelaySetClear;  /**< Delay the set or clear operation. */
#endif

} CRQ_HostDataReadyApi_t;


/** Project-defined API function set */
extern const CRQ_HostDataReadyApi_t  * CONST_API Cirque_HostDataReadyApi;

#endif  //__CIRQUE_HOST_DATA_READY_API_H__
