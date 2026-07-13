/**
 ******************************************************************************
 * @file    QuickMeasView_AnyMeas.c
 * @brief   This file contains the implementation of the QuickMeasView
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

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "PositionInfo.h"
#include "Utils.h"
#include "Config_QuickMeasView.h"
#include "QuickMeasView.h"
#include "CirqueApi.h"
#include "CRQ_DebugOutApi.h"
#include "QuickMeasView_AnyMeas.h"

uint32_t GetNumCompactedResults( AnyMeasTaskInfo_t* pAnyMeasTaskInfo, 
								uint16_t MeasStartIndex, uint16_t MeasEndIndex)
{
    uint32_t numResults = 0;
	
    // loop through specified results
	for( size_t i = MeasStartIndex; i <= MeasEndIndex; i++ )
	{
		// loop through mask bits
		for(size_t j = 0; j < pAnyMeasTaskInfo->NumResultsPerMeas; j++)
		{
			// update num results if ADCChannelMask bit set
			if(((pAnyMeasTaskInfo->pAnyMeasInfoArray[i].ADCChannelMask >> j) & 0x01) != 0)
			{
				numResults++;
			}
		}
	}

	return numResults;
}

void QuickMeasView_SendCompactedAnyMeasResults( uint8_t QMVInfoIndex, uint16_t ChannelID, 
												AnyMeasTaskInfo_t* pAnyMeasTaskInfo,
												uint16_t MeasStartIndex, uint16_t MeasEndIndex )
												
{
    // get num results
	uint32_t numResults = GetNumCompactedResults(pAnyMeasTaskInfo, MeasStartIndex, MeasEndIndex);
													
	// get DebugOutApi
	CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)Cirque_DebugOutApiList[QMV_TRANSPORT(QMVInfoIndex)];
    if( Cirque_DebugOutApi == NULL ) return;
	
	//bail if we can't send the entire buffer and still leave 64+ bytes
	if(!Cirque_DebugOutApi->CanSend(sizeof(QuickMeasViewHeaderUnion_t) + (numResults * 2) + sizeof(uint32_t) + 64))
		return;
	
	// build and send header
	QuickMeasViewHeaderUnion_t tempHeaderUnion;
	tempHeaderUnion.header.quickMeasViewId =  STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_HEADER_ID);
    tempHeaderUnion.header.packetTypeID =     STORE_LITTLE_ENDIAN_16(ChannelID);
	tempHeaderUnion.header.numXAxisElements = STORE_LITTLE_ENDIAN_16(numResults);
    tempHeaderUnion.header.numYAxisElements = STORE_LITTLE_ENDIAN_16(1);
    tempHeaderUnion.header.checksum = STORE_LITTLE_ENDIAN_16(Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum)));
	
	Cirque_DebugOutApi->SendByteBuffer(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.headerBytes));
	
	// loop through meas indeces
	for( size_t i = MeasStartIndex; i <= MeasEndIndex; i++ )
	{
		// get pointer to start of each index's meas results
		int16_t* pMeasData = (int16_t*)pAnyMeasTaskInfo->pResultsArray + 
			(pAnyMeasTaskInfo->pAnyMeasInfoArray[i].MeasResultIndex * pAnyMeasTaskInfo->NumResultsPerMeas);
		
		// loop through meas's results
		for(size_t j = 0; j < pAnyMeasTaskInfo->NumResultsPerMeas; j++)
		{
			// send results if the corresponding bit in the ADCChannelMask is set
            if(((pAnyMeasTaskInfo->pAnyMeasInfoArray[i].ADCChannelMask >> j) & 0x01) != 0)
			{
			#if (IS_BIG_ENDIAN == 1)
				uint8_t tempBuf[2];
				LE_set_u16(tempBuf, (uint16_t)*pMeasData);
				Cirque_DebugOutApi->SendByteBuffer(tempBuf, 2);
			#else
				Cirque_DebugOutApi->SendByteBuffer((uint8_t*)pMeasData, 2);
			#endif
			}
			
			// increment meas result pointer to next result
			pMeasData++;
		}
	}

	// send footer
	Cirque_DebugOutApi->SendLong(QUICKMEASVIEW_FOOTER_ID);
}

void QuickMeasView_SendCompactedResults( uint8_t QMVInfoIndex, uint16_t ChannelID, 
												AnyMeasTaskInfo_t* pAnyMeasTaskInfo,
												uint16_t MeasStartIndex, uint16_t MeasEndIndex,
												uint16_t* pResultArray)
												
{
    // get num results
	uint32_t numResults = GetNumCompactedResults(pAnyMeasTaskInfo, MeasStartIndex, MeasEndIndex);
													
	// get DebugOutApi
	CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)Cirque_DebugOutApiList[QMV_TRANSPORT(QMVInfoIndex)];
    if( Cirque_DebugOutApi == NULL ) return;
	
	//bail if we can't send the entire buffer and still leave 64+ bytes
	if(!Cirque_DebugOutApi->CanSend(sizeof(QuickMeasViewHeaderUnion_t) + (numResults * 2) + sizeof(uint32_t) + 64))
		return;
	
	// build and send header
	QuickMeasViewHeaderUnion_t tempHeaderUnion;
	tempHeaderUnion.header.quickMeasViewId =  STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_HEADER_ID);
    tempHeaderUnion.header.packetTypeID =     STORE_LITTLE_ENDIAN_16(ChannelID);
	tempHeaderUnion.header.numXAxisElements = STORE_LITTLE_ENDIAN_16(numResults);
    tempHeaderUnion.header.numYAxisElements = STORE_LITTLE_ENDIAN_16(1);
    tempHeaderUnion.header.checksum = STORE_LITTLE_ENDIAN_16(Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum)));
	
	Cirque_DebugOutApi->SendByteBuffer(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.headerBytes));
	
	// loop through meas indeces
	for( size_t i = MeasStartIndex; i <= MeasEndIndex; i++ )
	{
		// get pointer to start of each index's results
		int16_t* pMeasData = (int16_t*)pResultArray +
			(pAnyMeasTaskInfo->pAnyMeasInfoArray[i].MeasResultIndex * pAnyMeasTaskInfo->NumResultsPerMeas);
		
		// loop through meas's results
		for(size_t j = 0; j < pAnyMeasTaskInfo->NumResultsPerMeas; j++)
		{
			// send results if the corresponding bit in the ADCChannelMask is set
            if(((pAnyMeasTaskInfo->pAnyMeasInfoArray[i].ADCChannelMask >> j) & 0x01) != 0)
			{
			#if (IS_BIG_ENDIAN == 1)
				uint8_t tempBuf[2];
				LE_set_u16(tempBuf, (uint16_t)*pMeasData);
				Cirque_DebugOutApi->SendByteBuffer(tempBuf, 2);
			#else
				Cirque_DebugOutApi->SendByteBuffer((uint8_t*)pMeasData, 2);
			#endif
			}
			
			// increment meas result pointer to next result
			pMeasData++;
		}
	}

	// send footer
	Cirque_DebugOutApi->SendLong(QUICKMEASVIEW_FOOTER_ID);
}
