/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HADAMARD_AUTO_GENERATOR_H__
/** @cond GUARD_MACRO */
#define __HADAMARD_AUTO_GENERATOR_H__ /**< Guard macro */
/** @endcond */

#include "PatternGen.h"
#include <stdint.h>

/** Processes a row of measured and multiplexed values into demuxed values. Since this
 *  function is auto-generated, the pattern and row size are assumed.
 *  @param sourceImageBuffer A pointer to the start of the row of values containing mux data.
 *  @param destImageBuffer A pointer to the start of the row where demux data should be saved.
 */
typedef
void
(*HadAutoGenDemuxProcess_t)(
    int16_t *sourceImageBuffer,
    int16_t *destImageBuffer
    );

/** Function pointers to the various PatternGen functions */
typedef struct _HadAutoGen_t
{
    const struct CustomPattern  *patternData;       /**< Pattern data */
    HadAutoGenDemuxProcess_t    DemuxProcess;       /**< Function to demux a single row of values */
    PatternGenHandle_t(*Init)(const AfePinAssignment_t *pinAssignment); /**< Init function for pattern generator */
    osStatus(*Delete)(PatternGenHandle_t *hPattern);/**< Delete function for pattern generator */
    const PatternGenFuncTable_t *patternFuncs;      /**< A pattern generator's function table */
} HadAutoGen_t;

#endif //__HADAMARD_AUTO_GENERATOR_H__



#ifdef __cplusplus
}
#endif
