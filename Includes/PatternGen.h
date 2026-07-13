/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PATTERN_GEN_H__
/** @cond GUARD_MACRO */
#define __PATTERN_GEN_H__ /**< Guard macro */
/** @endcond */


/** Pattern generator context handle */
typedef void * PatternGenHandle_t;

/** Functions needed for a pattern generator */
typedef struct _PatternGenFuncTable_t PatternGenFuncTable_t;

#include "cmsis_os.h"
#include "AFEConfig.h"
#include "FrameManager.h"
#include <stdint.h>

/** Result data from a pattern measurement */
typedef struct {
    uint8_t     patternIndex;   /**< The pattern index that was used to produce the data in results */
    void        *results;       /**< An AFE-specific pointer to result data for a given pattern */
} PatternGen_MeasResult_t;

/** Data comprising a custom drive pattern */
struct CustomPattern {
    size_t      bits;               /**< Number of bits required for one set */
    size_t      sets;               /**< Number pattern sets */
    uint8_t     *pattern;           /**< Pointer to an array of set data */
    uint8_t     *activeMask;        /**< Pointer to an array of mask data to show which pins should be actively driven vs ground/float */
    uint8_t     *rotatedPattern;    /**< Pointer to an array of set data that represents the rotated version of pattern */
	bool		preventEraseAll1s;  /**< Boolean to allow prevention of All 1s erase evaluation */
};

/** Describes a hadamard pattern.
 *  
 *  Bits corresponds to the number of drives. The *pattern pointer points to
 *  an array of uint8_t needed to describe the full patterns set.
 *  
 *  For example, assume we have a 30 sense x 40 drive sensor.
 *  Bits would be 40, Sets would be 40 (or 39 if omitting the all 1s case),
 *  and Pattern would point to an array with 5 x 30 uint8_t values.
 *  (The reason for 5 is because it takes 5 uint8_t values to describe
 *  all 40 drive bits.) Within the pattern values, a 1 means positive
 *  toggle and 0 means negative.
 */
typedef union {
    
    struct CustomPattern customPattern; /**< Custom pattern data */

    /** Standard pattern data */
    struct {
        uint8_t     countOfMatrices;    /**< The number of valid values in each of the following arrays */
        uint8_t     maxNumOfPatterns;   /**< The total number of patterns to be indexed (eg 32 for 2 hadamard-16 matrices) */
        uint8_t     numOfOverlapDrives; /**< The number of drive columns that are duplicated in measurments */
        bool        reverseDriveOrder;  /**< false: Drive0 corresponds to Bit0 of the pattern. true: DriveMax corresponds to Bit0 of the pattern. */
        uint8_t     hadamardOrder[4];   /**< 2, 4, 8, 16, or 32. Generated matrix will be compatible with the Fast hadamard Demux plugin */
        uint8_t     muxOffset[4];       /**< Offset from Drive0 where of where this matrix's muxed data starts. */
        uint8_t     demuxOffset[4];     /**< Offset from Drive0 where of where this matrix's demuxed data starts. */
    } regularPattern;
} Pattern_t;

static inline size_t GetNumberOfBytesPerPatternSet(const struct CustomPattern *pattern)
{
    return (pattern->bits / 8) + ((pattern->bits % 8) == 0 ? 0 : 1);
}

/** Returns the max number of index values for the initialized pattern.
 *  @param hPattern Initialized PatternGen handle
 */
typedef
size_t
(*PatternGenMaxIndex_t)(
    PatternGenHandle_t      hPattern
);

/** Returns the size of registerValues, in bytes, for a single afe
 *  @param hPattern Initialized PatternGen handle
 */
typedef
size_t
(*PatternGenBytesPerAfe_t)(
    PatternGenHandle_t      hPattern
    );

/** Returns the size of buffer needed, in bytes, for a complete frame image,
 *  as well as sense and drive dimensions. All data pointers are optional.
 *  @param hPattern Initialized PatternGen handle
 *  @param bytesPerImage Size of a full pattern image (pixel and noise/other data)
 *  @param numOfSenses Number of senses in this pattern
 *  @param numOfDrives Number of drives in this pattern
 */
typedef
osStatus
(*PatternGenImageDimensions_t)(
    PatternGenHandle_t      hPattern,
    size_t                  *bytesPerImage,
    size_t                  *numOfSenses,
    size_t                  *numOfDrives
    );

/** Returns a pointer to the hadamard pattern used to create this PatternGen instance.
 *  @param hPattern Initialized PatternGen handle
 */
typedef
const Pattern_t *
(*PatternGenGetHadamard_t)(
    PatternGenHandle_t    hPattern
    );

/** Returns the configuration values needed for the given pattern index.
 *  The registerValues array contains all afe's worth of data. A pattern
 *  generator is specific to each afe type and the registerValues
 *  should be cast to that afe's measurement pattern format for use.
 *  
 *  @param hPattern handle returned from the PatternGenInit function
 *  @param patternIndex 0-based index to retrieve
 *  @param outputBufferSize Total space allocated for registerValues buffer
 *  @param registerValues Output data to be used to program each afe.
 *  Warning : This array must have enough elements allocated to fit all
 *            data for the number of AFEs set in pinAssignment times the number of
 *            passes required for a full image :
 *                  buffer size = PatternGenBytesPerAfe_t() * numOfAfe
 */
typedef
osStatus
(*PatternGenGet_t)(
    PatternGenHandle_t          hPattern,
    size_t                      patternIndex,
    size_t                      outputBufferSize,
    uint8_t                     *registerValues
);

/** Callback function where measurement results are returned to
 *  @param measResults Results of the measurement
 *  @param request The request structure associated with the measurement.
 *      @note PatternGenHandle_t is retrieved from the request structure
 */
typedef
osStatus
(*PatternGenResultProcess_t)(
    PatternGen_MeasResult_t     *measResults,
    FrameManager_Request_t      *request
);

/** Function pointers to the various PatternGen functions */
struct _PatternGenFuncTable_t
{
    PatternGenMaxIndex_t        GetMaxIndex;        /**< Get the maximum index value that can be used in the Get function */
    PatternGenBytesPerAfe_t     BytesPerAfe;        /**< Size of AFE registerValues structure */
    PatternGenImageDimensions_t ImageDimensions;    /**< Get various dimension values */
    PatternGenGetHadamard_t     GetHadamard;        /**< Get hadamard pointer */
    PatternGenGet_t             Get;                /**< Get data for a specific pattern index */
    PatternGenResultProcess_t   ResultProcess;      /**< Process measurement results */
};

#endif //__PATTERN_GEN_H__


#ifdef __cplusplus
}
#endif
