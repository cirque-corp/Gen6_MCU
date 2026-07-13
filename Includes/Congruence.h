/*--------------------------------------------------------------------------*\

    Filename       : Congruence.h
    Description    : declaration of congruence functions
  ------------------
    Date           : 2020-08-28
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifndef __CONGRUENCE_H__
#define __CONGRUENCE_H__

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack (1)
/** congruence data. */
typedef struct CongruenceData_t
{
    const int16_t* pTargetImage;    /**< Target image */
    const int16_t* pBaselineImage;  /**< The baseline image */
    uint16_t numColumns;            /**< Number of columns */
    uint16_t numRows;               /**< Number of rows */
    uint32_t* pColumnCongruences;   /**< The column congruences */
    uint32_t* pRowCongruences;      /**< The row congruences */
    uint32_t imageCongruence;       /**< The image congruence */
    bool calculateColumns;          /**< True to calculate columns */
    bool calculateRows;             /**< True to calculate rows */

} CongruenceData_t;
#pragma pack ()

/**
 * Calculates the image congruence
 *
 * @param [in,out] pCongruenceData If non-null, information describing the congruence.
 */
void CalculateImageCongruence2(CongruenceData_t* pCongruenceData);

#ifdef __cplusplus
}
#endif

#endif //__CONGRUENCE_H__
