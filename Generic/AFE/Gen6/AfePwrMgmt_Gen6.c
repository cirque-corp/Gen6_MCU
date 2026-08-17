
#include "AfePwrMgmt_Gen6.h"
#if AFE_GEN6_VER >= 102 //1p2/1p3
    #include "../Environment/Gen6/Platform/Includes/Gen6_1p3.h"
    #define SYS_LDO__AFE_POR_B  A_SYS_LDO__PORA_B
    #define SYS_LDO__AFE_POR_EN A_SYS_LDO__PORA_EN
    #define SYS_LDO__AFE_LDO_EN A_SYS_LDO__LDOA_EN
    #define SYS_LDO__AFE_LDO_REF_SEL    A_SYS_LDO__LDOA_REF_SEL
#elif AFE_GEN6_VER >= 100 //1p0
    #error Gen6 1p0 has been deprecated
#else
    #error "AFE_GEN6_VER not valid"
#endif
#include <stdint.h>

#include "CRQ_TimestampApi.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif



#if (GEN6_AFE_RATIO_METRIC_MODE == 0) && (REAL_HW == 1)
#warning "Gen6 is not operating in ratio-metric mode!"
#endif

AfePwrMgmtInterface AfePwrMgmt_Gen6 = {
    .SetPower = AfePwrMgmt_SetPower_Gen6,
    .GetPower = AfePwrMgmt_GetPower_Gen6,
};

typedef enum Gen6AfePowerState_t
{
	Power_Off,
	Power_TurningOn_WaitForPORReady,
	Power_TurningOn_WaitForTimeElapse,
	Power_On,
} Gen6AfePowerState_t;

static Gen6AfePowerState_t CurrentStatus;
static uint32_t Timestamp;
static uint32_t TimeToTriggerPORReady;

static void TurnOnAfe(void);
static void TurnOffAfe(void);

void AfePwrMgmt_Init_Gen6(void)
{
    CurrentStatus = Power_Off;
    Timestamp = 0;
    TimeToTriggerPORReady = 0;
}


AfePwrMgmtStatus_t AfePwrMgmt_SetPower_Gen6(
    void *unused,
    AfePwrMgmtStatus_t status
    )
{
    switch (status)
    {
    case AfePwrMgmtStatus_LowPower:
        TurnOffAfe();
        return AfePwrMgmtStatus_LowPower;

    case AfePwrMgmtStatus_Ready:
        TurnOnAfe();
        return AfePwrMgmtStatus_InProcess;

    default:
        return AfePwrMgmtStatus_Error;
    }
}

AfePwrMgmtStatus_t AfePwrMgmt_GetPower_Gen6(
    void *context
    )
{
    uint32_t reg;

    reg = GEN6_REG_READ( _SysController.LDO, A_SYS_LDO );

    if(CurrentStatus == Power_TurningOn_WaitForPORReady)
    {
    	if( reg & SYS_LDO__AFE_POR_B )
    	{
    		uint32_t currentTime = Cirque_GetTimestampUs();
            TimeToTriggerPORReady = currentTime - Timestamp;

    		// From the time power is turned on until now
    		// when the POR ready signal activates, the 2.4V
    		// rail has reached about 80%. If we wait this
    		// time again, it should allow the rail to continue
    		// to reach full capacity.
            Timestamp = currentTime + TimeToTriggerPORReady;
    		CurrentStatus = Power_TurningOn_WaitForTimeElapse;
    	}
    }
    else if(CurrentStatus == Power_TurningOn_WaitForTimeElapse)
    {
    	uint32_t currentTime = Cirque_GetTimestampUs();
        if ( TimeToTriggerPORReady <= Timestamp - currentTime - 1u )
    	{
    		CurrentStatus = Power_On;
    	}
    }

    if(CurrentStatus == Power_Off)
    {
    	return AfePwrMgmtStatus_LowPower;
    }
    else if(CurrentStatus == Power_On)
    {
    	return AfePwrMgmtStatus_Ready;
    }
    else
    {
    	return AfePwrMgmtStatus_InProcess;
    }
}



static void TurnOnAfe(void)
{
    uint32_t reg;

    reg = GEN6_REG_READ( _SysController.LDO, A_SYS_LDO );

    reg &= ~A_SYS_LDO__DFT_POR_OUT_EN;  // Disable DFT pull-ups on last 3 electrodes
    reg |= SYS_LDO__AFE_POR_EN | A_SYS_LDO__ADC_REF_EN_G | SYS_LDO__AFE_LDO_EN
#if (GEN6_AFE_RATIO_METRIC_MODE == 1)
    		| SYS_LDO__AFE_LDO_REF_SEL
#endif
    		;

    Timestamp = Cirque_GetTimestampUs();
    GEN6_REG_WRITE( _SysController.LDO, A_SYS_LDO, reg );

    CurrentStatus = Power_TurningOn_WaitForPORReady;

    GEN6_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, ( GEN6_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL ) & ~A_AFE_ADC_CONTROL__AFE_CLK__MASK ) | A_AFE_ADC_CONTROL__AFE_CLK__INTERNAL );

    GEN6_REG_WRITE( _SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, GEN6_REG_READ( _SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & ~(A_SYS_CLKS_DISABLE__AFE_CTRL|A_SYS_CLKS_DISABLE__DFC));
}

static void TurnOffAfe(void)
{
    uint32_t reg;

    CurrentStatus = Power_Off;

    reg = GEN6_REG_READ( _SysController.LDO, A_SYS_LDO );

    reg &= ~( A_SYS_LDO__ADC_REF_EN_G | SYS_LDO__AFE_LDO_EN );

    GEN6_REG_WRITE( _SysController.LDO, A_SYS_LDO, reg );

    GEN6_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, ( GEN6_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL ) & ~A_AFE_ADC_CONTROL__AFE_CLK__MASK ) | A_AFE_ADC_CONTROL__AFE_CLK__DISABLED );

    GEN6_REG_WRITE( _SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, GEN6_REG_READ( _SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) | (A_SYS_CLKS_DISABLE__AFE_CTRL|A_SYS_CLKS_DISABLE__DFC));
}
