#ifdef __cplusplus
extern "C" {
#endif

#ifndef __GRADUATED_AVERAGE_H__
/** @cond GUARD_MACRO */
#define __GRADUATED_AVERAGE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

    /** Enum of supported average algorithms */
    typedef enum AvgAlgortihm_t
    {
        Passthru = 0,
        One_to_Two = 1,
        One_to_Four = 2,
        One_to_Eight = 3,
        One_to_Sixteen = 4,
        
        AvgAlgMaxCount
    } AvgAlgorithm_t;

    /** Pair of grade-level and which algorithm to use */
    typedef struct GradeAndAvg_t
    {
        uint8_t grade;              /**< Grades less-than or equal-to to apply the algorithm to */
        AvgAlgorithm_t algorithm;   /**< Averaging algorithm to use if the grade range matches */
    } GradeAndAvg_t;

    /** Context information for Graduated Average algorithm */
    typedef struct GraduatedAverage_t
    {
        GradeAndAvg_t   levels[AvgAlgMaxCount]; /**< Array of different grades and average algorithms to apply */
    } GraduatedAverage_t;


    /** Get Algorithm to use based on scale and gradeLevel
     *  @param scale A pointer to the scale data to use
     *  @param gradeLevel A point on a "scale" that dictates which average to use. Starts at 0.
     *  @return The enum of the averaging algorithm that is associated with that level
     */
    AvgAlgorithm_t DetermineAlgorithm(const GraduatedAverage_t *scale, uint8_t gradeLevel);

    /** Generate a graduated average based on given grade
     *  @param scale A pointer to the scale data to use
     *  @param gradeLevel A point on a "scale" that dictates which average to use. Starts at 0.
     *  @param prevAvg The previous average value
     *  @param newVal The new value to average in
     *  @return The graduated average value.
     */
    uint16_t GraduatedAverage(const GraduatedAverage_t *scale, uint8_t gradeLevel, uint16_t prevAvg, uint16_t newVal);

    /** Generate an average based on the given algorithm
     *  @param algorithm The moving average algorithm to use
     *  @param prevAvg The previous average value
     *  @param newVal The new value to average in
     *  @return The graduated average value.
     */
    uint16_t GraduatedAverage_UsingAlgorithm(AvgAlgorithm_t algorithm, uint16_t prevAvg, uint16_t newVal);

#endif //__GRADUATED_AVERAGE_H__

#ifdef __cplusplus
}
#endif

