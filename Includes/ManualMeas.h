#ifndef __MANUAL_MEAS_H__
#define __MANUAL_MEAS_H__

#include "MeasEngine_Olympus.h"
#include "Config_ManualMeas.h"

#if REAL_HW == 1

#else


#endif

void ManualMeas_ResetMeasSet();

void ManualMeas_InitMeasSet();

bool ManualMeas_Init(const Config_ManualMeas_RO_t * configRO);

MeasEngineStatus_t ManualMeas_StartMeas(MeasEngine_Olympus_t *measEngine);

uint8_t ManualMeas_Process(MeasEngine_Olympus_t *measEngine);

bool ManualMeas_IsMeasRequested();

bool ManualMeas_IsMeasurementComplete(MeasEngine_Olympus_t *measEngine);

void ManualMeas_FinishTransaction(MeasEngine_Olympus_t *measEngine);


#endif //__MANUAL_MEAS_H__
