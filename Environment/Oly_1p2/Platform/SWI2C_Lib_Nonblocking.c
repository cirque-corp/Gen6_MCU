/* 
 * SWI2C_Lib_Nonblocking.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "olympus_1p2.h"
#include "CRQ_TimestampApi.h"
#include "ProjectConfig.h"
#include "SWI2C_Lib.h"
#include "GenericRingBuffer.h"
#include "TimerHw.h"
#include "PlatformFunctions.h"

#define SWI2C_NUM_PACKETS 5


#define READ_BIT 0x01

#if (I2C_MASTER_SW == 1)
typedef enum
{
    SWI2C_StateStart,
    SWI2C_StateWriteAddress,
    SWI2C_StateWriteRegister,
    SWI2C_StateWriteData,

    SWI2C_StateRestart,
    SWI2C_StateWriteAddressRead,
    SWI2C_StateReadByte,

    SWI2C_StateStop,

    SWI2C_StateIdle = 0xFF,
} SWI2C_States;


typedef enum
{
    SWI2C_SubstateError = 0xFE,
    SWI2C_SubstateDone = 0xFF,
} SWI2C_Substates;

typedef enum
{
    SWI2C_AckState_Ack,
    SWI2C_AckState_Nack,
    SWI2C_AckState_Idle,
} SWI2C_AckState;


static void HandleStart(void);
static void HandleStop(void);
static void HandleWriteByte(void);
static void HandleReadByte(void);
static void NextState(void);



static SWI2C_States state = SWI2C_StateIdle;
static uint8_t substate = SWI2C_SubstateDone;
static uint8_t currentByte;
static uint8_t currentByteIdx = 0;
static uint8_t currentBitIdx;
static SWI2C_AckState ackState;
static uint8_t g_readData[20];
static uint8_t g_readDataSize = 0;

/*
 * Eventually this will have to be made to work around all the activities on
 * the Olympus chip.
 * It will need a state machine, a ServiceI2C function - that moves the communication along
 * it will have to work
 */


/*NOTE: below is an effort to make a software I2C interface that is non-blocking,
 * using a state machine and toggling the SCK and SDA lines when SWI2C_ServiceI2C
 * is called. It is unfinished and untested.
 */

typedef struct packet
{
    uint8_t address;
    uint8_t reg;
    uint8_t length;
    uint8_t data[SWI2C_MAX_PACKET_LENGTH];
}packet_t ;

static uint8_t g_totalBytes;

static packet_t currentPacket;
static RingBuffer packetBuffer;
static uint8_t packetBufferData[sizeof(packet_t) * SWI2C_NUM_PACKETS];
/* Add packet to packets array
 *
 */

static TimerCtx_t * SWI2C_TimerCtx;

void SWI2C_TimerIsrHandler(void)
{
	SWI2C_ServiceI2C();
}

void SWI2C_NonBlocking_Init(void)
{
    SWI2C_TimerCtx = Timer_Init( TimerType_Periodic, SWI2C_TimerIsrHandler, 10, false );
    Timer_MaskInterrupt(SWI2C_TimerCtx);

    memset(&currentPacket, 0, sizeof(currentPacket));

    rb_init(&packetBuffer, packetBufferData, sizeof(packetBufferData));
}

SWI2C_Status SWI2C_Write(uint8_t address, uint8_t reg, uint8_t value)
{
    return SWI2C_WriteMultipleBytes(address, reg, 1, &value);
}


SWI2C_Status SWI2C_WriteMultipleBytes(
        uint8_t address,
        uint8_t reg,
        uint8_t length,
        uint8_t *data)
{
	packet_t curr;
	SWI2C_Status status = SWI2C_StatusBusy;

	if (length > SWI2C_MAX_PACKET_LENGTH)
	{
		return SWI2C_StatusPacketTooLarge;
	}

	uint32_t intStatus = Platform_DisableInterrupts();

	size_t availableBytes = rb_remain(&packetBuffer);

	if(availableBytes >= sizeof(packet_t))
	{
		curr.address = address;
		curr.reg = reg;
		curr.length = length;

		memcpy(&curr.data[0], data, length);

        rb_write(&packetBuffer, (uint8_t*)&curr, sizeof(curr));

		status = SWI2C_StatusOk;
	}

    Timer_UnMaskInterrupt(SWI2C_TimerCtx);

    Platform_EnableInterrupts(intStatus);

    return status;
}


SWI2C_Status SWI2C_RequestRead(uint8_t address, uint8_t reg, uint8_t length)
{
	packet_t curr;
	SWI2C_Status status = SWI2C_StatusBusy;

	if (length > SWI2C_MAX_PACKET_LENGTH)
	{
		return SWI2C_StatusPacketTooLarge;
	}

	uint32_t intStatus = Platform_DisableInterrupts();

	size_t availableBytes = rb_remain(&packetBuffer);

	if(availableBytes >= sizeof(packet_t))
	{
		curr.address = address | READ_BIT;
		curr.reg = reg;
		curr.length = length;

        rb_write(&packetBuffer, (uint8_t*)&curr, sizeof(curr));

		status = SWI2C_StatusOk;
	}

    Timer_UnMaskInterrupt(SWI2C_TimerCtx);

    Platform_EnableInterrupts(intStatus);

    return status;
}


SWI2C_Status SWI2C_GetReadData(
        uint8_t *data,
        uint8_t *length,
        uint8_t maxLength)
{
    if (g_readDataSize == 0)
    {
        return SWI2C_StatusNoDataAvailable;
    }

    *length = maxLength;
    if (maxLength > g_readDataSize)
    {
        *length = g_readDataSize;
    }

    memcpy(&data[0], &g_readData[0], *length);

    g_readDataSize = 0;

    return SWI2C_StatusOk;
}


SWI2C_Status SWI2C_ServiceI2C(void)
{

    //TODO: check that enough time has passed

    if (substate == SWI2C_SubstateDone)
    {
        NextState();
    }

    switch (state)
    {
        case SWI2C_StateStart:
        case SWI2C_StateRestart:

            HandleStart();
            break;
        case SWI2C_StateStop:
            HandleStop();
            break;
        case SWI2C_StateWriteAddress:
        case SWI2C_StateWriteRegister:
        case SWI2C_StateWriteData:
            HandleWriteByte();
            break;
        case SWI2C_StateReadByte:
            HandleReadByte();
            break;
        default:
            break;
    }
    if (state == SWI2C_StateIdle)
    {
    	substate = SWI2C_SubstateDone;
        return SWI2C_StatusOk;
    }
    return SWI2C_StatusBusy;
}


//SCL should be low
static void HandleStart(void)
{
    switch (substate)
    {
        case 1:
            SWI2C_SET_PIN(SWI2C_SCL_ICIO);
            SWI2C_SET_PIN(SWI2C_SDA_ICIO);
            substate++;
            break;
        case 2:
            SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);
            substate++;
            break;
        case 3:
            SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);
            substate = SWI2C_SubstateDone;
            break;
        default:
            substate = SWI2C_SubstateDone;
            break;
    }
}


//SCL should be low
static void HandleStop(void)
{
    switch (substate)
    {
        case 1:
            SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);
            substate++;
            break;
        case 2:
            SWI2C_SET_PIN(SWI2C_SCL_ICIO);
            substate++;
            break;
        case 3:
            SWI2C_SET_PIN(SWI2C_SDA_ICIO);
            substate = SWI2C_SubstateDone;
            break;
        default:
            substate = SWI2C_SubstateDone;
    }
}


//CLK should be low
static void HandleWriteByte(void)
{
	int passCount = 1;
	while(passCount-- > 0)
    {
		switch (substate)
		{
			//set data value
			case 1:
			{
				if (currentByte & 0x80)
				{
					SWI2C_SET_PIN(SWI2C_SDA_ICIO);
				}
				else
				{
					SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);
				}
				//shift out MSB in preparation for next write
				currentByte <<= 1;
				currentBitIdx++;

				substate++;
				break;
			}
			//release CLK
			case 2:
				SWI2C_SET_PIN(SWI2C_SCL_ICIO);
				substate++;
				break;
			//check for clock stretching
			case 3:
				if (SWI2C_READ_PIN(SWI2C_SCL_ICIO))
				{
					substate++;
					++passCount;	// Immediately proceed to next substate
				}
				break;
			//Clear CLK
			case 4:
				SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);
				substate++;
				break;
			//check for end of byte
			case 5:
				if (currentBitIdx == 8)
				{
					SWI2C_SET_PIN(SWI2C_SDA_ICIO);
					substate++;
				}
				else
				{
					substate = 1;
					++passCount;	// Immediately proceed to next substate
				}
				break;
			//check for ACK
			case 6:
			{
				uint8_t b;

				b = SWI2C_READ_PIN(SWI2C_SDA_ICIO);
				if (b)
				{
					ackState = SWI2C_AckState_Nack;
				}
				else
				{
					ackState = SWI2C_AckState_Ack;
				}
				substate++;
				break;
			}

			//release CLK
			case 7:
				SWI2C_SET_PIN(SWI2C_SCL_ICIO);
				substate++;
				break;

			//check for clock stretching
			case 8:
				if (SWI2C_READ_PIN(SWI2C_SCL_ICIO))
				{
					SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);
					substate = SWI2C_SubstateDone;
				}
				break;

			default:
				substate = 0;
				break;
		}
    }
}


static void HandleReadByte(void)
{
    switch (substate)
    {
        //release SDA
        case 1:
        	SWI2C_SET_PIN(SWI2C_SDA_ICIO);
            substate++;
            break;

        //release SCL
        case 2:
        	SWI2C_SET_PIN(SWI2C_SCL_ICIO);
            substate++;
            break;

        //check for clock stretching
        case 3:
            if (SWI2C_READ_PIN(SWI2C_SCL_ICIO))
            {
                substate++;
            }
            break;

        //read SDA
        case 4:
        {
            uint8_t b;

            b = SWI2C_READ_PIN(SWI2C_SDA_ICIO);
            if (b)
            {
                currentByte |= 1;
            }
            currentBitIdx++;
            substate++;
            break;
        }

        //lower SCL & next bit
        case 5:
            SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);

            if (currentBitIdx < 8)
            {
                currentByte <<= 1;
                substate = 1;
            }
            else
            {
                g_readData[currentByteIdx] = currentByte;
                currentByteIdx++;
                substate++;
            }
            break;

        //Ack/Nack
        case 6:
            if(currentByteIdx < g_totalBytes)
            {
                //Ack
                SWI2C_CLEAR_PIN(SWI2C_SDA_ICIO);
            }
            else
            {
                //Nack - indicates the end of reading data
                SWI2C_SET_PIN(SWI2C_SDA_ICIO);
            }
            substate++;
            break;

        //release SCL
        case 7:
        	SWI2C_SET_PIN(SWI2C_SCL_ICIO);
            substate++;
            break;

        //check for clock stretching & repeat/end
        case 8:
            if (SWI2C_READ_PIN(SWI2C_SCL_ICIO))
            {
                if(currentByteIdx < g_totalBytes)
                {
                    substate = 1;
                    currentByte = 0;
                    currentBitIdx = 0;
                }
                else
                {
                    substate = SWI2C_SubstateDone;
                }
            SWI2C_CLEAR_PIN(SWI2C_SCL_ICIO);
            }
            break;
        default:
            break;
    }
}


static void NextState(void)
{
    switch(state)
    {
        case SWI2C_StateStart:
            state = SWI2C_StateWriteAddress;
            currentByte = currentPacket.address & ~READ_BIT;
            break;

        case SWI2C_StateWriteAddress:
            if (ackState == SWI2C_AckState_Ack)
            {
                state = SWI2C_StateWriteRegister;
                currentByte = currentPacket.reg;
            }

            //retry
            else
            {
                state = SWI2C_StateStart;
            }
            break;

        case SWI2C_StateWriteRegister:
            if (ackState == SWI2C_AckState_Ack)
            {
                //read
                if (currentPacket.address & READ_BIT)
                {
                    state = SWI2C_StateRestart;
                }
                //write
                else
                {
                    state = SWI2C_StateWriteData;
                    currentByteIdx = 0;
                    currentByte = currentPacket.data[currentByteIdx];
                    ++currentByteIdx;
                }
            }

            //retry
            else
            {
                state = SWI2C_StateStart;
            }
            break;

        case SWI2C_StateWriteData:
            if ((ackState == SWI2C_AckState_Ack)
            		&&
				(currentPacket.length > currentByteIdx))
            {
            	currentByte = currentPacket.data[currentByteIdx];
				++currentByteIdx;
            }
            else
            {
				state = SWI2C_StateStop;
            }
            break;

        case SWI2C_StateRestart:
            state = SWI2C_StateWriteAddressRead;
            currentByte = currentPacket.address | READ_BIT;
            break;
        case SWI2C_StateWriteAddressRead:
            state = SWI2C_StateReadByte;
            break;

        case SWI2C_StateReadByte:
            state = SWI2C_StateStop;
            break;

        case SWI2C_StateStop:
            state = SWI2C_StateIdle;
            break;



        case SWI2C_StateIdle:
        {
        	uint32_t intStatus = Platform_DisableInterrupts();
        	if( !rb_is_empty(&packetBuffer))
        	{
        		state = SWI2C_StateStart;
				// populate currentPacket
				rb_read(&packetBuffer, (uint8_t*)&currentPacket, sizeof(currentPacket), true);
        	}
        	else
        	{
        		Timer_MaskInterrupt(SWI2C_TimerCtx);
        	}
        	Platform_EnableInterrupts(intStatus);
            break;
        }
        default:
            break;

    }
    substate = 1;
    currentBitIdx = 0;
    ackState = SWI2C_AckState_Idle;

}

#endif //#if (I2C_MASTER_SW == 1)
