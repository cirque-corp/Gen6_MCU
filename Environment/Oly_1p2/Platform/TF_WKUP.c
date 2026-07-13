#include "TF_WKUP.h"
#include "PlatformFunctions.h"

#if (HAPTIC_TF_SLEEP_FEATURE == 1)

static TF_WKUP_STATE TFWakeCurrentState;

void TF_WKUP_Init()
{
	uint32_t interruptStatus = Platform_DisableInterrupts();
	*A_GPIO_OE |= (1 << HAPTIC_TF_SLEEP_ICIO_NUM);
	TF_WKUP_PIN_HIGH();
	Platform_EnableInterrupts(interruptStatus);

	TFWakeCurrentState = TF_WKUP_WAIT_ST;
	TFWakeIsAsleep = false;
	sleepTimerTF = 0;
}

void TF_WKUP_PIN_HIGH()
{
	uint32_t interruptStatus = Platform_DisableInterrupts();
	*A_GPIO_DATA_OUT |= (1 << HAPTIC_TF_SLEEP_ICIO_NUM);
	Platform_EnableInterrupts(interruptStatus);
}

void TF_WKUP_PIN_LOW()
{
	uint32_t interruptStatus = Platform_DisableInterrupts();
	*A_GPIO_DATA_OUT &= ~(1 << HAPTIC_TF_SLEEP_ICIO_NUM);
	Platform_EnableInterrupts(interruptStatus);
}

void TF_WKUP_SET_SLEEP_FLAG(bool flag)
{
	TFWakeIsAsleep = flag;
}

bool TF_WKUP_GET_SLEEP_FLAG()
{
	return TFWakeIsAsleep;
}

void TF_WKUP_UPDATE_SLEEP_TIMER(uint32_t t)
{
	sleepTimerTF = t;
}

#endif /* PLATFORM_TF_WKUP_C_ */
