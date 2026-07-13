#ifdef __cplusplus
extern "C" {
#endif

#ifndef __TOUCHPAD_PROFILER_H__
#define __TOUCHPAD_PROFILER_H__


#include <stdint.h>
#include <stdbool.h>

#include "Utils.h"
#include "Stopwatch.h"
#include "QuickMeasView.h"


typedef enum
{
    profiler_measurement_timer_id = 0,
	profiler_processing_timer_id = 1,
	profiler_power_timer_id = 2,
    profiler_noise_measurement_timer_id = profiler_measurement_timer_id,
    profiler_normal_measurement_timer_id = 3,
    profiler_remeasurement_timer_id = 4,
} timer_id_t;

typedef enum
{
	profiler_noise_measurement_event_id = 0,
	profiler_normal_measurement_event_id = 1,
	profiler_remeasure_event_id = 2,

	profiler_demod_event_id = 3,
	profiler_legacy_comp_event_id = 4,
	profiler_radical_event_id = 5,
	profiler_xyftrack_event_id = 6,

	profiler_suspend_lowpower_event_id = 7,
	profiler_suspend_event_id = 8,

	profiler_levelizer_event_id = 9,

    profiler_multipass_event_id = 10,
} event_id_t;

#pragma pack(1)
/** @struct ProfilerEvent_t
 *  @brief A packed struct for transport over QMV
 *  @var ProfilerEvent_t::timer_id 
 *  The id of the timer
 *  @var ProfilerEvent_t::event_id
 *  The id of the event
 *  @var ProfilerEvent_t::startTimestampUs
 *  the us timestamp of when the profiling event started
 *  @var ProfilerEvent_t::elapsedTimeUs
 *  the number of us that elapsed during the profiling event
 */
typedef struct
{
    uint8_t timer_id;
    uint8_t event_id;
    uint32_t startTimestampUs;
    uint32_t elapsedTimeUs;
} ProfilerEvent_t;
#pragma pack()

// ProfilerEvent_t is packaged as a uint16_t array, so it needs an even number of bytes
COMPILE_TIME_ASSERT(sizeof(ProfilerEvent_t)%2==0, PofilerEventStructSizeCheck);

#if (TOUCHPAD_PROFILER == 1)

#define NUM_PROFILING_STOPWATCHES 5

extern Stopwatch_t * profiler_stopwatches;

void TouchpadProfiler_Init(void);
void TouchpadProfiler_ClearAndStart(timer_id_t timer_id, event_id_t event_id);
void TouchpadProfiler_StopAndSend(timer_id_t timer_id, event_id_t event_id);
void TouchpadProfiler_Stop(timer_id_t timer_id, event_id_t event_id);
/** Care should be taken to only call this function outside of an interrupt context */
void TouchpadProfiler_Send(timer_id_t timer_id, event_id_t event_id, timer_id_t display_id);

#else

#define TouchpadProfiler_Init()
#define TouchpadProfiler_ClearAndStart(timer_id, event_id)
#define TouchpadProfiler_StopAndSend(timer_id, event_id)
#define TouchpadProfiler_Stop(timer_id, event_id)
#define TouchpadProfiler_Send(timer_id, event_id, display_id)

#endif

#endif // __TOUCHPAD_PROFILER_H__


#ifdef __cplusplus
}
#endif
