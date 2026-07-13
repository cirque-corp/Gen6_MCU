/** @file */ 
 
#ifndef __CIRQUE_RANDOM_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_RANDOM_API_H__ /**< Guard macro */
/** @endcond */

/**
 *  @example CRQ_RandomApi_Null.c An empty implementation. This could be used as a starting point
 *  for a new implementation.
 */

/**
 *  @example CRQ_RandomApi_CStandardLib.c An implementation of the random lib using the C Library's
 *  rand() function.
 */

#include <stdint.h>

/** Get a random number
 *  @param bits The number of bits of randomness needed by the caller
 *  @return A random number. Only the specified number of bits are valid.
 */
typedef
uint32_t (*CRQ_RandomGetBits_t) (
    uint8_t bits
    );

/** Project-defined API function */
extern CRQ_RandomGetBits_t Cirque_RandomGetBits;

#endif  //__CIRQUE_RANDOM_API_H__
