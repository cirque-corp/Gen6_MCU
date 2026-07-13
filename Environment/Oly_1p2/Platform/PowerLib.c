#include "TimerHw.h"

#if (PWM_HW == 1)
#include "PWM.h"
#endif

#include "CRQ_PowerApi.h"
#include "olympus_1p2.h"
#include <stdlib.h>
#include "PowerLib.h"
#include "CRQ_API.h"
#include <esirisc/esirisc.h>
#include "ProjectConfig.h"

#ifndef LOW_POWER_SUSPEND_64K_OSC
#define LOW_POWER_SUSPEND_64K_OSC 1
#endif

TimerCtx_t *LowPowerTimer = NULL;

void Power_Init(void)
{
	LowPowerTimer = Timer_Init( TimerType_Oneshot, NULL, 1000, true );
	Timer_Stop( LowPowerTimer );
}

void Power_SuspendCPU(uint32_t maxSuspendTimeInUs)
{
	// Don't suspend if I2C is actively processing transaction
	if((_I2cSlave.CTL & (A_I2C_CTL__BUSY | A_I2C_CTL__EN)) == (A_I2C_CTL__BUSY | A_I2C_CTL__EN))
	{
		return;
	}

    // Just suspend in this function until the next interrupt

    // Set low-power timer to wake us up
    Timer_SetPeriod(LowPowerTimer, maxSuspendTimeInUs);
    
    esi_interrupt_enable_and_wait();

    // Reset timer
    Timer_Stop(LowPowerTimer);
}

#if (LOW_POWER_SUSPEND_64K_OSC == 1)
void Power_SuspendCPU_LowFreqeuncyClock(uint32_t maxSuspendTimeInUs)
{
	uint32_t reg;
	
	// Don't suspend if I2C is actively processing transaction
	if((_I2cSlave.CTL & (A_I2C_CTL__BUSY | A_I2C_CTL__EN)) == (A_I2C_CTL__BUSY | A_I2C_CTL__EN))
	{
		return;
	}

#if (PWM_HW == 1)
	if(PWM_IsPwmActive())
	{
		Power_SuspendCPU(maxSuspendTimeInUs);
		return;
	}
#endif

	StopTimestamp();

    // Set low-power timer to wake us up
    Timer_SetPeriod(LowPowerTimer, maxSuspendTimeInUs);
    
    {
    	reg = _SysController.CPUCLK;
		_SysController.CPUCLK = (reg & ~A_SYS_CPUCLK__CPUCLK_SEL_MASK) | A_SYS_CPUCLK__CPUCLK_SEL_64KHzOSC;
		while( (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_SEL_ST_MASK) != A_SYS_CPUCLK__CPUCLK_SEL_ST_64KHzOSC );

		_SysController.OSC1 = A_SYS_OSC1__OSC75M_DISABLE;	// OSC 75MHz -> Stop
    }

    
	// Wait for an interrupt, but don't enable interrupts
    // until we are on the faster CPU clock.
    __asm__(".align 4");
    esi_interrupt_wait_masked(0xFFFFFFFF);
    // HWBUG: There is a possibility of the wait command causing
    // lost instruction data. It was characterized as happening
    // when the 'wait' instruction was aligned on a 32-bit boundary.
    // When executed, the other 6-bytes worth of instructions will
    // execute, but the following 4-bytes would be lost. Only 5 'nop'
    // instructions are needed, but the extra 2 are "just in case".
    // Using ".align 4" above causes the instruction loading
    // 0xFFFFFFFF into a register to be 32-bit aligned, and the
    // following 'wait' instruction should NOT be on a 32-bit boundary.
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");

    while((_SysController.OSC1 & A_SYS_OSC1__OSC75M_STATE) != A_SYS_OSC1__OSC75M_STATE)
    {
		_SysController.OSC1 = 0;	// Restart 75MHz osc
		__asm__("nop");
		__asm__("nop");

		// If oscillator comes up, break. If it doesn't, disable/re-enable
		// the 75M oscillator again. Don't enable I2C interrupt while on the
		// 64K clock since the I2C HW won't function properly.
		if(_SysController.OSC1 & A_SYS_OSC1__OSC75M_STATE) break;

    	_SysController.OSC1 = A_SYS_OSC1__OSC75M_DISABLE;
    }

    reg = _SysController.CPUCLK;
    _SysController.CPUCLK = (reg & ~A_SYS_CPUCLK__CPUCLK_SEL_MASK) | A_SYS_CPUCLK__CPUCLK_SEL_75MHzOSC;
	while( (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_SEL_ST_MASK) != A_SYS_CPUCLK__CPUCLK_SEL_ST_75MHzOSC );

	esi_interrupt_enable();
    
    // Since timestamp timer is not active when OSC75M is off
    // we need to add the missing time back in.
    AddTimeToTimestamp(Timer_GetValue(LowPowerTimer));
    
    StartTimestamp();

    // Reset timer
    Timer_Stop(LowPowerTimer);
}
#endif

static const CRQ_PowerFunctions_t PowerFunctions = {
    .SuspendCPU_Normal = Power_SuspendCPU,

#if (LOW_POWER_SUSPEND_64K_OSC == 1)
    .SuspendCPU_LowPower = Power_SuspendCPU_LowFreqeuncyClock,
#else
    .SuspendCPU_LowPower = Power_SuspendCPU,
#endif
};

const CRQ_PowerFunctions_t  *Cirque_PowerApi = &PowerFunctions;
