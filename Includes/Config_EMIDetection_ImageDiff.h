/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG__EMI_DETECTION__IMAGE_DIFF_H__
/** @cond GUARD_MACRO */
#define __CONFIG__EMI_DETECTION__IMAGE_DIFF_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"

/** Schema value */
#define CONFIG_EMI_DET_IMGDIFF_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_EMI_DET_IMGDIFF_INIT_HEADER(instance, rwData)    \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_EMIDetection_ImageDiff, instance, sizeof(Config_EMIDet_ImgDiff_RO_t), CONFIG_EMI_DET_IMGDIFF_SCHEMA_VALUE, rwData)},\
    .PatternCount = HADAMARD_MEAS_COUNT,\
    .ADCCount = DIMENSION_MEAS_SENSE



/** Const data pertaining to EMIDetection Image Difference algorithm */
typedef struct {
    ConfigDataHeader_t      configDataHeader;   /**< Header */

    uint8_t                 PatternCount;       /**< Number of patterns used */
    uint8_t                 ADCCount;           /**< Number of ADCs used */

    uint8_t                 reserved[2];        /**< 32-bit alignment */
} Config_EMIDet_ImgDiff_RO_t;


#pragma pack(1)
/** RW data pertaining to EMIDetection Image Difference algorithm */
typedef struct {
    int16_t     MaxLimit;           /**< Upper bound to normal differences */
    int16_t     MinLimit;           /**< Lower bound to normal differences */
    uint8_t     AbnormalCellMin;    /**< The minimum number of cells with values beyond the limits needed to trigger a column */
    bool        FlagNeighbors;      /**< When an abnormal pattern is found, also report its neighboring patterns */
    uint8_t		AbnormalColumnMax;  /**< The number of abnormal columns must be equal-to or less-than this value to trigger. If zero, this criteria is ignored */
    uint8_t     reserved[1];        /**< Padding */

} Config_EMIDet_ImgDiff_RW_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_EMIDet_ImgDiff_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_EMIDet_ImgDiff_RO_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG__EMI_DETECTION__IMAGE_DIFF_H__


#ifdef __cplusplus
}
#endif
