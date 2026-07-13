/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CIRQUE_TIMESTAMP_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_TIMESTAMP_API_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

/** Returns a timestamp value in microseconds. The value must count up.
 */
typedef uint32_t (*CRQ_GetTimestampUs_t) ( void );

#if (READ_ONLY_API == 1)
uint32_t Cirque_GetTimestampUs(void);
#else
/** Project-defined API function */
extern CRQ_GetTimestampUs_t Cirque_GetTimestampUs;
/** Project-defined API function, for low-resolution timestamp retrieval */
extern CRQ_GetTimestampUs_t Cirque_GetLowResTimestampUs;
#endif //READ_ONLY_API

#endif  //__CIRQUE_TIMESTAMP_API_H__


#ifdef __cplusplus
}
#endif
