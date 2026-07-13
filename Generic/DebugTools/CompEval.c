/**
 ******************************************************************************
 * @file    CompEval.c
 * @brief   This file contains the implementation of the comp eval data
 *
 * @date    2018-12-11
 * @copyright (C) 2018 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#include "CirqueAPI.h"
#include "CRQ_DebugOutApi.h"
#include "QuickMeasViewDataControl.h"
#include "Plugin_CompAndCorrection.h"
#include "QuickMeasView.h"
#include "CompEval.h"

void CompEvalData_Process(CompData_t* pCompData)
{
	//if(CompEvalData_DebugOutApi->SendByteBuffer == NULL)
	//	return;
	
	CompEvalData compEvalData;
	
	compEvalData.backgroundCompCounter = pCompData->backgroundCompCounter;
	
	compEvalData.badCongruenceCounter = pCompData->badCongruenceCounter;
	compEvalData.compCongruence = pCompData->compCongruence[0];
	compEvalData.sampleCongruence = pCompData->sampleCongruence;
	
	compEvalData.signalSignAccumCounter = pCompData->signalSignAccumCounter;
	compEvalData.signalSignAccum = pCompData->signalSignAccum;
	
	compEvalData.offsetCorrectionUpdateCounter = pCompData->offsetCorrectionUpdateCounter;
	compEvalData.cumulativeOffsetCorrection = pCompData->cumulativeOffsetCorrection;
	compEvalData.numOffsetElements = pCompData->numOffsetElements;

	compEvalData.compCounter_Congruence_Background = ((Config_Plugin_Comp_NonPersist_t*)(pCompData->roConfig->configDataHeader.nonPersistData))->compCounter_Congruence_Background;
	compEvalData.compCounter_SignalSign_AllSignalPositive = ((Config_Plugin_Comp_NonPersist_t*)(pCompData->roConfig->configDataHeader.nonPersistData))->compCounter_SignalSign_AllSignalPositive;
	compEvalData.compCounter_AllSignalNegative_OffsetCorrection = ((Config_Plugin_Comp_NonPersist_t*)(pCompData->roConfig->configDataHeader.nonPersistData))->compCounter_AllSignalNegative_OffsetCorrection;
	compEvalData.pendingCompRequests = ((Config_Plugin_Comp_NonPersist_t*)(pCompData->roConfig->configDataHeader.nonPersistData))->pendingCompRequests;
		
// 							Header                +      Data            +     Footer
//	uint8_t buffer[sizeof(QuickMeasViewHeaderUnion_t) +	sizeof(CompEvalData) + sizeof(uint32_t)];
//
//	if (QuickMeasView_BuildMeasPacket(QmvId_Comp_CompEvalData,
//		sizeof(CompEvalData) / sizeof(int16_t), 1,
//		(int16_t*)&compEvalData, buffer, sizeof(buffer)))
//	{
//		CompEvalData_DebugOutApi->SendByteBuffer(buffer, sizeof(buffer));
//	}
	
	QuickMeasView_SendMeasPacket( QMV_CompEvalData, QmvId_Comp_CompEvalData, 
									sizeof(CompEvalData) / sizeof(int16_t), 1,
									(int16_t*)&compEvalData);
}
