#ifdef __cplusplus
extern "C" {
#endif

#ifndef __AXISSWAP_H__
/** @cond GUARD_MACRO */
#define __AXISSWAP_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "Extraction1C/Extraction_1C.h"
#include "Plugin_Extraction1C.h"
#include "BalancedCombiner.h"

#ifndef DIMENSION_IMAGE_X
#define DIMENSION_IMAGE_X (24)
#endif

#pragma pack(1)

///** Const data pertaining AxisSwap */
//typedef struct AxisSwap_RO_t
//{
//    // no RO data
//
//} AxisSwap_RO_t;

/** RW data pertaining AxisSwap */
typedef struct AxisSwap_RW_t
{
    uint16_t hadXto1CxSwitchThreshold;  /**< The hadx to 1c x switch threshold */
    uint16_t disengage1CThreshold; /**< The disengage 1c threshold */
    BalancedCombinerInfo_t balancedCombinerInfo;    /**< Information describing the balanced combiner */
    Extraction1CInfo extraction1CInfo;  /**< Information describing the extraction 1c */

} AxisSwap_RW_t;

/** Non-persistant RAM pertaining to AxixSwap */
typedef struct AxisSwap_NonPersist_t
{
    uint16_t engage1CCount; /**< Number of engage 1 cs */
    int16_t  axisSwapComp[DIMENSION_IMAGE_X * 2]; /**< The axis swap comp[ drive count* 2] */
    uint16_t RESERVED_FOR_WORD_ALIGNMENT; /**< makes size of struct a multiple of word size */

} AxisSwap_NonPersist_t;

/** AxixSwap data elements */
typedef struct AxisSwapInfo_t
{
    //AxisSwap_RO_t* pRO; /**< The ro */
    AxisSwap_RW_t* pRW; /**< The rw */
    AxisSwap_NonPersist_t* pRWNP;   /**< The rwnp */

} AxisSwapInfo_t;

#pragma pack()

/**
 * Axis swap process meas
 *
 * @param [in,out] pInfo            If non-null, the information.
 * @param [in,out] pCombBal0Results If non-null, the comb balance 0 results.
 * @param [in,out] pCombBal1Results If non-null, the comb balance 1 results.
 * @param          bIsComp          True if is component, false if not.
 */
void AxisSwap_ProcessMeas(AxisSwapInfo_t* pInfo, int16_t* pCombBal0Results, int16_t* pCombBal1Results, bool bIsComp);

/**
 * Axis swap process contacts
 *
 * @param [in,out] pInfo     If non-null, the information.
 * @param [in,out] pContacts If non-null, the contacts.
 *
 * @returns An int8_t.
 */
int8_t AxisSwap_ProcessContacts(AxisSwapInfo_t* pInfo, Contacts_t* pContacts);


#endif //__AXISSWAP_H__

#ifdef __cplusplus
}
#endif

