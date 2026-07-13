/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __DOT_PRODUCT_ENGINE_H__
/** @cond GUARD_MACRO */
#define __DOT_PRODUCT_ENGINE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

    /** Dot-product configuration that can be const data */
    typedef struct DotProductConfig_t
    {
        const uint32_t *OrthogonalMatrix;	/**< A pointer to an array of uint32_t where 1's/0's correspond to +/- of a rotated/transposed Hadamard pattern.
                                            Bit0 corresponds to the last pattern run, while Bit(N-1) (where N is the number of patterns) is the first pattern.
                                            @note This pointer must be in the QuickRAM in order for the DotProductEngine to use it. */
        uint8_t OrthogonalMatrixSize;   /**< The number of valid bits in OrthogonalMatrix, also the number of entries in OrthogonalMatrix */
        uint8_t NumberOfSenses;         /**< The number of sense lines to run the dot product on */
        uint8_t ResultShiftAmount;      /**< The amount of bit-shifting needed to keep from overflowing results.
                                        This applies to down-shift of results before storing and up-shifting comp matrix before using it. */

    } DotProductConfig_t;

    /** Interrupt handler routine for Dot Product Engine */
    void DotProductEngine_InterruptHandler( void );

    /** Function to trigger the start of a dot-product calculation
     *  @param config A pointer to @ref DotProductConfig_t structure containing some static configuration variables
     *  @param DestinationBuffer A pointer to memory where dot-product results will be stored
     *  @param MuxedResultsBuffer A pointer to memory containing the data that should be run through the dot-product
     *  @param Comp A pointer to memory containing the current compensation array. Optional. Provide NULL if not used.
     *  @return True if successfully started.
     */
    bool DotProductEngine_Start( const DotProductConfig_t * config, int16_t * DestinationBuffer, int16_t * MuxedResultsBuffer, int16_t * Comp );

    /** Check to see if Dot Product Engine is done.
     *  @return True if done. False if still processing.
     */
    bool DotProductEngine_Done( void );

    /** Get the Min and Max values of an image, pre and post Dot Product operation.
     *  @param preMin A pointer to value to contain the minimum value of the Pre-DotProduct image
     *  @param preMax A pointer to value to contain the maximum value of the Pre-DotProduct image
     *  @param postMin A pointer to value to contain the minimum value of the Post-DotProduct image
     *  @param postMax A pointer to value to contain the maximum value of the Post-DotProduct image
     */
    void DotProductEngine_GetMinMax( int16_t *preMin, int16_t *preMax, int16_t *postMin, int16_t *postMax );

    /** Get the minimum cell value of pre and post Dot Product operation images.
     *  @return The minimum value of pre or post images
     */
    int16_t DotProductEngine_GetMin( void );

    /** Get the maximum cell value of pre and post Dot Product operation images.
     *  @return The maximum value of pre or post images
     */
    int16_t DotProductEngine_GetMax( void );

#endif //__DOT_PRODUCT_ENGINE_H__


#ifdef __cplusplus
}
#endif
