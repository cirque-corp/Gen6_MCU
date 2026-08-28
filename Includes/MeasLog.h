#ifndef __MEAS_LOG_H__
#define __MEAS_LOG_H__

#include <stdint.h>

#ifndef MEAS_LOG_ENABLE
#define MEAS_LOG_ENABLE (1)
#endif

#ifndef MEAS_LOG_MAX_VALUES
#define MEAS_LOG_MAX_VALUES (320u)
#endif

#if (MEAS_LOG_ENABLE == 1)
void MeasLog_Init(void);
void MeasLog_LogCustomMeasFrame(const int16_t *values, uint16_t count, uint32_t timestampUs);
#else
static inline void MeasLog_Init(void)
{
}

static inline void MeasLog_LogCustomMeasFrame(const int16_t *values, uint16_t count, uint32_t timestampUs)
{
    (void)values;
    (void)count;
    (void)timestampUs;
}
#endif

#endif // __MEAS_LOG_H__