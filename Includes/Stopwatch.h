/** @file */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __STOPWATCH_H__
/** @cond GUARD_MACRO */
#define __STOPWATCH_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

/** Macro for determining the number of bytes needed for the desired number of stopwatches */
#define STOPWATCH_BYTES_NEEDED_FOR_GIVEN_NUM_OF_STOPWATCHES(numOfStopwatches) \
    ((((size_t)numOfStopwatches) == 0) ? \
        0u : \
        sizeof(Stopwatch_t) + ((((size_t)numOfStopwatches) - 1u) * sizeof(TimeData_t)))

    /** A grouping of time data needed for a single stopwatch instance */
    typedef struct TimeData_t
    {
        uint32_t startTimestampUs;  /**< The timestamp of when a stopwatch was started */
        uint32_t elapsedTimeUs;     /**< The accumulated differences between start and stop timestamps */
    } TimeData_t;

    /** Stopwatch context data */
    typedef struct Stopwatch_t
    {
        size_t      numOfStopwatches;   /**< Number of supported stopwatch instances */
        TimeData_t  stopwatches[1];     /**< An array of stopwatch timing data. More elements can be accessed right after if allocated */
    } Stopwatch_t;

    /** Initialize a Stopwatch data structure
    *   @param byteBuffer A pointer to memory to be used for tracking stopwatches
    *   @param numOfBytes The length, in bytes, of byteBuffer
    *   @return A pointer to an initialized Stopwatch data structure
    */
    Stopwatch_t * Stopwatch_Init(uint8_t *byteBuffer, size_t numOfBytes);

    /** Resets a Stopwatch data structure (Clears all counters)
    *   @param ctx A pointer to an initialized Stopwatch data structure
    */
    void Stopwatch_Reset(Stopwatch_t *ctx);

    /** Get the start time of a stopwatch
    *   @param ctx A pointer to an initialized Stopwatch data structure
    *   @param index The zero-based index of the timer you want
    *   @return The micro-seconds timestamp from when the timer was started
    */
    uint32_t Stopwatch_GetStartTime(Stopwatch_t *ctx, size_t index);

    /** Get the elapsed time of a stopwatch
    *   @param ctx A pointer to an initialized Stopwatch data structure
    *   @param index The zero-based index of the timer you want
    *   @return The number of micro-seconds elapsed on the timer
    */
    uint32_t Stopwatch_GetElapsedTime(Stopwatch_t *ctx, size_t index);

    /** Start a stopwatch timer
    *   @param ctx A pointer to an initialized Stopwatch data structure
    *   @param index The zero-based index of the timer you want
    */
    void Stopwatch_Start(Stopwatch_t *ctx, size_t index);

    /** Stop a stopwatch timer
    *   @param ctx A pointer to an initialized Stopwatch data structure
    *   @param index The zero-based index of the timer you want
    */
    void Stopwatch_Stop(Stopwatch_t *ctx, size_t index);

    /** Clear a stopwatch timer
    *   @param ctx A pointer to an initialized Stopwatch data structure
    *   @param index The zero-based index of the timer you want
    */
    void Stopwatch_Clear(Stopwatch_t *ctx, size_t index);

    /** Get max supported stopwatch count
    *   @param ctx A pointer to an initialized Stopwatch data structure
    *   @return The number of supported stopwatches
    */
    size_t Stopwatch_GetMaxSupported(Stopwatch_t *ctx);



    /** Sets the pointer that the default Stopwatch functions to use
    *   @param ctx A pointer to an initialized Stopwatch data structure
    */
    void Stopwatch_SetDefault(Stopwatch_t *ctx);

    /** Resets a Stopwatch data structure (Clears all counters) */
    void Stopwatch_Default_Reset();

    /** Get the elapsed time of a stopwatch using default stopwatch
    *   @param index The zero-based index of the timer you want
    *   @return The number of micro-seconds elapsed on the timer
    */
    uint32_t Stopwatch_Default_GetElapsedTime(size_t index);

    /** Start a stopwatch timer using default stopwatch
    *   @param index The zero-based index of the timer you want
    */
    void Stopwatch_Default_Start(size_t index);

    /** Stop a stopwatch timer using default stopwatch
    *   @param index The zero-based index of the timer you want
    */
    void Stopwatch_Default_Stop(size_t index);

    /** Clear a stopwatch timer using default stopwatch
    *   @param index The zero-based index of the timer you want
    */
    void Stopwatch_Default_Clear(size_t index);

    /** Get max supported stopwatch count using default stopwatch
    *   @return The number of supported stopwatches
    */
    size_t Stopwatch_Default_GetMaxSupported(void);

#endif // __STOPWATCH_H__

#ifdef __cplusplus
}
#endif
