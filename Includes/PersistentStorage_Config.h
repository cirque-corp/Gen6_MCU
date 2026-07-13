/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PERSISTENT_CONFIG_H__
/** @cond GUARD_MACRO */
#define __PERSISTENT_CONFIG_H__ /**< Guard macro */
/** @endcond */

#include "CirqueApi.h"

/** Signature value for Config RW data saved to persistent storage */
#define CONFIG_SIGNATURE   CIRQUE_SIGNATURE_32('C','f','g',' ')

#endif //__PERSISTENT_CONFIG_H__


#ifdef __cplusplus
}
#endif
