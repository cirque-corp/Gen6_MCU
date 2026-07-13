/* 
 * STMUpdater.h
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#ifndef STMUPDATER_H_
#define STMUPDATER_H_


#include "hid.h"

#define STMUpdater_ACK  0x79
#define STMUpdater_NACK 0x1F
#define STMUpdater_BOOTLOADER_I2C_ADDR 0x3B

/** */
typedef enum
{
    STMUpdaterStatus_Ok = 0x00,
    STMUpdaterStatus_InitComplete = 0x0A,
} STMUpdaterStatus;

STMUpdaterStatus STMUpdater_RunInitStateMachine(bool resetOnly);

osStatus STMUpdater_PassthroughRead(
        uint16_t *pDataLength,
        uint8_t *pData,
        uint8_t *status);
osStatus STMUpdater_PassthroughWrite(uint16_t dataLength, uint8_t const *pData);
osStatus STMUpdater_PassthroughConfigure();
osStatus STMUpdater_PassthroughFinish(void);
osStatus STMUpdater_PassthroughSetupRead(uint16_t readLength);
osStatus STMUpdater_SendBuff(void);
osStatus STMUpdater_PassthroughSetupRead(uint16_t readLength);

/** Project-provided pin control functions */
void InitBoot0Pin(void);
void Boot0High(void);
void Boot0Low(void);
void InitSTMResetPin(void);
void STMResetHigh(void);
void STMResetLow(void);

#endif /* STMUPDATER_H_ */
