/* 
 * SoftwareSWI2C_Lib.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 *
 * modified from https://github.com/PascalPolygon/stm32_bitbang_SWI2C
 */

/*
 * Eventually this will have to be made to work around all the activities on
 * the Olympus chip.
 * It will need a state machine, a ServiceI2C function - that moves the communication along
 * it will have to work
 */
#include <stdint.h>
#include <stdbool.h>

#include "olympus_1p2.h"
#include "CRQ_TimestampApi.h"
#include "ProjectConfig.h"
#include "SWI2C_Lib.h"

#if (I2C_MASTER_SW == 1)
#define SWI2C_NUM_PACKETS 5

//static void SWI2C_DelayUs(uint16_t delay);

static void SWI2C_StartCond(void)
{

    //clock stretching
    SWI2C_SET_PIN(SWI2C_SCL_ICIO);
    SWI2C_MAKE_INPUT(SWI2C_SCL_ICIO);
    while(SWI2C_READ_PIN(SWI2C_SCL_ICIO) == 0);
    SWI2C_MAKE_OUTPUT(SWI2C_SCL_ICIO);

    SWI2C_SET_PIN(SWI2C_SDA_ICIO);
    SWI2C_DelayUs(5);
    SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);
    SWI2C_DelayUs(5);

    SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);
    SWI2C_DelayUs(5);
}

static void SWI2C_StopCond(void)
{
    SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);
    SWI2C_DelayUs(5);

     //clock stretching
    SWI2C_SET_PIN(SWI2C_SCL_ICIO);
    SWI2C_MAKE_INPUT(SWI2C_SCL_ICIO);
    while(SWI2C_READ_PIN(SWI2C_SCL_ICIO) == 0);
    SWI2C_MAKE_OUTPUT(SWI2C_SCL_ICIO);

    SWI2C_DelayUs(5);
    SWI2C_SET_PIN(SWI2C_SDA_ICIO);
    SWI2C_DelayUs(5);
}


/* Clock Stretching:
 * An I2C slave is allowed to hold down the clock if it needs to reduce
 * the bus speed. The master, on the other hand, is required to read
 * back the clock signal after releasing it to the high state and wait
 * until the line has actually gone high.
*/
static void SWI2C_WriteBit(uint8_t b)
{
    if (b > 0)
        SWI2C_SET_PIN(SWI2C_SDA_ICIO);
    else
        SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);

    SWI2C_DelayUs(5);

    //clock stretching
    SWI2C_SET_PIN(SWI2C_SCL_ICIO);
    SWI2C_MAKE_INPUT(SWI2C_SCL_ICIO);
    while(SWI2C_READ_PIN(SWI2C_SCL_ICIO) == 0);
    SWI2C_MAKE_OUTPUT(SWI2C_SCL_ICIO);

    SWI2C_DelayUs(5);
    SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);
}


// Reading a bit in SWI2C:
static uint8_t SWI2C_ReadBit(void)
{
    uint8_t b;

    SWI2C_SET_PIN(SWI2C_SDA_ICIO);
    SWI2C_DelayUs(5);

    //clock stretching
    SWI2C_SET_PIN(SWI2C_SCL_ICIO);
    SWI2C_MAKE_INPUT(SWI2C_SCL_ICIO);
    while(SWI2C_READ_PIN(SWI2C_SCL_ICIO) == 0);
    SWI2C_MAKE_OUTPUT(SWI2C_SCL_ICIO);

    SWI2C_DelayUs(5);

    b = SWI2C_READ_PIN(SWI2C_SDA_ICIO);

    SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);

    return b;
}


/*
 * Slave pulls SDA low after every byte written by master to ACK
 *  NACK indicates:
 *      1. Slave cannot respond - busy
 *      2. Slave receives data it does not understand
 *      3. Slave cannot receive any more data
 */

_Bool SWI2C_WriteByte(uint8_t B,
                     _Bool start,
                     _Bool stop)
{
    uint8_t ack = 0;
    uint8_t data = B;

    if (start)
        SWI2C_StartCond();

    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        SWI2C_WriteBit(data & 0x80); // write the most-significant bit
        data <<= 1;
    }

    ack = SWI2C_ReadBit();

    if (stop)
        SWI2C_StopCond();

    return !ack; //0-ack, 1-nack
}


// Reading a byte with SWI2C:
uint8_t SWI2C_ReadByte(_Bool ack, _Bool stop)
{
    uint8_t B = 0;

    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        B <<= 1;
        B |= SWI2C_ReadBit();
    }

    if (ack)
        SWI2C_WriteBit(0);
    else
        SWI2C_WriteBit(1);

    if (stop)
    {
        SWI2C_StopCond();
        //test
        SWI2C_DelayUs(50);
        //end test
    }
    return B;
}


// Sending a byte with SWI2C:
_Bool SWI2C_SendByte(uint8_t address,
                    uint8_t data)
{
    if (SWI2C_WriteByte(address, true, false)) // start, send address, write
    {
        // send data, stop
        if (SWI2C_WriteByte(data, false, true))
            return true;
    }

    SWI2C_StopCond(); // make sure to impose a stop if NAK'd
    return false;
}


// Receiving a byte with a SWI2C:
uint8_t SWI2C_ReceiveByte(uint8_t address)
{
    if (SWI2C_WriteByte((address) | 0x01, true, false)) // start, send address, read
    {
        return SWI2C_ReadByte(false, true);
    }

    return 0; // return zero if NAK'd
}


// Sending a byte of data with SWI2C:
_Bool SWI2C_SendByte_data(uint8_t address,
                         uint8_t reg,
                         uint8_t data)
{
    if (SWI2C_WriteByte(address, true, false))
    {
        if (SWI2C_WriteByte(reg, false, false)) // send desired register
        {
            if (SWI2C_WriteByte(data, false, true))
                return true; // send data, stop
        }
    }

    SWI2C_StopCond();
    return false;
}


// Receiving a byte of data with SWI2C:
uint8_t SWI2C_ReceiveByteData(uint8_t address,
                              uint8_t reg)
{
    if (SWI2C_WriteByte(address, true, false))
    {
        if (SWI2C_WriteByte(reg, false, false)) // send desired register
        {
            if (SWI2C_WriteByte((address) | 0x01, true, false)) // start again, send address, read
            {
                return SWI2C_ReadByte(false, true); // read data
            }
        }
    }

    SWI2C_StopCond();
    return 0; // return zero if NACKed
}


_Bool SWI2C_Transmit(uint8_t address, uint8_t data[], uint8_t size)
{
    if (SWI2C_WriteByte(address, true, false)) // first byte
    {
        for (int i = 0; i < size; i++)
        {
            if (i == size - 1)
            {
                if (SWI2C_WriteByte(data[i], false, true))
                    return true;
            }
            else
            {
                if (!SWI2C_WriteByte(data[i], false, false))
                    break; //last byte
            }
        }
    }

    SWI2C_StopCond();
    return false;
}


_Bool SWI2C_Receive(uint8_t address, uint8_t reg[], uint8_t *data, uint8_t reg_size, uint8_t size)
{
    if (SWI2C_WriteByte(address, true, false))
    {
        for (int i = 0; i < reg_size; i++)
        {
            if (!SWI2C_WriteByte(reg[i], false, false))
                break;
        }
        if (SWI2C_WriteByte(address | 0x01, true, false)) // start again, send address, read (LSB signifies R or W)
        {
            for (int j = 0; j < size; j++)
            {
                *data++ = SWI2C_ReadByte(false, false); // read data
            }
            SWI2C_StopCond();
            return true;
        }
    }
    SWI2C_StopCond();
    return false;
}

#endif //#if (I2C_MASTER_SW == 1)
