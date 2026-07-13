/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __MEAS_RESULT_DESCRIPTOR_H__
/** @cond GUARD_MACRO */
#define __MEAS_RESULT_DESCRIPTOR_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

/**
 *  A header of data pre-pended to an image array
 */
typedef struct
{
    uint16_t    xSize;      /**< Number of X elements in buffer array */
    uint16_t    ySize;      /**< Number of Y elements in buffer array */
    int16_t     buffer[];   /**< Array of data of size xSize * ySize * sizeof(buffer[0]) */
} MeasResultDescriptor_t;


#endif //__MEAS_RESULT_DESCRIPTOR_H__


#ifdef __cplusplus
}
#endif
