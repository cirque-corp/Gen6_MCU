/**
 ******************************************************************************
 * @file    CustomMeas_Olympus_AFEConfigData.h
 * @brief   This file contains the declaration of the CustomMeas measurement
 * 			configurataion data for Olympus
 *
 * @date    2020-09-04
 * @copyright (C) 2020 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeas_Olympus_AFEConfigData CustomMeas Olympus AFE Config Data
 * @brief CustomMeas Olympus AFE Config Data
 * @{
 */

#ifndef __CUSTOMMEAS_OLYMPUS_AFE_CONFIG_DATA_H__
#define __CUSTOMMEAS_OLYMPUS_AFE_CONFIG_DATA_H__

#include "PatternGen.h"
#include "MeasEngine_Olympus.h"
#include "AFEConfig.h"
#include "Sensor.h"

extern const uint8_t CustomMeas_GainCfgTableSize;	/**< Size of the custom meas gain configuration table */
extern const uint8_t CustomMeas_GlobalOffsetTableSize;   /**< Size of the custom meas global offset table */
extern const uint8_t CustomMeas_ChannelOffsetMultTableSize;  /**< Size of the custom meas channel offset multiply table */
extern const uint8_t CustomMeas_ToggleFreqTableSize; /**< Size of the custom meas toggle frequency table */
extern const uint8_t CustomMeas_ApertureLengthTableSize; /**< Size of the custom meas aperture length table */
extern const uint8_t CustomMeas_MutualSelfCapModeTableSize;  /**< Size of the custom meas mutual self capability mode table */
extern const uint8_t CustomMeas_NumWFStartAddressIndices; /**< Number of WFStart address indices */

extern const uint8_t CustomMeas_ElectrodeStatesTable[]; /**< The custom meas electrode states table[] */
extern const GainConfig_t CustomMeas_GainCfgTable[];	/**< The custom meas gain configuration table[] */
extern const GlobalOffsetConfig_t CustomMeas_GlobalOffsetTable[];   /**< The custom meas global offset table[] */
extern const ChannelOffsetMultConfig_t CustomMeas_ChannelOffsetMultTable[]; /**< The custom meas channel offset multiply table[] */
extern const ToggleFreqConfig_t CustomMeas_ToggleFreqTable[];   /**< The custom meas toggle frequency table[] */
extern const ApertureLengthConfig_t CustomMeas_ApertureLengthTable[];   /**< The custom meas aperture length table[] */
extern const MutualSelfCapModeElements CustomMeas_MutualSelfCapModeTable[]; /**< The custom meas mutual self capability mode table[] */
extern const uint8_t CustomMeas_WFStartAddressTable[]; /**< The custom meas WFStart address table[] */

extern Olympus_PatternVector_t CustomMeasPatternVector; /**< The custom meas pattern vector */
extern Olympus_ElectrodeVector_t CustomMeasElectrodeVector; /**< The custom meas electrode vector */
extern Olympus_OffsetVector_t CustomMeasOffsetVector;   /**< The custom meas offset vector */
extern Olympus_Offset2Vector_t CustomMeasOffset2Vector; /**< The custom meas offset 2 vector */
extern Olympus_MiscVector_t CustomMeasMiscVector;   /**< The custom meas misc vector */
extern uint32_t CustomMeasFilterData[64];   /**< The custom meas filter data[ 64] */
extern uint32_t CustomMeasWFData[64];   /**< The custom meas wf data[ 64] */
extern Olympus_WFandDecimationData_t CustomMeasWFandFilterData; /**< Information describing the custom meas wf and filter */

#endif /* __CUSTOMMEAS_OLYMPUS_AFE_CONFIG_DATA_H__ */

/**
 * @}
 */
