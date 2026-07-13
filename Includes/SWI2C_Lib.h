/*
 * SoftwareI2c_Lib.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply.
 * See: www.cirque.com/sw-license
 *
 * This I2C driver is intended to change CLK and SDA states when is it convenient
 * for the processor. Calling SWI2C_ServiceI2C() frequently will trigger the
 * state machine that runs the I2C. Clock will not necessarily be constant or
 * symmetric.
 *
 * Reads and Writes are put in a queue and handled when convenient. GetReadData
 * will return the data from the last read request.
 */

#ifndef _SOFTWAREI2C_LIB_H
#define _SOFTWAREI2C_LIB_H

//#include "main.h"
//#include "dwt_stm32_delay.h"

typedef enum
{
    SWI2C_StatusOk = 0,
    SWI2C_StatusBusy = 1,
    SWI2C_StatusNoDataAvailable = 2,
    SWI2C_StatusPacketTooLarge = 3,
    SWI2C_StatusLastReadDataNotRetrieved = 4,
} SWI2C_Status;

#define SWI2C_MAX_PACKET_LENGTH 20

#define SWI2C_CLEAR_PIN(x) ((*A_GPIO_DATA_OUT) &= ~(1 << (x)))
#define SWI2C_SET_PIN(x) ((*A_GPIO_DATA_OUT) |= (1 << (x)))
#define SWI2C_READ_PIN(x) ((*A_GPIO_DATA_IN) & (1 << (x)))
#define SWI2C_CONFIGURE_OPEN_DRAIN(x) ((*A_GPIO_OD) |= (1 << (x)))
#define SWI2C_ENABLE_PULLUP(x) {*A_GPIO_PULL_POL &= ~(1 << (x)); *A_GPIO_PULL_EN |= (1 << (x));}
#define SWI2C_MAKE_INPUT(x)\
{\
    *A_GPIO_OE &= ~(1 << (x));\
    *A_GPIO_IE |= (1 << (x));\
}
#define SWI2C_MAKE_OUTPUT(x) \
   {\
    *A_GPIO_IE |= (1 << (x));\
    *A_GPIO_OE |= (1 << (x));\
}

void SWI2C_DelayUs(uint16_t delay);
SWI2C_Status SWI2C_ServiceI2C(void);

void SWI2C_Init(void);
void SWI2C_NonBlocking_Init(void);
_Bool SWI2C_WriteByte(
        uint8_t B,
        _Bool start,
        _Bool stop);
uint8_t SWI2C_ReadByte(_Bool ack, _Bool stop);
_Bool SWI2C_SendByte(
        uint8_t address,
        uint8_t data);
uint8_t SWI2C_ReceiveByte(uint8_t address);
_Bool SWI2C_SendByte_data(
        uint8_t address,
        uint8_t reg,
        uint8_t data);
uint8_t SWI2C_ReceiveByteData(
        uint8_t address,
        uint8_t reg);

_Bool SWI2C_Transmit(uint8_t address, uint8_t data[], uint8_t size);
_Bool SWI2C_Receive(
        uint8_t address,
        uint8_t reg[],
        uint8_t *data,
        uint8_t reg_size,
        uint8_t size);

#if 1
SWI2C_Status SWI2C_ServiceI2C(void);
void SWI2C_Init(void);
SWI2C_Status SWI2C_Write(uint8_t address, uint8_t reg, uint8_t value);
SWI2C_Status SWI2C_WriteMultipleBytes(
        uint8_t address,
        uint8_t reg,
        uint8_t length,
        uint8_t *data);
SWI2C_Status SWI2C_RequestRead(uint8_t address, uint8_t reg, uint8_t length);
SWI2C_Status SWI2C_GetReadData(
        uint8_t *data,
        uint8_t *length,
        uint8_t maxLength);
#endif //0

#endif /*_SOFTWAREI2C_LIB_H */
