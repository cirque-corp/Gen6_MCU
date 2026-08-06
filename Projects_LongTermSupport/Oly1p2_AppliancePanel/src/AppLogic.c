#include "AppLogic.h"

#include "MeasurementConfigs_Load.h"
#include "CRQ_TimestampApi.h"
#include "DebugPrintf.h"

extern CustomMeasTaskInfo_t CustomMeasTaskInfo;

void AppLogic_Init(void)
{
	CustomMeas_LoadFromGenerated(&CustomMeasTaskInfo);
}

void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	(void)pCustomMeasTaskInfo;
}

void AppLogic_Process(void)
{
	// heartbeat debug printf each second
	static uint32_t lastDebugTimestamp = 0;
	uint32_t currentTimestamp = Cirque_GetTimestampUs();
	if(currentTimestamp - lastDebugTimestamp >= 1000000)
	{
		lastDebugTimestamp = currentTimestamp;
		DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);
	}
}