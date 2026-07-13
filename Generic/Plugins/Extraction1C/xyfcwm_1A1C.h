/**
 ******************************************************************************
 * @file    xyfcwm_1A1C.h
 * @brief   This file contains the declaration of the xyfcwm_1A1C extraction
 *          algorithm.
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

/** @addtogroup CRQ_IT Integrated Touch
 * @{
 */

/** @addtogroup CRQ_IT_Common Project Common
 * @{
 */

/** @addtogroup CRQ_IT_Common_Core Core
 * @{
 */

/** @addtogroup CRQ_Extraction Extraction
 * @{
 */

/** @addtogroup CRQ_OneContactExtraction One Contact Extraction
 * @{
 */

/** @addtogroup xyfcwm_1A1C xyfcwm_1A1C
 * @brief xyfcwm_1A1C
 * @{
 */

#ifndef __XYF1A1C_H_INC__
#define __XYF1A1C_H_INC__

#define NUM_W_1A1C (9)  /**< Number of w 1 a 1 cs */
#define PROFILE_MASK_SCALER_1A1C (38)   /**< The profile mask scaler 1 a 1 c */

#define NUM_CNTS_PER_I_1A1C   (256) /**< Number of cnts per i 1 a 1 cs */
#define CNTS_PER_I_SHIFT_1A1C (8)   /**< The cnts per i shift 1 a 1 c */
#define CNTS_PER_I_UP_1A1C   (2)	/**< The cnts per i up 1 a 1 c */
#define CNTS_PER_I_DOWN_1A1C (6)	/**< The cnts per i down 1 a 1 c */

/**
 * @fn void XYF_CalcWeightedMulti_1A1C(uint16_t* pFX, uint16_t* pFZX, uint8_t NumMeas, int32_t* pMeasArray);
 *
 * @brief Xyf calculate weighted multi 1 a 1 c.
 *
 * @param [in,out] pFX		  If non-null, the effects.
 * @param [in,out] pFZX		  If non-null, the fzx.
 * @param NumMeas			  Number of meas.
 * @param [in,out] pMeasArray If non-null, array of meas.
 */
void XYF_CalcWeightedMulti_1A1C(uint16_t* pFX, uint16_t* pFZX, uint8_t NumMeas, int32_t* pMeasArray);

#endif //__XYF1A1C_H_INC__

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

