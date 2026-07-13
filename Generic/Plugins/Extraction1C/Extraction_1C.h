/**
 ******************************************************************************
 * @file    Extraction_1C.h
 * @brief   This file contains the declaration of the one-contact extraction
 *          interface.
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

/** @addtogroup OneContactExtraction One Contact Extraction Interface
 * @brief One Contact Extraction Interface
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXTRACTIONLIB_1C_H__
#define __EXTRACTIONLIB_1C_H__

#if !defined(EXTRACTION_1C__MAX_AXIS_ELEMENTS)
/**
 * @def EXTRACTION_1C__MAX_AXIS_ELEMENTS
 *
 * @brief A macro that defines extraction 1 c maximum axis elements.
 */
#define EXTRACTION_1C__MAX_AXIS_ELEMENTS   32  
#endif

#if !defined(EXTRACTION_1C__MAX_CONTACTS)
/**
 * @def EXTRACTION_1C__MAX_CONTACTS
 *
 * @brief A macro that defines extraction 1 c maximum contacts.
 */
#define EXTRACTION_1C__MAX_CONTACTS        1
#endif

#if !defined(EXTRACTION_1C__NUM_CNTS_PER_INDEX)
/**
 * @def EXTRACTION_1C__NUM_CNTS_PER_INDEX
 *
 * @brief A macro that defines extraction 1 c number cnts per index.
 */
#define EXTRACTION_1C__NUM_CNTS_PER_INDEX  256
#endif

/**
 * @typedef struct ContactInfo1C
 *
 * @brief Defines an alias representing the contact information 1 c.
 */
#pragma pack(1)
typedef struct ContactInfo1C
{
    uint16_t X; /**< The uint16_t to process */
    uint16_t Y; /**< The uint16_t to process */
    uint16_t  Zx;   /**< The zx */
    uint16_t  Zy;   /**< The zy */
    
} ContactInfo1C;

/**
 * @typedef struct Extraction1C_ResultInfo
 *
 * @brief Defines an alias representing information describing the extraction 1 c result.
 */
typedef struct Extraction1C_ResultInfo
{
    uint8_t ContactBits;	/**< The contact bits */
    uint8_t Reserved[3];	/**< The reserved bits */
    ContactInfo1C ContactInfoArray[EXTRACTION_1C__MAX_CONTACTS];	/**< The contact information array[ extraction 1 c maximum contacts] */
   
} Extraction1C_ResultInfo;

/**
 * @typedef struct Extraction1C_SourceInfo
 *
 * @brief Defines an alias representing information describing the extraction 1 c source.
 */
typedef struct Extraction1C_SourceInfo
{
    uint8_t NumXIndeces;	/**< Number of x coordinate indeces */
    uint8_t NumYIndeces;	/**< Number of y coordinate indeces */
    
    uint16_t RawZxMin;  /**< The raw zx minimum */
    uint16_t RawZyMin;  /**< The raw zy minimum */
    
    uint8_t  reserved[2];   /**< 32-bit alignment */

    int16_t* pMeasData; /**< Information describing the meas */
    
    Extraction1C_ResultInfo* pLastExtractionResults;	/**< The last extraction results */
    
} Extraction1C_SourceInfo;
#pragma pack()

/**
 * @fn void Extraction_1C( Extraction1C_SourceInfo* pExtractionSource, Extraction1C_ResultInfo* pExtractionResults )
 *
 * @brief Extraction 1 c using 2d X/Y image data.
 *
 * @param [in,out] pExtractionSource  If non-null, the extraction source.
 * @param [in,out] pExtractionResults If non-null, the extraction results.
 */
void Extraction_1C( Extraction1C_SourceInfo* pExtractionSource, Extraction1C_ResultInfo* pExtractionResults );

/**
 * @fn void Extraction_1C_RC( Extraction1C_SourceInfo* pExtractionSource, Extraction1C_ResultInfo* pExtractionResults )
 *
 * @brief Extraction 1 c using row and column data.
 *
 * @param [in,out] pExtractionSource  If non-null, the extraction source.
 * @param [in,out] pExtractionResults If non-null, the extraction results.
 */
void Extraction_1C_RC(Extraction1C_SourceInfo* pExtractionSource, Extraction1C_ResultInfo* pExtractionResults);

/**
 * @fn void Extraction_1C_xAxisFromMultiYExclusive(Extraction1C_SourceInfo* pExtractionSource, Extraction1C_ResultInfo* pExtractionResults)
 *
 * @brief Extraction 1c for one axis using multiple rows of X axis data, like a large panel.
 *        x axis are sense data, y axis is groups of drive electrodes. 
 *        example: pExtractionSource->pMeasData contains a 22 x 4 X/Y array of results consisting 
 *                 of 4 measurements (y drive groups) each having 22 results (x sense groups)
 *        
 *                                    x sense  
 *         0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17 18 19 20 21 22 
 *   y   0 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  
 *       1 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |   Row 0
 *   d   2 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  
 *   r    
 *   i   3 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |    
 *   v   4 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |   Row 1
 *   e   5 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  
 *     
 *   g   6 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  
 *   r   7 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |   Row 2
 *   o   8 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  
 *   u     
 *   p   9 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |    
 *   s  10 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |   Row 4 
 *      11 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  
 *  
 * @param [in,out] pExtractionSource  If non-null, the extraction source.
 * @param [in,out] pExtractionResults If non-null, the extraction results.
 */
void Extraction_1C_xAxisFromMultiYExclusive(Extraction1C_SourceInfo* pExtractionSource, Extraction1C_ResultInfo* pExtractionResults);

#endif // __EXTRACTIONLIB_1C_H__

#ifdef __cplusplus
}
#endif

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
