/**
 ******************************************************************************
 * @file    AnyMeas_Olympus.h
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
 
#ifndef __ANYMEAS_OLYMPUS_H__
#define __ANYMEAS_OLYMPUS_H__

#include "MeasEngine_Olympus.h"

/**
 * AnyMeasInfo_t.
 *
 * @brief any meas information.
 */
struct AnyMeasInfo_t
{
    uint16_t ChannelID;				/**< Identifier for the channel */
    bool bInvertResults;			/**< True to invert results */
    uint8_t PatternIndex;          	/**< Zero-based index of the pattern configuration */
    uint8_t ElectrodeIndex;			/**< Zero-based index of the electrode configuration */
    uint8_t OffsetIndex;			/**< Zero-based index of the offset configuration */
    uint8_t MiscIndex;				/**< Zero-based index of the miscellaneous configuration */
    uint8_t MeasResultIndex;		/**< Zero-based index of the meas result */
    bool XHot;		                /**< True to treat pattern like a 1-hot*/
    uint16_t ADCChannelMask;			/**< Bitmask of the ADC channels used in the measurement */

};

/**
 * AnyMeasTaskInfo_t.
 *
 * @brief Defines an alias representing information describing the AnyMeas task.
 */
struct AnyMeasTaskInfo_t
{
    AnyMeasStates AnyMeasState;								/**< State of any meas */
    uint8_t NumResultsPerMeas;								/**< Number of results per meas */
        
    AnyMeasInfo_t* pAnyMeasInfoArray;						/**< Array of any meas informations */
    uint16_t AnyMeasInfoArraySize;							/**< Size of any meas information array, read-only*/
        
    Olympus_PatternVector_t* pPatternArray;					/**< Array of patterns */
    uint16_t PatternArraySize;								/**< Size of the pattern array, read-only */
        
    Olympus_ElectrodeVector_t* pElectrodeArray;				/**< Array of ADC configurations */
    uint16_t ElectrodeArraySize;							/**< Size of the configuration array, read-only */
    
    Olympus_OffsetVector_t* pOffsetArray;					/**< Array of offset data */
    uint16_t OffsetArraySize;								/**< Size of the offset array, read-only */
    
    Olympus_Offset2Vector_t* pOffset2Array;					/**< Array of offset2 data */
    uint16_t Offset2ArraySize;								/**< Size of the offset array, read-only */
    
    Olympus_MiscVector_t* pMiscArray;						/**< Array of miscellaneous data */
    uint16_t MiscArraySize;									/**< Size of the miscellaneous array, read-only */
    
    Olympus_MeasurementResult_t* pResultsArray;				/**< Array of results */
    uint16_t ResultsArraySize;								/**< Size of the result array, read-only */
    
    Olympus_WFandDecimationData_t* pFilterAndWFData;		/**< Filter and Waveform data */
    uint16_t FilterAndWFDataSize;							/**< Number of Filter and Waveform data structures, read-only */
    
    MeasEngine_Olympus_t* pMeasEngine;						/**< The meas engine */
    MeasEngineSet_Olympus_t* pMeasEngineSet;				/**< the meas engine set */
    MeasEngineDescriptor_Olympus_t* pMeasEngineDescriptor; 	/**< Information describing the meas engine */
    
    uint32_t MeasIndex;										/**< Zero-based index of the meas */
    AnyMeasConfig_t* pAnyMeasConfig;						/**< Pointer to AnyMeasConfig_t */

};

#endif // __ANYMEAS_OLYMPUS_H__

/**
 * @}
 */

