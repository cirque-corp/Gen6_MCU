/*--------------------------------------------------------------------------*\

    Filename       : EMIDetection.c
    Description    : implementation of EMIDetection module
  ------------------
    Date           : 2020-08-27
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "Config_QuickMeasView.h"
#include "QuickMeasView.h"
#include "Congruence.h"
#include "EMIDetection.h"

    int32_t EMIDetection_Reset(EMIDetectionInfo_t* pEMIDetectionInfo)
    {
        // zero init working ram
        memset(pEMIDetectionInfo->pEMIDetectionData, 0, sizeof(EMIDetectionData_t));
        pEMIDetectionInfo->pEMIDetectionData->CongruenceAvgCount = 0;

        return 0;
    }

    int32_t EMIDetection_Process(EMIDetectionInfo_t* pEMIDetectionInfo, const int16_t* pRawFrameData)
    {
        EMIDetectionConfig_t* pConfig = pEMIDetectionInfo->pEMIDetectionConfig;

        if (pConfig->EMIDetectionEnabled)
        {
            memset(pConfig->pColumnCongruenceData, 0, sizeof(pConfig->pColumnCongruenceData[0]) * pConfig->NumColumns);
            memset(pConfig->pRowCongruenceData, 0, sizeof(pConfig->pRowCongruenceData[0]) * pConfig->NumRows);

            CongruenceData_t congruenceData;
            congruenceData.pTargetImage = pRawFrameData;
            congruenceData.pBaselineImage = NULL;
            congruenceData.numColumns = pConfig->NumColumns;
            congruenceData.numRows = pConfig->NumRows;
            congruenceData.pColumnCongruences = pConfig->pColumnCongruenceData;
            congruenceData.pRowCongruences = pConfig->pRowCongruenceData;
            congruenceData.calculateColumns = true;
            congruenceData.calculateRows = true;

            CalculateImageCongruence2(&congruenceData);

            #if (DEBUG_TRACING == 1)
            if (QMV_IS_ENABLED(QMV_EMIRejection))
            {
                int16_t qmvBuf[] = {
                    (int16_t)-100,
                };

                QuickMeasView_SendMeasPacket(QMV_EMIRejection, QmvId_EMIDetection_Data, sizeof(qmvBuf) / sizeof(qmvBuf[0]), 1, qmvBuf);
            }
            #endif // DEBUG_TRACING
        }

        return 0;
    }

#ifdef __cplusplus
}
#endif
