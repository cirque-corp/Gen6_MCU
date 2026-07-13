/*
 * HapticCommunication.c
 */
#include "ProjectConfig.h"
#if (HAPTIC_FEATURE == 1)

#include <stdint.h>
#include <stdbool.h>


#include <esirisc/esirisc.h>
#if (AFE_OLYMPUS_VER >= 102)
#include "olympus_1p2.h"
#elif (AFE_OLYMPUS_VER >= 100)
#include "olympus_1p0.h"					// ASIC IO MAP
#endif

#include "Isr.h"
#include "CRQ_gpio.h"

#include "PlatformFunctions.h"

#include "GpioIsrManager.h"

#include "HapticCommunication.h"

#include "I2cMasterHw.h"
#include "CRQ_DelayCallbackApi.h"
#include "HapticService.h"


HapticDrData pHapticDrData =
{
    .HapticDrPin = 1 << HAPTIC_CLIENT_DR_ICIO,
    .HapticDrGpioIsrSlot = HAPTIC_CLIENT_DR_ICIO,
    .bHapticDrAsserted = false,
    .bIsPullUp = true,
    .bIsActiveLow = (HAPTIC_CLIENT_DR_ACTIVE_LOW) ? true : false,
    .bDisablePullUpDown = false,
    .bHapticDr = false
};


/** Initialize the Serial hardware for debug interface
 */
bool HapticCommunication_I2C_Init()
{
	I2cMasterHw_Init();

#if (HAPTIC_CLIENT_DR == 1)
	HapticDr_Init(&pHapticDrData);
#endif //(HAPTIC_CLIENT_DR == 1)

	return true;
}




#if (HAPTIC_CLIENT_DR == 1)
//DR functions


void HapticDr_GpioIsrCallback(void* pCallbackData);

void HapticDr_Init(HapticDrData* pHapticDrData)
{
	// setup GPIO
	// not output
	_GPIO.OE &= ~pHapticDrData->HapticDrPin;
	// is input
	_GPIO.IE |= pHapticDrData->HapticDrPin;
    // Is not an alternate function
    _GPIO.ALT_FUNCT &= ~pHapticDrData->HapticDrPin;

	// enable pull up/down
	if(pHapticDrData->bDisablePullUpDown == false)
	{
		if(pHapticDrData->bIsPullUp)
		{
			_GPIO.PULL_POL &= ~(pHapticDrData->HapticDrPin);
		}
		else
		{
			_GPIO.PULL_POL |= pHapticDrData->HapticDrPin;
		}
		_GPIO.PULL_EN |= pHapticDrData->HapticDrPin;
	}
	else
	{
		_GPIO.PULL_EN &= ~pHapticDrData->HapticDrPin;
	}

	// interrupt not masked
	_GPIO.INT_MASK &= ~pHapticDrData->HapticDrPin;
	// interrupt type (both edges)
	_GPIO.INT_TYPE |= pHapticDrData->HapticDrPin;
	_GPIO.INT_BOTH_EDGE |= pHapticDrData->HapticDrPin;

    GpioIsrData isrData = {
        .Callback = HapticDr_GpioIsrCallback,
        .pCallbackData = pHapticDrData,
    };

    GpioIsrManager_RegisterIsrCallback(HAPTIC_CLIENT_DR_ICIO, &isrData);

	HapticDr_EnableDetection(pHapticDrData);
}

void HapticDr_EnableDetection(HapticDrData* pHapticDrData)
{
	uint32_t intStatus = Platform_DisableInterrupts();

	// clear any pending interrupt
	_GPIO.INT_RAW_FLGS |= pHapticDrData->HapticDrPin;

	if( ((_GPIO.DATA_IN & pHapticDrData->HapticDrPin) == 0) == pHapticDrData->bIsActiveLow )
	{
		// Pin is already in active state
		pHapticDrData->bHapticDr = true;
	}
	else
	{
		// reset detected
		pHapticDrData->bHapticDr = false;
	}
	// enable interrupt
	_GPIO.INT_EN |= pHapticDrData->HapticDrPin;

	Platform_EnableInterrupts(intStatus);
}

void HapticDr_DisableDetection(HapticDrData* pHapticDrData)
{
	// disable interrupt
	_GPIO.INT_EN &= ~pHapticDrData->HapticDrPin;
	// clear interrupt flag
	_GPIO.INT_RAW_FLGS |= pHapticDrData->HapticDrPin;

	pHapticDrData->bHapticDr = false;

}
bool HapticDr_IsSet ( void )
{
    return pHapticDrData.bHapticDrAsserted;
}
void HapticDr_Clear ( void )
{
    pHapticDrData.bHapticDrAsserted = false;
}

bool HapticDr_WasEventDetected(HapticDrData* pHapticDrData)
{
	return pHapticDrData->bHapticDr;
}

void HapticDr_GpioIsrCallback(void* pCallbackData)
{
	HapticDrData* pHapticDrData = (HapticDrData*)pCallbackData;

	// clear interrupt flag
	_GPIO.INT_RAW_FLGS = pHapticDrData->HapticDrPin;

	bool isLineHigh = ((_GPIO.DATA_IN & pHapticDrData->HapticDrPin) != 0) ? true : false;
	bool isLineAsserted = (pHapticDrData->bIsActiveLow != isLineHigh) ? true : false;

	if(isLineAsserted)
	{
	    pHapticDrData->bHapticDrAsserted = true;

#if (HAPTIC_CLIENT_DR_INTERRUPT == 1)
        HapticService_HapticForceSendRead();
        Cirque_DelayCallback((CRQ_DelayCallbackFunc_t)HapticService_HapticForceParseResponse, NULL, NULL, 1000);
#endif // (HAPTIC_CLIENT_DR_INTERRUPT == 1)
	}
}
#endif //(HAPTIC_CLIENT_DR == 1)

////////////////////////////////////////////////////////////////////////////////////



#endif //HAPTIC_FEATURE
