
#ifndef __CRQ_API_H__
#define __CRQ_API_H__

// This interval can be over-ridden by a project #define setting
#ifndef TIMESTAMP_TICK_INTERVAL_US
#define TIMESTAMP_TICK_INTERVAL_US 500
#endif

#include <stdbool.h>

void CirqueApiInit(void);

void Timestamp_Init(void);
void AddTimeToTimestamp(uint32_t timeUs);
void StopTimestamp(void);
void StartTimestamp(void);

#endif //__CRQ_API_H__
