#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HOST_PROFILER_H__
#define __HOST_PROFILER_H__

#include "Config_HostProfiler.h"

typedef enum
{
    host_profiler_dr_assert_event_id = 0,
    host_profiler_dr_deassert_event_id = 1,

    host_profiler_ptp_send_event_id = 2,
    host_profiler_ptp_buf_full_event_id = 3,
} host_prof_event_id_t;

#if (HOST_PROFILER == 1)

void HostProfiler_Init(const Config_HostProfiler_RO_t *configRO);
void HostProfiler_LogEvent(host_prof_event_id_t event_id);
void HostProfiler_ProcessLog(uint32_t timestamp);

#else

#define HostProfiler_Init()
#define HostProfiler_LogEvent(event_id)
#define HostProfiler_ProcessLog()

#endif

#endif // __HOST_PROFILER_H__


#ifdef __cplusplus
}
#endif
