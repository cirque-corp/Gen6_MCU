#include "PlatformFunctions.h"
#include "Platform.h"
#include "Utils.h"
#include "BL.h"

#include "olympus_1p2.h"

#include <esirisc/esirisc.h>
#include <esirisc/interrupt.h>

#if (SECURE_BL_MODE == 1)
#include "ProjectConfig.h"
#endif

void Platform_Setup(void)
{
	// Change the CPU clock to max
	_SysController.CPUCLK = 2;

	// Change AFE clock to 37.5 MHz
	_SysController.AFECLK = 2;

	// set the midrange osc trim if no valid trim value in info flash
	if( *A_DCT0_OSC_LDO_TRIM == 0xFFFFFFFF ) { _SysController.OSC_TRIM1 = 0x00000017; }

	// Disable PS2 clock (unused)
	_SysController.CLKS_DISABLE = A_SYS_CLKS_DISABLE__PS2;

#if (JTAG_DEBUG == 1)
	// Disable JTAG HW unless we were recently RESET via the DEBUG interface or RESET pin.
    if( (_SysController.RST_STAT & (A_SYS_RST_STAT__DBG_RST | A_SYS_RST_STAT__PAD_RST)) == 0 )
#endif
    {
        _SysController.SECURITY |= A_SYS_PROT_CODE | A_SYS_SECURITY_JTAG_DIS_MASK;
    }

	esi_interrupt_enable();
}

uint32_t Platform_DisableInterrupts(void)
{
	return esi_interrupt_disable();
}

void Platform_EnableInterrupts(uint32_t x)
{
	esi_interrupt_restore(x);
}

bool Platform_InIsrContext(void)
{
	unsigned current;
	// Get the value for TC.E for current execution mode
	__asm__ __volatile__ ("rcsr   %0, Thread, TC" : "=d" (current));
	return (current & 2) == 0 ? true : false;
}

bool Platform_SpinWait(uint32_t millisec)
{
    volatile uint32_t i;
    uint32_t end = millisec * (75000000 / 1000 / 6) / (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_CFG_MASK);

    for (i = 0; i < end; ++i);


    return true;
}


BL_I2C_config GetI2cSettings(void)
{
	uint32_t extraData = *BLImage_ExtraData;
	
	/* The extra data field is transmitted in Little Endian order by the FW Update
	 * utility. The 4 bytes are pulled into a uint32_t value, but stored using
	 * Bit Endian order. If extraData represents a BL_I2C_config structure, it
	 * looks like this by the time it is stored to flash:
	 * Byte offset:   3  |   2   |   1   |   0  
	 * value:       RepID|I2cAddr|HID_MSB|HID_LSB */
	
	BL_I2C_config config = {
		.HID_desc_address = (uint16_t)(extraData & 0xFFFF),
		.I2C_address = (uint8_t)((extraData >> 16) & 0xFF),
		.report_id = (uint8_t)((extraData >> 24) & 0xFF),
	};
	
#if (SECURE_BL_MODE == 1)
	if(config.HID_desc_address == 0xFFFF)
	{
		config.HID_desc_address = DEFAULT_I2C_HID_DESCRIPTOR_ADDRESS;
	}
	if(config.I2C_address == 0xFF)
	{
		config.I2C_address = DEFAULT_I2C_ADDRESS;
	}
	if(config.report_id == 0xFF)
	{
		config.report_id = DEFAULT_I2C_FWUPDATE_REPORT_ID;
	}
#endif // (SECURE_BL_MODE == 1)

	
	return config;
}

#if (UPDATE_INHIBIT_FEATURE == 1)
bool Platform_IsUpdateInhibitAsserted(void)
{
    _GPIO.IE |= (1 << SECURE_UPDATE_INHIBIT_ICIO_NUM);

    if( (_GPIO.DATA_IN & (1 << SECURE_UPDATE_INHIBIT_ICIO_NUM)) == 0 )
    {
        return true;
    }
    else
    {
        return false;
    }
}
#endif
