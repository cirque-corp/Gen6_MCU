/* 
 * SoftwareSWI2C_Lib.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 *
 * modified from https://github.com/PascalPolygon/stm32_bitbang_SWI2C
 */


#include <stdint.h>
#include <stdbool.h>

#include "olympus_1p2.h"
#include "CRQ_TimestampApi.h"
#include "ProjectConfig.h"
#include "SWI2C_Lib.h"

#if (I2C_MASTER_SW == 1)

void SWI2C_DelayUs(uint16_t delay)
{
    uint32_t entryTime = Cirque_GetTimestampUs();
    uint32_t now;

    do{
        now = Cirque_GetTimestampUs();
    } while ((now - entryTime) < delay);
}


void SWI2C_Init(void)
{
    *A_GPIO_ALT_FUNCT &= ~((1 << SWI2C_SDA_ICIO) | (1 << SWI2C_SCL_ICIO));

    SWI2C_SET_PIN(SWI2C_SDA_ICIO);
    SWI2C_SET_PIN(SWI2C_SCL_ICIO);

    //(*A_GPIO_DATA_OUT) &= ~((1 << SWI2C_SDA_ICIO) | (1 << SWI2C_SCL_ICIO));

    SWI2C_CONFIGURE_OPEN_DRAIN(SWI2C_SDA_ICIO);
    SWI2C_MAKE_OUTPUT(SWI2C_SDA_ICIO);
    SWI2C_CONFIGURE_OPEN_DRAIN(SWI2C_SCL_ICIO);
    SWI2C_MAKE_OUTPUT(SWI2C_SCL_ICIO);
    SWI2C_ENABLE_PULLUP(SWI2C_SDA_ICIO);
    SWI2C_ENABLE_PULLUP(SWI2C_SCL_ICIO);

    SWI2C_DelayUs(100);

    SWI2C_NonBlocking_Init();
}

#endif //#if (I2C_MASTER_SW == 1)
