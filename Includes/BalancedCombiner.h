/** @file */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __BALANCED_COMBINER_H__
	/** @cond GUARD_MACRO */
#define __BALANCED_COMBINER_H__  /**< Guard macro */
/** @endcond */

#include <stdint.h>

#include <stddef.h>
#include <stdint.h>

#pragma pack (1)
/** A balanced segment information t. */
typedef struct BalancedSegmentInfo_t
{
    uint16_t startIndex;	/**< The start index */
	uint16_t size;			/**< The size */
    uint16_t targetSet;		/**< Set the target belongs to */
    uint16_t targetIndex;   /**< Zero-based index of the target */

} BalancedSegmentInfo_t;

/** A balanced combiner information t. */
typedef struct BalancedCombinerInfo_t
{
	uint16_t numResultsPerSet;  /**< Number of results per sets */
	uint16_t numSegmentInfos;   /**< Number of segment infos */
    const BalancedSegmentInfo_t *pSegmentInfos; /**< (Immutable) the segment infos */
    int16_t *pBalancedPairs;	/**< The balanced pairs */
	int16_t minimumPeakForNormalization;	/**< The minimum peak for normalization */
	uint16_t normalizationTarget;   /**< The normalization target */

} BalancedCombinerInfo_t;
#pragma pack()

/**
 * Balanced combiner combine meas
 *
 * @param [in,out] pInfo    If non-null, the information.
 * @param [in,out] pSource  If non-null, the source.
 * @param [in,out] pResults If non-null, the results.
 */
void BalancedCombiner_CombineMeas(BalancedCombinerInfo_t *pInfo, int16_t *pSource, int16_t *pResults);

/**
 * Balanced combiner place segments
 *
 * @param [in,out] pInfo   If non-null, the information.
 * @param [in,out] pSource If non-null, the source.
 */
void BalancedCombiner_PlaceSegments(BalancedCombinerInfo_t *pInfo, int16_t *pSource);

/**
 * Balanced combiner average pairs
 *
 * @param [in,out] pInfo    If non-null, the information.
 * @param [in,out] pResults If non-null, the results.
 */
void BalancedCombiner_AveragePairs(BalancedCombinerInfo_t *pInfo, int16_t *pResults);

/**
 * Balanced combiner generate 1c set
 *
 * @param [in,out] pInfo	  If non-null, the information.
 * @param [in,out] pSet1	  If non-null, the first set.
 * @param [in,out] pSet2	  If non-null, the second set.
 * @param [in,out] pResultSet If non-null, set the result set.
 */
void BalancedCombiner_Gen1CSet(BalancedCombinerInfo_t *pInfo, int16_t *pSet1, int16_t *pSet2, int16_t *pResultSet);

#endif //__BALANCED_COMBINER_H__
#ifdef __cplusplus
}
#endif

