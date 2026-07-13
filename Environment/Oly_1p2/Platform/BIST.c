
#include "AfePwrMgmt_Olympus.h"
#if AFE_OLYMPUS_VER >= 102 //1p2
    #include "../Environment/Oly_1p2/Platform/Includes/olympus_1p2.h"
    #define SYS_LDO__AFE_POR_B  A_SYS_LDO__PORA_B
    #define SYS_LDO__AFE_POR_EN A_SYS_LDO__PORA_EN
    #define SYS_LDO__AFE_LDO_EN A_SYS_LDO__LDOA_EN
    #define SYS_LDO__AFE_LDO_REF_SEL    A_SYS_LDO__LDOA_REF_SEL
#elif AFE_OLYMPUS_VER >= 100 //1p0
    #include "../Environment/Oly_1p0/Platform/Includes/olympus_1p0.h"
    #define SYS_LDO__AFE_POR_B  A_SYS_LDO__POR24_B
    #define SYS_LDO__AFE_POR_EN A_SYS_LDO__POR24_EN
    #define SYS_LDO__AFE_LDO_EN A_SYS_LDO__LDO24_EN
    #define SYS_LDO__AFE_LDO_REF_SEL    A_SYS_LDO__LDO24_REF_SEL
#else
    #error "AFE_OLYMPUS_VER not valid"
#endif
#include <stdint.h>
#include <string.h>

#include "CRQ_TimestampApi.h"
#include "PlatformFunctions.h"
#include "BIST.h"
#include "Utils.h"

#define VOLTAGE_DECAY_TEST_ITERATIONS 5

#define MEDIAN_OF_THREE(a, b, c) MaxU32(MinU32(a, b), MinU32(MaxU32(a, b), c))

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

static Config_BIST_NonPersist_t* bist_state = NULL;

bool BIST_Init(const Config_BIST_RO_t * configRO)
{
    if(configRO)
    {
        bist_state = (Config_BIST_NonPersist_t*) configRO->configDataHeader.nonPersistData;

        memset(bist_state, 0, sizeof(Config_BIST_NonPersist_t));

        return true;
    }

    return false;
}

void BIST_Process(void)
{
	if(bist_state == NULL)
	{
		return;
	}

	if(bist_state->command & bist_cmd_avcc_decay)
	{
		bist_state->results = BIST_Measure_AVCC_Decay_Time();

		bist_state->command &= ~bist_cmd_avcc_decay;
	}
}


uint32_t BIST_Measure_AVCC_Decay_Time(void)
{
    uint32_t decay_speeds[VOLTAGE_DECAY_TEST_ITERATIONS];

    AfePwrMgmtStatus_t prev_state = AfePwrMgmt_GetPower_Olympus(NULL);
    if(prev_state == AfePwrMgmtStatus_InProcess)
    {
    	prev_state = AfePwrMgmtStatus_Ready;
    }

	uint32_t intStatus = Platform_DisableInterrupts();
	_timer1.wrap_comparator = 0xFFFFFFFF;
	_timer1.control = 1;
	for(int ix = 0; ix < VOLTAGE_DECAY_TEST_ITERATIONS; ix++)
	{
		// turn AVCC on and wait for the indication that it is on
		AfePwrMgmt_SetPower_Olympus(NULL, AfePwrMgmtStatus_Ready);
		while(!(OLY_REG_READ( _SysController.LDO, A_SYS_LDO ) & A_SYS_LDO__PORA_B));

		// this is roughly a 1ms delay to let the voltage settle further
		_timer1.counter = 0;
		while(_timer1.counter < 37500);

		// turn AVCC off and time how long it takes for the POR bit to go low
		AfePwrMgmt_SetPower_Olympus(NULL, AfePwrMgmtStatus_LowPower);
		_timer1.counter = 0;
		while((OLY_REG_READ( _SysController.LDO, A_SYS_LDO ) & A_SYS_LDO__PORA_B));

		// this timer counts at 37.5 MHz, so we convert to microseconds by dividing by 37.5
		decay_speeds[ix] = (_timer1.counter * 2) / 75;
	}
	Platform_EnableInterrupts(intStatus);

	AfePwrMgmt_SetPower_Olympus(NULL, prev_state);

	uint32_t *last_three = &decay_speeds[VOLTAGE_DECAY_TEST_ITERATIONS-3];
	return MEDIAN_OF_THREE(last_three[0], last_three[1], last_three[2]);
}


