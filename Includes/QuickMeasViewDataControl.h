#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    QuickMeasViewDataControl.h
 * @brief   This file contains the declaration of the QuickMeasView
 * 		    channels and enable controls
 *
 * @date    2016-04-24
 * @copyright (C) 2016 by Cirque Corporation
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

#ifndef __QUICK_MEAS_VIEW_DATA_CONTROL_H__
/** @cond GUARD_MACRO */
#define __QUICK_MEAS_VIEW_DATA_CONTROL_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include "Config_QuickMeasView.h"

/** Quick Meas View packet IDs */
typedef enum {
    QmvId_Image_PreDemux,
    QmvId_Image_PostDemux,
    QmvId_Image_PostComp,
    QmvId_Image_Comp,
    QmvId_Image_FactoryComp,
    QmvId_Image_PreContactFinding,
    QmvId_Image_StickPointer,

    QmvId_Noise_Level,
    QmvId_Noise_FreqChange,

    QmvId_Security_Status,
    QmvId_Security_PowerOnResetCongruenceCheck,
    QmvId_Security_SensorDisconnectCheck,
    QmvId_Security_TappedSenseLineCheck,

    QmvId_Contacts_Found,
    QmvId_Contacts_SentToHost,

    QmvId_Noise_RawData,
    
    QmvId_IdleDetect,

    QmvId_IdleDetect_Accumulation,
    QmvId_IdleDetect_MeasData,


    QmvId_Image_PreDemux_SplitAllOnes,


    QmvId_SingleAxis_PreDemux,
    QmvId_SingleAxis_PostDemux,
    QmvId_SingleAxis_PostComp,
    QmvId_SingleAxis_Contacts,

    QmvId_Contacts_0_Image,
    QmvId_Contacts_1_Image,
    QmvId_Contacts_2_Image,
    QmvId_Contacts_3_Image,
    QmvId_Contacts_4_Image,


    /* Enter temporary IDs here. If they would be helpful long term, add them above. */
    QmvId_Comp_CompEvalData = 100,

	QmvId_StickPointer_ScaledOffsetToAvg = 150,
	QmvId_StickPointer_SPAbs = 151,
	QmvId_StickPointer_Raw = 152,

	QmvId_EMIRejection_Tuning = 160,
    QmvId_EMIDetection_Data = 161,

    QmvId_PadProx_Meas = 234,
    QmvId_PadProx_Calibration = 235,
    QmvId_PadProx_Combined = 236,
    
    QmvId_GripProx_Processed = 244,
    QmvId_GripProx_Calibration = 245,
    QmvId_GripProx_Reordered = 246,
    QmvId_GripProx_Trigger = 247,
    
    QmvId_IMU_Data = 250,

	QmvId_RadiCal_NeighborMap = 260,
	QmvId_RadiCal_ConfidenceLevels = 261,
	QmvId_RadiCal_References = 262,
	QmvId_RadiCal_CellBankValues = 263,
    //QmvId_RadiCal_??? = 264,
    QmvId_RadiCal_OutOfRangeWhileConfidentCounts = 265,
	QmvId_RadiCal_EvalData = 266,
	QmvId_RadiCal_LastCellDiffs = 267,
	QmvId_RadiCal_PostCal = QmvId_Image_PostComp, // for backward compatibility of tools using postcomp data

	QmvId_AxisSwap_EvalData = 280,

	QmvId_ObjectDetect_PreCal = 290,
	QmvId_ObjectDetect_Cal = 291,
	QmvId_ObjectDetect_PostCal = 292,
	QmvId_ObjectDetect_EvalData = 293,

	QmvId_Filter_AccelDampener_JerkAvg = 294,

	QmvId_Extraction_1C_CollapsedRowColumn_Raw = 300,
	QmvId_Extraction_1C_CollapsedRowColumn_PostDemux = 301,
	QmvId_Extraction_1C_CollapsedRowColumn_Cal = 302,
	QmvId_Extraction_1C_CollapsedRowColumn_PostCal = 303,
	QmvId_Extraction_1C_Contact = 310,
	QmvId_Extraction_1C_EvalData = 311,

	QmvId_XyfTrack_ContactDiameter = 313,

	QmvId_Profiling_TimingEvent = 320,
    QmvId_HostProfiling_Data = 321,

	QmvId_Noise_EvalData = 330,
	QmvId_Noise_EvalDataFull = 331,
	
	QmvId_Filter_EvalData = 360,
	
	QmvId_RLE_PostCal = 2002,
    
	QmvId_SenseAI_Features = 370,
	QmvId_SenseAI_LabeledFeatures = 371,
    
    QmvId_Image_PostDemux_PreMultiPassProcess = 380,
    
	QmvId_XYFGridData = 23456,
    QmvId_CongruenceData = 0xABCD, //43981
    QmvId_All_Packets = 0xFFFE,
    QmvId_Text = 0xFFFF
} QMV_PacketId_t;

#endif // __QUICK_MEAS_VIEW_DATA_CONTROL_H__


#ifdef __cplusplus
}
#endif
