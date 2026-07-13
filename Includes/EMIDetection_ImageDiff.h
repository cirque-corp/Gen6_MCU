/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EMI_DETECTION__IMAGE_DIFF_H__
/** @cond GUARD_MACRO */
#define __EMI_DETECTION__IMAGE_DIFF_H__ /**< Guard macro */
/** @endcond */

#include <stdbool.h>
#include <stdint.h>
#include "Config_EMIDetection_ImageDiff.h"

    /** Process function that will analyze the image and return back a list of measurements that were abnormal
     *  @param configRO A pointer to the read-only config structure with proper settings
     *  @param compImage A pointer to an image that the difference will be taken from. This can be a full comp or just simply the last frame's data.
     *  @param currentImage A pointer to the current frame of data to analyze
     *  @param affectedList A pointer to an array into which a list of pattern indexes will be placed, indicating which were disrupted. A -1 will mark the end of the list.
     *                    This must be of sufficient size to hold all pattern indexes plus one.
     *  @return True if disrupted pattern(s) found, False if everything looks fine.
     */
    bool EMIDetection_ImageDiff_Process(
        const Config_EMIDet_ImgDiff_RO_t *configRO,
        const int16_t *compImage,
        const int16_t *currentImage,
        int8_t *affectedList );

    /** Process function that will analyze the image and return back a list of measurements that were abnormal, with list bounds checking
     *  @param configRO A pointer to the read-only config structure with proper settings
     *  @param compImage A pointer to an image that the difference will be taken from. This can be a full comp or just simply the last frame's data.
     *  @param currentImage A pointer to the current frame of data to analyze
     *  @param affectedList A pointer to an array into which a list of pattern indexes will be placed, indicating which were disrupted. A -1 will mark the end of the list.
     *  @param affectedLength The number of possible entries in affectedList
     *  @return True if disrupted pattern(s) found, False if everything looks fine.
     */
    bool EMIDetection_ImageDiff_Process_Ex(
        const Config_EMIDet_ImgDiff_RO_t *configRO,
        const int16_t *compImage,
        const int16_t *currentImage,
        int8_t *affectedList,
        const int32_t affectedLength);

#endif //__EMI_DETECTION__IMAGE_DIFF_H__


#ifdef __cplusplus
}
#endif
