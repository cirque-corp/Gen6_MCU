/**
 ******************************************************************************
 * @file    UpsetRecovery.h
 * @brief   This file contains the declaration of the upset recovery algorithm
 *
 * @date    2019-11-22
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup UpsetRecovery Upset Recovery
 * @brief Upset Recovery
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif
 
#ifndef __UPSETRECOVERY_H__
/** @cond GUARD_MACRO */
#define __UPSETRECOVERY_H__	/**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

#define UPSET_RECOVERY_KEY_VALID	(0xA1B2C3D4E5D6E7F8)	/**< @brief valid upset recovery key */
#define UPSET_RECOVERY_KEY_INVALID	(0x0000000000000000)	/**< @brief invalid upset recovery key */

/**
 * UpsetRecoveryChecksumRegion_t
 *
 * @brief An upset recovery checksum region t.
 */
typedef struct UpsetRecoveryChecksumRegion_t
{
	uint32_t startAddress;  /**< The start address */
	uint32_t length;		/**< The length */

} UpsetRecoveryChecksumRegion_t;

/**
 * UpsetRecoveryChecksumRegionSet
 *
 * @brief An upset recovery checksum region set.
 */
typedef struct UpsetRecoveryChecksumRegionSet
{
	uint32_t numRegions;						/**< Number of regions */
	UpsetRecoveryChecksumRegion_t* pRegions;	/**< The regions */

} UpsetRecoveryChecksumRegionSet;

/**
 * @fn void UpsetRecovery_Init(UpsetRecoveryChecksumRegionSet* pUpsetChecksumRegionSet);
 *
 * @brief Upset recovery initialize
 *
 * @param [in,out] pUpsetChecksumRegionSet If non-null, set the upset checksum region belongs to.
 */
void UpsetRecovery_Init(UpsetRecoveryChecksumRegionSet* pUpsetChecksumRegionSet);

/**
 * @fn void UpsetRecovery_SetUpsetKey(void);
 *
 * @brief Upset recovery set upset key
 */
void UpsetRecovery_SetUpsetKey(void);

/**
 * @fn void UpsetRecovery_ClearUpsetKey(void);
 *
 * @brief Upset recovery clear upset key
 */
void UpsetRecovery_ClearUpsetKey(void);

/**
 * @fn bool UpsetRecovery_IsKeyValid(void);
 *
 * @brief Determines if upset recovery key is valid
 *
 * @return True if key valid, false otherwise.
 */
bool UpsetRecovery_IsKeyValid(void);

/**
 * @fn uint32_t UpsetRecovery_GenChecksum(void);
 *
 * @brief Upset recovery generate checksum
 *
 * @return An uint32_t.
 */
uint32_t UpsetRecovery_GenChecksum(void);

/**
 * @fn void UpsetRecovery_SetChecksum(uint32_t checksum);
 *
 * @brief Upset recovery set checksum
 *
 * @param checksum The checksum.
 */
void UpsetRecovery_SetChecksum(uint32_t checksum);

/**
 * @fn uint32_t UpsetRecovery_GetChecksum(void);
 *
 * @brief Upset recovery get checksum
 *
 * @return An uint32_t.
 */
uint32_t UpsetRecovery_GetChecksum(void);

/**
 * @fn bool UpsetRecovery_IsChecksumValid(uint32_t checksum);
 *
 * @brief Upset recovery is checksum valid
 *
 * @param checksum The checksum.
 *
 * @return True if it succeeds, false if it fails.
 */
bool UpsetRecovery_IsChecksumValid(uint32_t checksum);

#endif // __UPSETRECOVERY_H__

#ifdef __cplusplus
}
#endif

/**
 * @}
 */

