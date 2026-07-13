#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    CompEval.h
 * @brief   This file contains the definition of the comp eval data
 *
 * @date    2018-12-11
 * @copyright (C) 2018 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifndef __COMPEVAL_H__
 /** @cond GUARD_MACRO */
#define __COMPEVAL_H__
/** @endcond */

#pragma pack(1)
/**
 * @brief calibration eval data. This structure MUST have an even number of bytes as it 
 *		  gets disguised as QMV meas data.
 */
typedef struct _CompEvalData
{
	uint16_t backgroundCompCounter;			/**< The background component counter */
	
	uint16_t badCongruenceCounter;			/**< The bad congruence counter */
	int32_t compCongruence;					/**< The component congruence */
	int32_t sampleCongruence;				/**< The sample congruence */
	
	uint16_t signalSignAccumCounter;		/**< The signal sign accum counter */
	int16_t signalSignAccum;				/**< The signal sign accum */
	
	uint16_t offsetCorrectionUpdateCounter; /**< The offset correction update counter */
	int16_t cumulativeOffsetCorrection;		/**< The cumulative offset correction */
	uint16_t numOffsetElements;				/**< Number of offset elements */

	uint8_t compCounter_Congruence_Background;  /**< Two compensation counters, top 4-bits for Congruence comp, bottom 4-bits for Background comp */
	uint8_t compCounter_SignalSign_AllSignalPositive;   /**< Two compensation counters, top 4-bits for Signal Sign comp, bottom 4-bits for All Signal Positive comp */
	uint8_t compCounter_AllSignalNegative_OffsetCorrection;  /**< Two compensation counters, top 4-bits for All Signal Negative comp, bottom 4-bits for Offset Correction */
	uint8_t pendingCompRequests;  /**< A bitmask of pending compensation requests coming from the various algorithms. Use the various COMPFLAG__* defines as bitmasks */

} CompEvalData;
#pragma pack()

/**
 * @fn void CompEvalData_Process(CompData_t* pCompData);
 *
 * @brief Package and send the comp eval data
 *
 * @param [in,out] pCompData If non-null, information describing the component.
 */
void CompEvalData_Process(CompData_t* pCompData);

#endif // __COMPEVAL_H__

#ifdef __cplusplus
}
#endif
