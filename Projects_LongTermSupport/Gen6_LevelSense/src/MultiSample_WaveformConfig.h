/*
 * MultiSample_WaveformConfig.h
 *
 *  This file contains the filter and waveform configuration data for MultiSample measurements.
 *  These measurements are designed to be able to better detect studs in self-cap measurements. 
 *  Created on: 2026-07-31
 */ 
#ifndef MULTISAMPLE_WAVEFORMCONFIG_H_
#define MULTISAMPLE_WAVEFORMCONFIG_H_

#include "MeasEngine_Olympus.h"

extern const Olympus_MiscVector_t MultiSample_Misc[];
extern const Olympus_WFandDecimationData_t MultiSample_FilterAndWF;

#endif // MULTISAMPLE_WAVEFORMCONFIG_H_
