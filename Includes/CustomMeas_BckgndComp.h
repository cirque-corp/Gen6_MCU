/**
 ******************************************************************************
 * @file    CustomMeas_BckgndComp.h
 * @brief   This file contains the declarations for the background comp
 *
 * @date    2019-10-01
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

 /** @addtogroup CustomMeasBackgroundComp Custom Meas Background Comp
  * @brief Custom Meas Background Comp
  * @{
  */

#ifndef _COMP_H_
/** @cond GUARD_MACRO */
#define _COMP_H_ /**< Guard macro */
/** @endcond */

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "CustomMeas.h"


#pragma pack(1)
/**
 * @struct compParameters_t
 *
 * @brief These are the parameters used to tune the comp algorithm
 */
typedef struct
{
	uint16_t framesBetweenComps;		/**< adjust comp every framesBetweenComps frames */
	int16_t compNegativityThreshold;	/**< if the processed reading is blow this value assume you can/should adjust the comp quickly */
	int16_t compSpeedThreshold;			/**< if the processed reading is between compNegativityThreshold and compSpeedThreshold you can adjust it quickly */
	int16_t activityThreshold;			/**< if the processed reading is above this value assume the hand is nearby and comp very slowly */
	uint16_t activityTimeout;			/**< assume the hand is nearby, even after it leaves, for this number of frames (give it time to get away) */
} compParameters_t;
#pragma pack()

/**
 * @struct compState_t
 *
 * @brief The comp algorithm state.
 */
typedef struct
{
	uint16_t frameCounter;		/**< The frame counter */
	uint16_t activityCounter;   /**< The activity counter */
	bool firstComp;				/**< True to first component */
	bool handActive;			/**< True to hand active */
	bool compNow;				/**< True to component now */
	int32_t compCount;			/**< for debug */
} compState_t;

/**
 * @fn void Comp_ForceComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);
 *
 * @brief force compensation
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 * @param 		   groupId			   Identifier for the group.
 */
void Comp_ForceComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);

/**
 * @fn bool Comp_Process(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);
 *
 * @brief Comp process
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 * @param 		   groupId			   Identifier for the group.
 *
 * @return True if it succeeds, false if it fails.
 */
bool Comp_Process(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);

#ifdef __cplusplus
}
#endif

#endif // _COMP_H_

/**
 * @}
 */
