#ifndef PLATFORM_INCLUDES_TF_WKUP_H_
#define PLATFORM_INCLUDES_TF_WKUP_H_

#include "ProjectConfig.h"
#if (AFE_OLYMPUS_VER >= 102)
#include "olympus_1p2.h"
#elif (AFE_OLYMPUS_VER >= 100)
#include "olympus_1p0.h"					// ASIC IO MAP
#endif

#include "CRQ_TimestampApi.h"

#define TF_WKUP_TIME_TO_WAIT (6000) //idle is 30 ms while sleep is 103 ms of toggle
#define TF_WKUP_TIME_TO_WAIT_WAKE (1300) //13 ms while both in idle and sleep of pin held high

uint32_t sleepTimerTF;
bool TFWakeIsAsleep;

typedef enum {
	TF_WKUP_WAIT_ST,
	TF_WKUP_SLEEP_ST,
	TF_WKUP_WAKE_ST,
	TF_WKUP_WAIT_WAKE_ST
}TF_WKUP_STATE;

void TF_WKUP_Init();

void TF_WKUP_PIN_HIGH();

void TF_WKUP_PIN_LOW();

void TF_WKUP_SET_SLEEP_FLAG(bool flag);

bool TF_WKUP_GET_SLEEP_FLAG();

void TF_WKUP_WAIT_WAKE_UP();

#endif /* PLATFORM_INCLUDES_TF_WKUP_H_ */
