/*--------------------------------------------------------------------------*\

    Filename       : EMIRejection.h
    Description    : declaration of EMI rejection module
  ------------------
    Date           : 2020-06-22
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/
#ifndef __EMIREJECTION_H__
#define __EMIREJECTION_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

//-------------------------------------------------------------------------------------------------
// EMI rejection related structures
// -------------------------------------------------------------------------------------------------

#pragma pack(1)

/** EMI Rejection config */
typedef struct _EMIRejectionConfig_t
{
    uint32_t CongruenceLockoutThreshold;                    /**< The congruence lockout threshold */
    uint32_t NoContactCongruenceLockoutThreshold;           /**< The no contact congruence lockout threshold */
    uint32_t UnusualNoContactCongruenceLockoutThreshold;    /**< The unusual no contact congruence lockout threshold */
    uint16_t ContactConsistencyCountThreshold;				/**< The contact consistency count threshold */
    uint16_t CongruenceLockoutCountReload;                  /**< The congruence lockout count reload */
    uint16_t CongruenceLockoutInvalidateContactCount;       /**< Number of congruence lockout invalidate contacts */
    uint8_t UnusualNoContactCongruenceCountThreshold;       /**< The unusual no contact congruence count threshold */
    uint8_t EMIRejectionEnabled;                            /**< The emi rejection enabled */

} EMIRejectionConfig_t;

/** EMI Rejection Data */
typedef struct _EMIRejectionData_t
{
    uint32_t NoContactCongruenceTypical;        /**< The no contact congruence typical */
    uint32_t LastNoContactCongruenceTypical;    /**< The last no contact congruence typical */
    uint16_t CongruenceLockoutCount;            /**< Number of congruence lockouts */
    uint16_t ContactConsistencyCount;			/**< The contact consistency count */
    uint8_t UnusualNoContactCongruenceCount;    /**< Number of unusual no contact congruences */
    uint8_t UnusualNoContactEngaged;            /**< The unusual no contact engaged */
    uint8_t LastContactValidMask;				/**< The last contact valid mask */

} EMIRejectionData_t;

/** EMI Rejection Info */
typedef struct _EMIRejectionInfo_t
{
    EMIRejectionConfig_t* pEMIRejectConfig;            /**< The EMI Rejection configuration */
    EMIRejectionData_t* pEMIRejectData;                /**< Information describing the EMI Rejection */

} EMIRejectionInfo_t;

#pragma pack()

/**
 * Emi rejection initialize
 *
 * @param [in,out] pEMIRejectInfo If non-null, information describing the emi reject.
 *
 * @returns An int.
 */
int EMIRejection_Init(EMIRejectionInfo_t* pEMIRejectInfo);

/**
 * Emi rejection process
 *
 * @param [in,out] pEMIRejectInfo    If non-null, information describing the emi reject.
 * @param          currentCongruence The current congruence.
 * @param [in,out] pContactData      If non-null, information describing the contact.
 *
 * @returns An int.
 */
int EMIRejection_Process(EMIRejectionInfo_t* pEMIRejectInfo, uint32_t currentCongruence,  Contacts_t* pContactData);

#ifdef __cplusplus
}
#endif

#endif //__EMIREJECTION_H__
