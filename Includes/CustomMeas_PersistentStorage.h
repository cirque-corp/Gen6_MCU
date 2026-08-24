/**
 ******************************************************************************
 * @file    CustomMeas_PersistentStorage.h
 * @brief   This file contains the declaration of the CustomMeas persistent
 * 			storage
 *
 * @date    2022-01-31
 * @copyright (C) 2022 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeasPersistentStorageGeneric CustomMeas Persistent Storage (Generic)
 * @brief CustomMeas Persistent Storage (Generic)
 * @{
 */

#ifndef _CUSTOMMEASPERSISTENTSTORAGE_H__
/** @cond GUARD_MACRO */
#define _CUSTOMMEASPERSISTENTSTORAGE_H__/**< Guard macro */
/** @endcond */

#ifdef __cplusplus
extern "C" {
#endif

#include "ProjectConfig.h"

#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"

/** A custom meas persist data t. */
typedef struct CustomMeasPersistData_t
{
    CustomMeasPersistKey_t CustomMeasPersistKey;    /**< The custom meas persist key */
    CustomMeasConfig_t CustomMeasConfig;    /**< The custom meas configuration */
    CustomMeasGroupInfo_t CustomMeasGroupInfoArray[CUSTOMMEAS_NUM_GROUP_INFO_SLOTS];    /**< The custom meas group information array[ custommeas number group information slots] */
    CustomMeasInfo_t CustomMeasInfoArray[CUSTOMMEAS_NUM_INFO_SLOTS];    /**< The custom meas information array[ custommeas number information slots] */
    CustomMeasNoiseConfig_t CustomMeasNoiseConfigArray[CUSTOMMEAS_NUM_RESULT_SLOTS];    /**< The custom meas noise configuration array[ custommeas number result slots] */
    TransientSuppressionInfo_t CustomMeasTransientSuppressionInfoArray[CUSTOMMEAS_NUM_INFO_SLOTS];  /**< The custom meas transient suppression information array[ custommeas number information slots] */
    Olympus_MeasurementResult_t CustomMeasCalibrationArray[CUSTOMMEAS_NUM_RESULT_SLOTS]; /**< The custom meas calibration array[ custommeas number result slots] */

} CustomMeasPersistData_t;

#ifdef __cplusplus
}
#endif

#endif // _CUSTOMMEASPERSISTENTSTORAGE_H__

/**
 * @}
 */

