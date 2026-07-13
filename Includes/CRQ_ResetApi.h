/** @file */ 
 
#ifndef __CIRQUE_RESET_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_RESET_API_H__ /**< Guard macro */
/** @endcond */

#include "CirqueApi.h"

/**
 *  @example CRQ_ResetApi_Null.c An empty implementation. This could be used as a starting point
 *  for a new implementation.
 */

 /** API status */
typedef enum
{
    CRQ_ResetOK,
    CRQ_ResetError,
} CRQ_ResetStatus_t;

/** Reset type */
typedef enum
{
    CRQ_ResetInvalid = 0,
    CRQ_ResetFromHost,      /**< A reset event was requested from the host */
} CRQ_ResetType_t;

/** A callback to be called after a reset is requested and actions taken
 *  @param ctx A context value to be passed into the callback. Provided by the caller to CRQ_ResetRequest_t
 */
typedef
void (*CRQ_ResetCompletionCallback_t) (void *ctx);

/** Request a system reset event
 *  @param type The type of reset being requested
 *  @param callback A function to call after reset actions have been taken
 *  @param ctx A context value to be passed into the callback.
 */
typedef
CRQ_ResetStatus_t(*CRQ_ResetRequest_t) (
    CRQ_ResetType_t                 type,
    CRQ_ResetCompletionCallback_t   callback,
    void                            *ctx
    );

/** Project-defined API function */
extern CONST_API CRQ_ResetRequest_t Cirque_ResetRequest;

#endif  //__CIRQUE_RESET_API_H__
