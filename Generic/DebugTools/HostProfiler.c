#include <string.h>

#include "QuickMeasView.h"
#include "QuickMeasViewDataControl.h"
#include "Config_QuickMeasView.h"

#include "CRQ_TimestampApi.h"
#include "Stopwatch.h"
#include "HostProfiler.h"

#include "PlatformFunctions.h"

#if (HOST_PROFILER == 1)

static void update_stats(Stat32_t *stats, uint32_t val)
{
    stats->accum += val;
    if (stats->min > val)   stats->min = val;
    if (stats->max < val)   stats->max = val;
    stats->count += 1;
}

typedef enum {
    timer_dr,
    timer_ptp_packetizer,

    timer_max
} timer_id;
#define NUM_PROFILING_STOPWATCHES (timer_max)

static uint8_t timer_memory[STOPWATCH_BYTES_NEEDED_FOR_GIVEN_NUM_OF_STOPWATCHES(NUM_PROFILING_STOPWATCHES)];
static Stopwatch_t * profiler_stopwatches = NULL;
static const Config_HostProfiler_RO_t *ctx = NULL;
#define GET_RW(configRO) ((Config_HostProfiler_RW_t*)ctx->configDataHeader.rwData)
#define GET_NON_PERSIST(configRO) ((Config_HostProfiler_NonPersist_t*)ctx->configDataHeader.nonPersistData)

static void reset_stats_counters(StatDataPacket_t *stats)
{
    memset(stats, 0, sizeof(*stats));
    for (size_t i = 0; i < sizeof(*stats) / sizeof(stats[0]); ++i)
    {
        ((Stat32_t*)stats)[i].min = UINT32_MAX;
    }
}

static void reset_dropped_stats(Config_HostProfiler_NonPersist_t *nonPersist)
{
    nonPersist->droppedPacketCount = 0;
    nonPersist->ptpDroppedTime = 0;
}

void HostProfiler_Init(const Config_HostProfiler_RO_t *configRO)
{
    ctx = configRO;
    Config_HostProfiler_NonPersist_t *nonPersist = GET_NON_PERSIST(ctx);

    profiler_stopwatches = Stopwatch_Init(timer_memory, sizeof(timer_memory));
    
    nonPersist->lastSentTimestamp = 0;
    nonPersist->isDrAsserted = false;
    reset_stats_counters(&nonPersist->stats);
    reset_dropped_stats(nonPersist);
}

void HostProfiler_LogEvent(host_prof_event_id_t event_id)
{
    if ((ctx == NULL)
        || !QMV_IS_ENABLED(QMV_Profiling)
        )
    {
        return;
    }

    Config_HostProfiler_NonPersist_t *nonPersist = GET_NON_PERSIST(ctx);

    switch(event_id)
    {
        case host_profiler_dr_assert_event_id:
            if (nonPersist->isDrAsserted == false)
            {
                Stopwatch_Clear(profiler_stopwatches, timer_dr);
                Stopwatch_Start(profiler_stopwatches, timer_dr);
                nonPersist->isDrAsserted = true;
            }
            break;
        case host_profiler_dr_deassert_event_id:
            if (nonPersist->isDrAsserted == true)
            {
                Stopwatch_Stop(profiler_stopwatches, timer_dr);
                uint32_t hostDrDelay = Stopwatch_GetElapsedTime(profiler_stopwatches, timer_dr);
                update_stats(&nonPersist->stats.hostDrDelay, hostDrDelay);
                nonPersist->isDrAsserted = false;
            }
            break;

        case host_profiler_ptp_send_event_id:
            // Intentional fall-through
        case host_profiler_ptp_buf_full_event_id:
            Stopwatch_Stop(profiler_stopwatches, timer_ptp_packetizer);
            uint32_t ptp_elapsed_time = Stopwatch_GetElapsedTime(profiler_stopwatches, timer_ptp_packetizer);
            Stopwatch_Clear(profiler_stopwatches, timer_ptp_packetizer);
            Stopwatch_Start(profiler_stopwatches, timer_ptp_packetizer);

            if (event_id == host_profiler_ptp_send_event_id)
            {
                if (nonPersist->droppedPacketCount != 0)
                {
                    // Calculate and process missed packet(s)
                    update_stats(&nonPersist->stats.ptpDroppedPacketTime, nonPersist->ptpDroppedTime);
                    update_stats(&nonPersist->stats.ptpDroppedPacketCount, nonPersist->droppedPacketCount);

                    reset_dropped_stats(nonPersist);
                }
            }
            else // host_profiler_ptp_buf_full_event_id
            {
                ++nonPersist->droppedPacketCount;
                nonPersist->ptpDroppedTime += ptp_elapsed_time;
            }

            update_stats(&nonPersist->stats.ptpPacketAttempts, ptp_elapsed_time);

            break;
    }
}

void HostProfiler_ProcessLog(uint32_t timestamp)
{

#if (DEBUG_TRACING == 1)
    if (QMV_IS_ENABLED(QMV_Profiling))
    {
        Config_HostProfiler_RW_t *rwConfig = GET_RW(ctx);
        Config_HostProfiler_NonPersist_t *nonPersist = GET_NON_PERSIST(ctx);

        uint32_t elapsedSinceLastReport = timestamp - nonPersist->lastSentTimestamp;

        if (elapsedSinceLastReport > rwConfig->sendDataIntervalUs)
        {
            QuickMeasView_SendMeasPacket(QMV_Profiling, QmvId_HostProfiling_Data,
                sizeof(nonPersist->stats.hostDrDelay) / sizeof(int16_t),              // Size of one stats object
                sizeof(nonPersist->stats) / sizeof(nonPersist->stats.hostDrDelay),    // Number of stats objects
                (int16_t*)&nonPersist->stats);

            uint32_t intStatus = Platform_DisableInterrupts();
            reset_stats_counters(&nonPersist->stats);
            Platform_EnableInterrupts(intStatus);

            nonPersist->lastSentTimestamp = timestamp;
        }
    }
#endif
}

#endif
