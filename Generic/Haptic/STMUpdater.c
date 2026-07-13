/* 
 * STMUpdater.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>   // for memcpy

#include "HapticService.h"
#include "CRQ_TimestampApi.h"

#include "ProjectConfig.h"
#include "STMUpdater.h"
#include "I2cMasterHw.h"

#if (HAPTIC_STM_UPDATER == 1)

#define I2C_BUFFER_SIZE 100
uint8_t   dataBuf[I2C_BUFFER_SIZE];
uint16_t  readDataLen = 0;
uint16_t writeDataLen = 0;
uint16_t pendingReadLen = 0;


typedef enum
{
    InitState_Exit,
    InitState_HWBootloader0,
	InitState_HWBootloader1,
    InitState_HWBootloader2,
    InitState_HWBootloader3,
	InitState_HWBootloader4,
} STMUpdater_InitStates;


STMUpdaterStatus STMUpdater_RunInitStateMachine(bool resetOnly)
{
    const STMUpdater_InitStates default_init_state = InitState_HWBootloader0;

    STMUpdaterStatus status = STMUpdaterStatus_Ok;
    static STMUpdater_InitStates state = default_init_state;
    static uint32_t last_time;
    uint32_t now;

    now = Cirque_GetTimestampUs();
    switch (state)
    {
        case InitState_HWBootloader0:
            last_time = now;
            STMResetLow();
            state = InitState_HWBootloader1;
            break;
        case InitState_HWBootloader1:
            if (now - last_time > 10000)
            {
            	if(!resetOnly)
            	{
            		Boot0High();
            	}
                state = InitState_HWBootloader2;
            }
            break;
        case InitState_HWBootloader2:
            if (now - last_time > 30000)
            {
                STMResetHigh();
                state = InitState_HWBootloader3;
            }
            break;
        case InitState_HWBootloader3:
            if (now - last_time > 80000)
            {
            	if(!resetOnly)
            	{
            		Boot0Low();
            	}
                state = InitState_HWBootloader4;
            }
            break;
        case InitState_HWBootloader4:
            if (now - last_time > 100000)
            {
                state = InitState_Exit;
            }
            break;

        case InitState_Exit:
            status = STMUpdaterStatus_InitComplete;
            state = default_init_state;
            if(!resetOnly)
            {
				dataBuf[0] = 0x42;
				readDataLen = 1;
            }
            break;
        default:
            state = default_init_state;
            break;
    }

    return status;
}




osStatus STMUpdater_PassthroughRead(uint16_t *pDataLength, uint8_t *pData, uint8_t  *status)
{
	if (readDataLen > 0)
    {
        memcpy(pData, dataBuf, readDataLen);
    }
    *status = HapticService_Boreas_GetUpdaterStatus();
    *pDataLength = readDataLen;

    readDataLen = 0;


	return osOK;
}
osStatus STMUpdater_PassthroughWrite(uint16_t dataLength, uint8_t const *pData)
{


    if((dataLength > I2C_BUFFER_SIZE ) || (readDataLen > 0))
    {
        return osErrorParameter;
    }
	memcpy(dataBuf, pData, dataLength);
	writeDataLen = dataLength;

	return osOK;
}

osStatus STMUpdater_PassthroughConfigure(void)
{
    HapticService_Boreas_BeginFWUpdate();
	return osOK;
}
osStatus STMUpdater_PassthroughFinish(void)
{
	HapticService_Boreas_EndFWUpdate();

	return osOK;
}

osStatus STMUpdater_PassthroughSetupRead(uint16_t readLength)
{
    if (pendingReadLen > 0)
    {
        return osErrorParameter;
    }
    pendingReadLen = readLength;

    return osOK;
}

osStatus STMUpdater_SendBuff(void)
{
    Cirque_Status_t status;

	if(writeDataLen > 0)
	{
        I2cMasterHw_Transact(
                STMUpdater_BOOTLOADER_I2C_ADDR,
                dataBuf,
                writeDataLen,
                NULL,
                0);

        while (I2cMasterHw_GetStatus() & I2cMStatus_Busy);
        writeDataLen = 0;
	}

    if ((pendingReadLen > 0) && (readDataLen == 0))
    {
        do{
            status = I2cMasterHw_Transact(
                       STMUpdater_BOOTLOADER_I2C_ADDR,
                       NULL,
                       0,
                       dataBuf,
                       pendingReadLen);
        }while (status != Cirque_OK);

        while (I2cMasterHw_GetStatus() & I2cMStatus_Busy);

        readDataLen = pendingReadLen;
        pendingReadLen = 0;
    }

	return osOK;
}

#endif // HAPTIC_STM_UPDATER == 1

