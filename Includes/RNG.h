#ifdef __cplusplus
extern "C" {
#endif

#ifndef __RNG_H__
/** @cond GUARD_MACRO */
#define __RNG_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

void RNG_set_seed(uint8_t * seed_data, unsigned length);
uint32_t RNG_get();
void RNG_get_buffer(uint8_t * buffer, unsigned length);


#endif //__RNG_H__

#ifdef __cplusplus
}
#endif

