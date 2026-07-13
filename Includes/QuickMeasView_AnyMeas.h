#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    QuickMeasView_AnyMeas.h
 * @brief   This file contains the declaration of the QuickMeasView
 * 		    interface specific to AnyMeas
 *
 * @date    2019-07-09
 * @copyright (C) 2019 by Cirque Corporation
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

#ifndef __QUICK_MEAS_VIEW_ANYMEAS_H__
/** @cond GUARD_MACRO */
#define __QUICK_MEAS_VIEW_ANYMEAS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

#include "AnyMeas.h"

// include AFE specific structure definitions
#if (ANYMEAS_AFE_TYPE == 2)
    #include "AnyMeas_Rushmore.h"
#elif (ANYMEAS_AFE_TYPE == 3)
    #error FLARE has been deprecated
#elif (ANYMEAS_AFE_TYPE == 4)
    #include "AnyMeas_Olympus.h"
#else
    #error NO AFE DEFINED
#endif

/**
 * @fn void QuickMeasView_SendCompactedAnyMeasResults( uint8_t QMVInfoIndex, uint16_t ChannelID, AnyMeasTaskInfo_t* pAnyMeasTaskInfo, uint16_t MeasStartIndex, uint16_t MeasEndIndex );
 *
 * @brief Quick meas view send compacted any meas results
 *
 * @param 		   QMVInfoIndex	    Zero-based index of the qmv information.
 * @param 		   ChannelID	    Identifier for the channel.
 * @param [in,out] pAnyMeasTaskInfo If non-null, information describing any meas task.
 * @param 		   MeasStartIndex   Zero-based index of the meas start.
 * @param 		   MeasEndIndex	    Zero-based index of the meas end.
 */
void QuickMeasView_SendCompactedAnyMeasResults( uint8_t QMVInfoIndex, uint16_t ChannelID, 
												AnyMeasTaskInfo_t* pAnyMeasTaskInfo,
												uint16_t MeasStartIndex, uint16_t MeasEndIndex );

/**
 * @fn void QuickMeasView_SendCompactedResults( uint8_t QMVInfoIndex, uint16_t ChannelID, AnyMeasTaskInfo_t* pAnyMeasTaskInfo, uint16_t MeasStartIndex, uint16_t MeasEndIndex, uint16_t* pResultArray );
 *
 * @brief Quick meas view send compacted results (from array formatted like AnyMeasResults)
 *
 * @param 		   QMVInfoIndex	    Zero-based index of the qmv information.
 * @param 		   ChannelID	    Identifier for the channel.
 * @param [in,out] pAnyMeasTaskInfo If non-null, information describing any meas task.
 * @param 		   MeasStartIndex   Zero-based index of the meas start.
 * @param 		   MeasEndIndex	    Zero-based index of the meas end.
 * @param 		   pResultArray	    pointer to the result array.
 */
void QuickMeasView_SendCompactedResults( uint8_t QMVInfoIndex, uint16_t ChannelID, 
												AnyMeasTaskInfo_t* pAnyMeasTaskInfo,
												uint16_t MeasStartIndex, uint16_t MeasEndIndex,
												uint16_t* pResultArray);

#endif // __QUICK_MEAS_VIEW_ANYMEAS_H__


#ifdef __cplusplus
}
#endif
