
#if (HAPTIC_FEATURE == 0) || (HAPTIC_BUTTON_VIA_API_NOT_PIN == 0)

#include "CRQ_ButtonApi_OlympusGpio.h"
#include "olympus_1p2.h"
#include "GpioIsrManager.h"
#include "CRQ_DebugOutApi_UART.h"

#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
static uint16_t FilteredGpioState;
static uint16_t TimeDelayedGpioStates[BUTTON_FILTER_COUNT];
#define TIME_DELAY_MAX_INDEX (BUTTON_FILTER_COUNT - 1)
static uint8_t TimeDelayIndex = 0;

static uint8_t TimerCallbackCount = 0;
#endif //CLICKPAD_BUTTON_DEBOUNCE_FILTER

typedef union OlympusButtonDataUnion_t
{
	uint32_t u32;
	Olympus_ButtonGpioMapping_t mapping;
}OlympusButtonDataUnion_t;

//static uint32_t IsrButtonMask;

void OlympusButton_IsrCallback(void* buttonMaskAsVoidPointer)
{
	Olympus_ButtonGpioMapping_t *buttonData = (Olympus_ButtonGpioMapping_t*)buttonMaskAsVoidPointer;

	//IsrButtonMask |= buttonData->CirqueButtonMapping;
	_GPIO.INT_RAW_FLGS = 1 << buttonData->OlympusGpioMapping;
}

void OlympusButton_Init()
{
	size_t i;
	
	//IsrButtonMask = 0;

	for(i = 0; i < ButtonMappingEntries; ++i)
	{
		uint32_t gpioMask = 1 << ButtonMapping[i].OlympusGpioMapping;
		GpioIsrData isrData = {
			.Callback = OlympusButton_IsrCallback,
			.pCallbackData = (void*)(&ButtonMapping[i]),
		};
		
		_GPIO.OE &= ~gpioMask;
		_GPIO.IE |= gpioMask;
		_GPIO.PULL_POL &= ~gpioMask;
		_GPIO.PULL_EN |= gpioMask;
		_GPIO.INT_TYPE |= gpioMask;
		_GPIO.INT_POL &= ~gpioMask;

		GpioIsrManager_RegisterIsrCallback(ButtonMapping[i].OlympusGpioMapping, &isrData);

		_GPIO.INT_EN |= gpioMask;
	}
	
#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
	// Initialize first and last samples to not be the same.
	// This will ensure we don't glitch a button right at the start.
	TimeDelayedGpioStates[0] = 0;
	TimeDelayedGpioStates[TIME_DELAY_MAX_INDEX] = UINT16_MAX;
	FilteredGpioState = UINT16_MAX;	// Set all GPIOs to "unpressed" state
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER
}

#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
void Olympus_Buttons_TimerCallback(void)
{
	if(TimerCallbackCount == 0)
	{
		if(TimeDelayIndex > TIME_DELAY_MAX_INDEX)
		{
			TimeDelayIndex = 0;
		}

		// Take sample of GPIO register
		TimeDelayedGpioStates[TimeDelayIndex++] = _GPIO.DATA_IN;
	}

	// Advance callback count
	++TimerCallbackCount;
	if(TimerCallbackCount > BUTTON_FILTER_SKIP_COUNT)
	{
		TimerCallbackCount = 0;
	}
}

uint16_t GetFilteredButtonState(void)
{
    uint32_t interruptState = Platform_DisableInterrupts();

	uint16_t valueChangedMask = 0;
	for(int i = 0; i < TIME_DELAY_MAX_INDEX - 1; ++i)
	{
		valueChangedMask |= TimeDelayedGpioStates[i] ^ TimeDelayedGpioStates[i + 1];
	}

#if (CLICKPAD_BUTTON_DEBOUNCE_JUST_UNPRESSED_TO_PRESSED == 1)
	// Filtered GPIO state should be 1 (unpressed) if value changed during the TimeDelay
	// data array, and for those value that are all the same, they can be OR'd in.
	FilteredGpioState = (valueChangedMask) | (TimeDelayedGpioStates[0] & (uint16_t)(~valueChangedMask));
#else
	// Filtered GPIO state should be the previous value if values changed during the TimeDelay
	// data array, and for those value that are all the same, they can be OR'd in.
	FilteredGpioState = (FilteredGpioState & valueChangedMask) | (TimeDelayedGpioStates[0] & (uint16_t)(~valueChangedMask));
#endif

	Platform_EnableInterrupts(interruptState);

	return FilteredGpioState;
}
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER

uint16_t Olympus_GetButtons(void)
{
	size_t i;
	uint16_t cirqueButtons = 0;
#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
	uint16_t gpioFilteredState = GetFilteredButtonState();
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER
	
	for(i = 0; i < ButtonMappingEntries; ++i)
	{
		uint32_t gpioMask = 1 << ButtonMapping[i].OlympusGpioMapping;

#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
		if((gpioFilteredState & gpioMask) == 0)
#else
		if((_GPIO.DATA_IN & gpioMask) == 0)	
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER
		{
			cirqueButtons |= ButtonMapping[i].CirqueButtonMapping;
		}
	}
	
	//IsrButtonMask = 0;

	return cirqueButtons;
}

#endif // (HAPTIC_FEATURE == 0) || (HAPTIC_BUTTON_VIA_API_NOT_PIN == 0)
