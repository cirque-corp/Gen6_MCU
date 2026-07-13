#ifdef __cplusplus
extern "C" {
#endif

#ifndef __RADICAL_H__
/** @cond GUARD_MACRO */
#define __RADICAL_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "ObjectDetect.h"

// RadiCal GPIO Debug
#ifndef RADICAL_DEBUG_GPIO
#define RADICAL_DEBUG_GPIO (10)
#endif

#ifndef RADICAL_IMAGE_SIZE_X
/** A macro that defines radical image size X coordinate */
#define RADICAL_IMAGE_SIZE_X	(32)
#endif

#ifndef RADICAL_IMAGE_SIZE_Y
/** A macro that defines radical image size Y coordinate */
#define RADICAL_IMAGE_SIZE_Y	(32)
#endif

#ifndef RADICAL_GLOBAL_OFFSET_CELL_ALLOWANCE
/** A macro that defines radical global offset image cell allowance */
#define RADICAL_GLOBAL_OFFSET_CELL_ALLOWANCE (5)
#endif

/** Defines an alias representing the image 2D u8[radical image size x][radical image size y] */
typedef int8_t Image2D_i8[RADICAL_IMAGE_SIZE_X][RADICAL_IMAGE_SIZE_Y];
/** Defines an alias representing the image 2D u8[radical image size x][radical image size y] */
typedef uint8_t Image2D_u8[RADICAL_IMAGE_SIZE_X][RADICAL_IMAGE_SIZE_Y];
/** Defines an alias representing the image 2D i16[radical image size x][radical image size y] */
typedef int16_t Image2D_i16[RADICAL_IMAGE_SIZE_X][RADICAL_IMAGE_SIZE_Y];
/** Defines an alias representing the image 2D u16[radical image size x][radical image size y] */
typedef uint16_t Image2D_u16[RADICAL_IMAGE_SIZE_X][RADICAL_IMAGE_SIZE_Y];

/** Values that represent RadiCal Control flags */
typedef enum RADICAL_CTRL_FLAGS
{
	RADICAL_CTRL__COUNT_BANK_ENABLE   				= 1 << 0,
	RADICAL_CTRL__OOB_FRAME_COUNT_RESET				= 1 << 1,
	RADICAL_CTRL__POS_NEG_TRACK_BANK_RESET 			= 1 << 2,
	RADICAL_CTRL__BLOCK_OOB_CELLS					= 1 << 3,
	RADICAL_CTRL__BANK_SUM_EXCEEDS_DIFF_SUM_RESET 	= 1 << 4,
	RADICAL_CTRL__CELL_POS_NEG_SYMMETRY_CORRECT     = 1 << 5,
	RADICAL_CTRL__MAP_STILL_TIMEOUT_RESET			= 1 << 6,
	RADICAL_CTRL__MAP_NONSENSE						= 1 << 7,
	RADICAL_CTRL__GLOBAL_OFFSET_SELF_CORRECT		= 1 << 8,

	RADICAL_CTRL__TEST1_ENABLE						= 1 << 14,
	RADICAL_CTRL__TEST2_ENABLE						= 1 << 15,

} RADICAL_CTRL_FLAGS;

/** Values that represent RadiCal Event flags */
typedef enum RADICAL_EVENTS
{
	RADICAL_EVENTS__TRACK_NEG_BALANCE_TIMEOUT		= 1 << 1,
	RADICAL_EVENTS__POS_NEG_TRACK_BANK_RESET 		= 1 << 2,
	RADICAL_EVENTS__OOB_FRAME_COUNT_RESET			= 1 << 3,
	RADICAL_EVENTS__BANK_SUM_EXCEEDS_DIFF_SUM_RESET = 1 << 4,
	RADICAL_EVENTS__CELL_POS_NEG_SYMMETRY_CORRECT   = 1 << 5,
	RADICAL_EVENTS__MAP_STILL_TIMEOUT_RESET			= 1 << 6,
	RADICAL_EVENTS__CAL_BLOCKED						= 1 << 7,
	RADICAL_EVENTS__GLOBAL_OFFSET_ISSUE_DETECTED    = 1 << 8,

} RADICAL_EVENTS;

/** A RadiCal ro data t. */
#pragma pack(2)
typedef struct RadiCalROData_t
{
    uint8_t imageSizeX; /**< The image size x coordinate */
    uint8_t imageSizeY; /**< The image size y coordinate */

    uint8_t reserved[2]; /**< reserved for 4-byte alignment */

} RadiCalROData_t;

/** A RadiCal rw data t. */
typedef struct RadiCalRWData_t
{
	uint16_t controlFlags;   /**< The control flags */
    uint16_t confidenceLimit;   /**< The confidence limit */
    uint16_t contactRange;  /**< The contact range */
    uint16_t minTrackThreshold; /**< The minimum track threshold */
    uint16_t signalThreshold; /**< The no signal threshold */
    uint16_t sameSignalThreshold;   /**< The same signal threshold */
    uint16_t sumInclusionThreshold; /**< The sum inclusion threshold */
    uint16_t rogueAdjustment;   /**< The rogue adjustment */
    uint16_t neighborMapStillCountMax;    /**< The neighbor map still count maximum */
    uint8_t neighborSizeX;  /**< The neighbor size x coordinate */
    uint8_t neighborSizeY;  /**< The neighbor size y coordinate */
    uint8_t largerBankSumCountMax; /**< The larger bank sum count max */
    uint8_t negBankTrackLimit;  /**< The negative bank track limit */
    int16_t negBankErrorThreshold; /**< The negative bank calendar threshold */
    uint16_t oobFrameCountMax; /**< The OOB frame count max */
    uint16_t posAdjScaler; /**< The postive low signal adjustment scaler */
    uint16_t negAdjScaler; /**< The negative low signal adjustment scaler */
    uint16_t minFramesPerCal; /**< The minimum number frames between cals  */
    uint16_t negSignalAdjScaler; /**< The negative signal adjustment scaler */
    uint16_t globalOffsetLimit; /**< The global offset limit */

#if (OBJECT_DETECT_FEATURE == 1)
    ObjectDetectData_t ObjectDetectData;
#endif

} RadiCalRWData_t;
#pragma pack()

/** A RadiCal non persist data t. */
typedef struct RadiCalNonPersistData_t
{
	//No Still Bank Reset state
	uint16_t frameEventFlags;	/**< The frame event flags */

	//Neighbor state
	uint16_t neighborMapStillCount;	/**< The neighbor map still count */
	uint32_t neighborMapChecksum;   /**< The neighbor map checksum */
	uint32_t lastNeighborMapChecksum;   /**< The last neighbor map checksum */
	uint32_t neighborMapTrackableX; /**< The neighbor map trackable 1d X */
	uint32_t neighborMapTrackableY; /**< The neighbor map trackable 1d Y */
	uint32_t neighborMapSignalX; /**< The neighbor map signal 1d X */
	uint32_t neighborMapSignalY; /**< The neighbor map signal 1d Y */
	uint32_t neighborMapMaskX; /**< The neighbor map mask 1d X */
	uint32_t neighborMapMaskY; /**< The neighbor map mask 1d Y */


	// pos/neg track state
	uint16_t numPosTrackCells;  /**< Number of position track cells */
	uint16_t numNegTrackCells;  /**< Number of negative track cells */
	uint32_t PosTrackCellSum;   /**< The position track cell sum */
	uint32_t negTrackCellSum;   /**< The negative track cell sum */

	// pos/neg signal state
	uint16_t numPosSignalCells;  /**< Number of position signal cells */
	uint16_t numNegSignalCells;  /**< Number of negative signal cells */

	// Count Banking state
	uint8_t trackWithNegBalanceCount; /**< Number of track with negative balances */
	int32_t globalCountBankBalance; /**< The global count bank balance */
	int16_t largerBankSumCount; /**< The larger bank sum count */
	uint32_t absCellDiffSum; /**< The abs cell diff sum */
	uint32_t absCellBankSum; /**< The abs cell bank sum */

	// EF management
	int16_t efOffset;   /**< The ef offset */

    // OOB
    uint16_t oobCellCount; /**< The OOB cell count */
    uint16_t oobFrameCount; /**< The OOB Frame count */

    // cal frequency management
    uint16_t framesSinceLastCal; /**< The frames since the last cal */

	// Core Cell state
	uint32_t neighborMap[RADICAL_IMAGE_SIZE_X]; /**< The neighbor map */
    Image2D_i16 references; /**< The references */
    Image2D_i16 lastCellDiffs;  /**< The last cell diffs */
    Image2D_i8  confidenceLevels;   /**< The confidence levels */
    Image2D_i16 countBankValues;   /**< count bank values */

} RadiCalNonPersistData_t;


/** A RadiCal data stucture. */
typedef struct RadiCalData_t
{
    const RadiCalROData_t* pRO; /**< (Immutable) information describing the read-only data */
    RadiCalRWData_t* pRW;   /**< Information describing the read-write */
    RadiCalNonPersistData_t* pNP;   /**< Information describing the non persist */

} RadiCalData_t;

/**
 * RadiCal initialize
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal.
 */
void RadiCal_Init(RadiCalData_t* pRadiCalData);

/**
 * RadiCal reset
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal.
 * @param [in,out] pImageData   If non-null, information describing the image.
 */
void RadiCal_Reset(RadiCalData_t* pRadiCalData, int16_t* pImageData);

/**
 * RadiCal global offset adjust
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal.
 * @param [in,out] pImageData   If non-null, information describing the image.
 *
 */
void RadiCal_GlobalOffsetAdjust(RadiCalData_t* pRadiCalData, int16_t* pImageData);

/**
 * RadiCal process
 *
 * @param [in,out] pRadiCalData    If non-null, information describing the RadiCal.
 * @param [in,out] pImageData      If non-null, information describing the image.
 * @param [in]     nfcWasDetected  Should per cell signal integration be skipped because NFC was detected
 *
 * @returns True if it succeeds, false if it fails.
 */
bool RadiCal_Process(RadiCalData_t* pRadiCalData, int16_t* pImageData
#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
    ,
    bool nfcWasDetected
#endif
    );

#endif //__RADICAL_H__

#ifdef __cplusplus
}
#endif

