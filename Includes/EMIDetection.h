/*--------------------------------------------------------------------------*\

    Filename       : EMIDetection.h
    Description    : declaration of EMIDetection module
  ------------------
    Date           : 2020-08-27
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/
#ifndef __EMIDETECTION_H__
#define __EMIDETECTION_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

//-------------------------------------------------------------------------------------------------
// EMI detection related structures
// ------------------------------------------------------------------------------------------------

#pragma pack(1)

/** EMI Detection config */
typedef struct _EMIDetectionConfig_t
{
    uint32_t* pRowCongruenceData;   /**< pointer to the row congruence */
    uint32_t* pColumnCongruenceData;/**< pointer to the column congruence */
    uint8_t NumRows;                /**< Number of rows */
    uint8_t NumColumns;             /**< Number of columns */
    uint8_t CongruenceAvgDepth;     /**< Depth of the congruence average */
    uint8_t EMIDetectionEnabled;    /**< The emi detection enabled */

} EMIDetectionConfig_t;

/** EMI Detection Data */
typedef struct _EMIDetectionData_t
{
    uint8_t CongruenceAvgCount; /**< Number of congruence averages */

} EMIDetectionData_t;

/** EMI Detection Info */
typedef struct _EMIDetectionInfo_t
{
    EMIDetectionConfig_t* pEMIDetectionConfig;    /**< The EMI Detection configuration */
    EMIDetectionData_t* pEMIDetectionData;        /**< Information describing the EMI Detection */

} EMIDetectionInfo_t;

#pragma pack()

//-------------------------------------------------------------------------------------------------
// EMI detection related functions
// ------------------------------------------------------------------------------------------------

/**
 * Emi detection reset
 *
 * @param [in,out] pEMIDetectionInfo If non-null, information describing the emi detection.
 *
 * @returns An int32_t.
 */
int32_t EMIDetection_Reset(EMIDetectionInfo_t* pEMIDetectionInfo);

/**
 * Emi detection process
 *
 * @param [in,out] pEMIDetectionInfo If non-null, information describing the emi detection.
 * @param          pRawFrameData    Information describing the raw frame.
 *
 * @returns An int32_t.
 */
int32_t EMIDetection_Process(EMIDetectionInfo_t* pEMIDetectionInfo, const int16_t* pRawFrameData);

#ifdef __cplusplus
}
#endif

#endif //__EMIDETECTION_H__
