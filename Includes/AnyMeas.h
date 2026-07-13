/**
 ******************************************************************************
 * @file    AnyMeas.h
 * @brief   This file contains the declaration of the AnyMeas measurement task
 *
 * @date    2017-10-01
 * @copyright (C) 2017 by Cirque Corporation
 *
 * @attention
 *
 * This Software is copyrighted and owned by Cirque Corporation and is being
 * licensed, not sold.  Licensee acknowledges that the Software contains
 * copyrighted and proprietary material and Licensee may not decompile,
 * reverse engineer or otherwise reduce the object code form of the
 * Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
 * or create derivative works based upon the Software in whole or in part.
 * Licensee may not remove any copyright or other proprietary notices from
 * the Software.  Licensee may not copy or reproduce the Software.  Cirque
 * Corporation does not grant any express or implied right to Licensee
 * under any patents, copyrights, trademarks, trade secret or any other
 * intellectual property or proprietary right.
 *
 ******************************************************************************
 */

/** @addtogroup AnyMeasMeasurementTaskGeneric AnyMeas Measurement Task (Generic)
 * @brief AnyMeas Measurement Task (Generic)
 * @{
 */
 
#ifndef __ANYMEAS_H__
#define __ANYMEAS_H__

#include <stdint.h>
#include <stdbool.h>

/**
 * AnyMeasConfig_t
 *
 * @brief any meas configuration.
 */
typedef struct AnyMeasConfig_t
{
    uint16_t NumMeas;				/**< Number of meas */
    uint16_t StartIndex;            /**< Meas start index */
    
} AnyMeasConfig_t;

/** @brief Values that represent any meas states. */
typedef enum AnyMeasStates
{
    AnyMeasState_Idle,  /**< An enum constant representing any meas state idle option */
    AnyMeasState_Active, /**< An enum constant representing any meas state active option */
	AnyMeasState_FrameComplete, /**< An enum constant representing any meas state frame complete option */

} AnyMeasStates;

/**
 * AnyMeasInfo_t
 *
 * @brief any meas info forward declaration.
 */
typedef struct AnyMeasInfo_t AnyMeasInfo_t;

/**
 * AnyMeasTaskInfo_t
 *
 * @brief any meas task info forward declaration.
 */
typedef struct AnyMeasTaskInfo_t AnyMeasTaskInfo_t;

/**
 * @fn void AnyMeas_Init( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );
 *
 * @brief AnyMeas initialization.
 *
 * @param [in,out] pAnyMeasTaskInfo Pointer to the AnyMeas task info.
 */
void AnyMeas_Init( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );

/**
 * @fn void AnyMeas_StartFrame( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );
 *
 * @brief AnyMeas tracking start frame.
 *
 * @param [in,out] pAnyMeasTaskInfo Pointer to the AnyMeas task info.
 *
 * @return true if it succeeds, false if it fails.
 */
bool AnyMeas_StartFrame( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );

/**
 * @fn bool AnyMeas_IsFrameComplete( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );
 *
 * @brief AnyMeas tracking is frame complete.
 *
 * @param [in,out] pAnyMeasTaskInfo Pointer to the AnyMeas task info.
 *
 * @return true if it succeeds, false if it fails.
 */
bool AnyMeas_IsFrameComplete( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );

/**
 * @fn void AnyMeas_ProcessFrame( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );
 *
 * @brief AnyMeas process frame.
 *
 * @param [in,out] pAnyMeasTaskInfo Pointer to the AnyMeas task info. 
 *  
 */ 
void AnyMeas_ProcessFrame( AnyMeasTaskInfo_t* pAnyMeasTaskInfo );

#endif // __ANYMEAS_H__

/**
 * @}
 */

