/**
 ******************************************************************************
 * @file    CustomMeas_TransientSuppression.h
 * @brief   This file contains the declaration of the CustomMeas transient
 * 			suppression
 *
 * @date    2021-12-20
 * @copyright (C) 2021 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeasTransientSuppressionGeneric CustomMeas Measurement Task (Generic)
 * @brief CustomMeas Transient Suppression (Generic)
 * @{
 */

#ifndef _CUSTOMMEASTRANSIENTSUPPRESSION_H__
/** @cond GUARD_MACRO */
#define _CUSTOMMEASTRANSIENTSUPPRESSION_H__/**< Guard macro */
/** @endcond */

#ifdef __cplusplus
extern "C" {
#endif

#include "CustomMeas.h"

/** @brief The ADC channel used for transient suppression*/
#define TRANSIENT_SUPPRESSION_ADC_CHANNEL (255)

/** @brief The maximum consecutive transients allowed*/
#define TRANSIENT_SUPPRESSION_MAX_CONSECUTIVE (10)

/** @brief The minimum transient suppression threshold*/
#define TRANSIENT_SUPPRESSION_MIN_THRESHOLD (50)

/** @brief The maximum transient suppression threshold*/
#define TRANSIENT_SUPPRESSION_MAX_THRESHOLD (300)

/** @brief The transient suppression calibration weight*/
#define TRANSIENT_SUPPRESSION_CAL_WEIGHT (31)

#pragma pack(1)
/** A transient suppression information t. */
typedef struct TransientSuppressionInfo_t
{
    uint8_t ADCChannel; /**< The ADC channel */
    uint8_t MaxConsecutive; /**< The maximum consecutive transient packets to process*/
    uint16_t MinThreshold;  /**< The minimum threshold */
    uint16_t MaxThreshold;  /**< The maximum threshold */
    uint8_t CalibrationWeight;  /**< The calibration weight */

} TransientSuppressionInfo_t;
#pragma pack()

/**
 * @fn void CustomMeas_ProcessTransientSuppression( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
 *
 * @brief Custom meas process transient suppression
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 */
void CustomMeas_ProcessTransientSuppression( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
/**
 * @fn void CustomMeas_TransientSuppressionPreProcessDebug(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);
 *
 * @brief Custom meas pre-process debug processing
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 */
void CustomMeas_TransientSuppressionPreProcessDebug( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn void CustomMeas_TransientSuppressionPostProcessDebug(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);
 *
 * @brief Custom meas post-process debug processing
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 */
void CustomMeas_TransientSuppressionPostProcessDebug( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

#ifdef __cplusplus
}
#endif

#endif // _CUSTOMMEASTRANSIENTSUPPRESSION_H__

/**
 * @}
 */

