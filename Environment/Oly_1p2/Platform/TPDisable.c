#include "TPDisable.h"
#include "olympus_1p2.h"
#include "GpioIsrManager.h"

#if (TP_DISABLE_FEATURE == 1)
static bool TPDisableActive = false;

#if (HID_TP_DISABLE_FEATURE == 0)
static void TPDisableISRCallback(void* ctx)
{
    _GPIO.INT_RAW_FLGS = (1 << TP_DISABLE_ICIO_NUM);

    uint32_t TpDisableGpioState = (_GPIO.DATA_IN & (1 << TP_DISABLE_ICIO_NUM));

    TPDisableActive = (TpDisableGpioState != 0) ?
#if (TP_DISABLE_ACTIVE_LOW == 1)
                false : true;
#else
                true : false;
#endif
    TPDisableHandler();

    // Setup interrupt polarity to look for next level
    if(TpDisableGpioState != 0)
    {
        _GPIO.INT_POL &= ~(1 << TP_DISABLE_ICIO_NUM);
    }
    else
    {
        _GPIO.INT_POL |= (1 << TP_DISABLE_ICIO_NUM);
    }
}
#endif // HID_TP_DISABLE_FEATURE

void TPDisable_Init()
{
#if (HID_TP_DISABLE_FEATURE == 0)
    if ((TP_DISABLE_ICIO_NUM == 10) ||
        (TP_DISABLE_ICIO_NUM == 12) ||
        (TP_DISABLE_ICIO_NUM == 13) ||
        (TP_DISABLE_ICIO_NUM == 14)
        )
    {
        _SysController.SECURITY |= A_SYS_PROT_CODE | A_SYS_SECURITY_JTAG_DIS_MASK;
    }


	GpioIsrData isrData = {
		.Callback = TPDisableISRCallback,
	};
	_GPIO.OE &= ~(1 << TP_DISABLE_ICIO_NUM);
	_GPIO.IE |= (1 << TP_DISABLE_ICIO_NUM);
	_GPIO.PULL_EN |= (1 << TP_DISABLE_ICIO_NUM);
	_GPIO.INT_TYPE &= ~(1 << TP_DISABLE_ICIO_NUM);	//Level sensitive
	GpioIsrManager_RegisterIsrCallback(TP_DISABLE_ICIO_NUM, &isrData);
	_GPIO.INT_EN |= (1 << TP_DISABLE_ICIO_NUM);

	// Call handler function to set current edge sensitivity
	// and set behavior for current state of pin
	TPDisableISRCallback(NULL);
#endif //HID_TP_DISABLE_FEATURE
}

inline bool TPDisable_IsAsserted()
{
	return TPDisableActive;
}

#if (HID_TP_DISABLE_FEATURE == 1)
void TPDisableHIDCallback(bool asserted)
{
    TPDisableActive = asserted;
    TPDisableHandler();
}
#endif


#endif // TP_DISABLE_FEATURE
