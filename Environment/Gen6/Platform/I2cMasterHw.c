#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "PlatformFunctions.h"
#include "I2cMasterHw.h"
#include "ProjectConfig.h"
#include "Isr.h"
#include "olympus_1p2.h"
//#include "ProjectConfig_Options.h"
#include "QuickMeasView.h"
#include <esirisc/interrupt.h>
#include <esirisc/i2c.h>

uint8_t rxDone = 0;

static uint8_t RxBufferisDone = 0;

void SetRxBufferStatus(uint8_t setValue)
{
	RxBufferisDone = setValue;
}
uint8_t GetRxBufferStatus()
{
   return RxBufferisDone;

}


#if (I2C_MASTER_HW == 1)
//#define I2C_MASTER_ALLOW_NESTED_INTERRUPTS // Useful for testing I2C with same chip

typedef struct I2cMaster_IsrData_t
{
	uint8_t *txBuffer;
	uint8_t *rxBuffer;

	uint8_t txBytesSent;
	uint8_t txSize;
	uint8_t rxBytesReceived;
	uint8_t rxSize;

	uint8_t I2cAddress;

	uint8_t callCount;
	I2cMasterStatus_t status;

} I2cMaster_IsrData_t;

static I2cMaster_IsrData_t IsrContext;
static uint8_t TxBuffer[60];

static void DisableI2cInterrupts();
static void DisableI2cTxInterrupts();
static void DisableI2cRxInterrupts();
static void EnableI2cTxInterrupts();
static void EnableI2cRxInterrupts();

void I2cMasterHw_Init()
{
	_GPIO.IE |= (1 << I2C_MASTER_SCL_ICIO) | (1 << I2C_MASTER_SDA_ICIO);
	_GPIO.DATA_OUT |= (1 << I2C_MASTER_SCL_ICIO) | (1 << I2C_MASTER_SDA_ICIO);
	_GPIO.PULL_EN |= (1 << I2C_MASTER_SCL_ICIO) | (1 << I2C_MASTER_SDA_ICIO);
	_GPIO.PULL_POL &= ~((1 << I2C_MASTER_SCL_ICIO) | (1 << I2C_MASTER_SDA_ICIO));
	_SysController.GPIO_MUX1 =
		(
			_SysController.GPIO_MUX1
			&
			~(
				(A_SYS_GPIO_MUX1__SEL_MASK << A_SYS_GPIO_MUX1__I2Cm_SCL_SEL_SHIFT)
				|
				(A_SYS_GPIO_MUX1__SEL_MASK << A_SYS_GPIO_MUX1__I2Cm_SDA_SEL_SHIFT)
			 )
		)
		|
		(I2C_MASTER_SCL_ICIO << A_SYS_GPIO_MUX1__I2Cm_SCL_SEL_SHIFT)
		|
		(I2C_MASTER_SDA_ICIO << A_SYS_GPIO_MUX1__I2Cm_SDA_SEL_SHIFT);
	_GPIO.ALT_FUNCT |= (1 << I2C_MASTER_SCL_ICIO) | (1 << I2C_MASTER_SDA_ICIO);
	_GPIO.OD |= (1 << I2C_MASTER_SCL_ICIO) | (1 << I2C_MASTER_SDA_ICIO);

#if (I2C_MASTER_ALLOW_NESTED_INTERRUPTS == 1)
	// Set priority lower than others. This allows looping slave and master I2C for testing
	esi_interrupt_set_priority_16(1);
#endif

	IsrContext.status = I2cMStatus_Idle;
	IsrContext.callCount = 0;

	_i2c_master.control = ESI_I2C_MASTER | ESI_I2C_RESET_FSM;

	esi_i2c_reset_fifos(&_i2c_master);
	esi_i2c_set_mode (&_i2c_master, 75000000 / (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_CFG_MASK), ESI_I2C_MODE_FAST);

	//_i2c_master.tx_hold_cycles = 12; // 300ns hold time at 37.5MHz
	//_i2c_master.rx_hold_cycles = ??;
	_i2c_master.filter_cycles = 2; // ??

	_i2c_master.status = 0xFFFF; // Clear all status bits

}

Cirque_Status_t I2cMasterHw_Transact_InternalBuffer( uint8_t slaveAddress,
		uint8_t *writeData, size_t writeLength,
		uint8_t *readData, size_t readLength )
{
	if(writeLength > sizeof(TxBuffer))
	{
		return Cirque_ErrorNoMemory;
	}

	memcpy(&TxBuffer[0], writeData, writeLength);

	Cirque_Status_t status = I2cMasterHw_Transact(slaveAddress, &TxBuffer[0], writeLength, readData, readLength);

	return status;
}

Cirque_Status_t I2cMasterHw_Transact( uint8_t slaveAddress,
		uint8_t *writeData, size_t writeLength,
		uint8_t *readData, size_t readLength )
{
	const size_t AddrBytes = 1;
	bool isRestartNeeded = (writeData != NULL) && (readData != NULL) ? true : false;
	uint8_t cmdHeader[3] = {
		ESI_I2C_TX_START | ESI_I2C_TX_STOP_ON_NACK | ( isRestartNeeded ? 0 : ESI_I2C_TX_STOP),
	};



    uint32_t intStatus = Platform_DisableInterrupts();
    uint32_t status = _i2c_master.status;



	if(status & (ESI_I2C_IF_BUSY | ESI_I2C_BUS_BUSY) )
    {
	    Platform_EnableInterrupts(intStatus);
	    return Cirque_ErrorResource;
    }



	esi_i2c_reset_fifos(&_i2c_master);
	_i2c_master.status = status; // clear status flags
	_i2c_master.control |= ESI_I2C_RESET_FSM;



    _i2c_master.control |= ESI_I2C_NACK_IE_MASK;



	IsrContext.rxBuffer = readData;
	IsrContext.txBuffer = writeData;



	IsrContext.txBytesSent = 0;
	IsrContext.txSize = writeLength;
	IsrContext.rxBytesReceived = 0;
	IsrContext.rxSize = readLength;



	IsrContext.I2cAddress = slaveAddress;



	// Address
	cmdHeader[2] = (slaveAddress << 1);



	// Are we performing a write first
	if(writeData != NULL)
	{
		IsrContext.status = I2cMStatus_Busy_Tx;
		cmdHeader[1] = writeLength + AddrBytes;
		if(readData != NULL)
		{
			// If doing a more complicated write-restart-read I2C operation,
			// don't use the DMA. Instead use the ISR
			EnableI2cTxInterrupts();
		}
	}
	else if(readData != NULL)
	{
		IsrContext.status = I2cMStatus_Busy_Rx;
		cmdHeader[1] = readLength + AddrBytes;
		cmdHeader[2] |= 0x1; // Read-not-Write bit
		EnableI2cRxInterrupts();
	}
	else
	{
	    Platform_EnableInterrupts(intStatus);
		return Cirque_ErrorParameter;
	}



	for(int i = 0; i < sizeof(cmdHeader)/sizeof(cmdHeader[0]); ++i)
	{
		_i2c_master.tx_data = cmdHeader[i];
	}



	esi_i2c_enable(&_i2c_master);



	if( (writeData != NULL) && (readData == NULL) )
	{
		// Only use the TX DMA for write-only transactions
		_DataFlow.DMA_I2C_TX_ADDR = (unsigned int)writeData;
		_DataFlow.DMA_I2C_TX_CTL = DMA_I2C_ONE_SHOT | DMA_I2C_MS_SEL_MASTER | (DMA_I2C_LENGTH & (writeLength-1)) | DMA_I2C_EN;
	}





	Platform_EnableInterrupts(intStatus);



	return Cirque_OK;
}

I2cMasterStatus_t I2cMasterHw_GetStatus()
{
	if(((_DataFlow.DMA_I2C_TX_CTL & DMA_I2C_EN) == 0)
		&&
		(IsrContext.rxBuffer == NULL)
		&&
		(IsrContext.status == I2cMStatus_Busy_Tx))
	{
		IsrContext.status = I2cMStatus_Idle;
	}
	return IsrContext.status;
}

#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __i2cm_interrupt(void)
#else
void __attribute__((interrupt)) I2cMasterIsr(void)
#endif
{
#if (I2C_MASTER_ALLOW_NESTED_INTERRUPTS == 1)
	esi_interrupt_enable();
#endif

	++IsrContext.callCount;

	uint32_t hwStatus = _i2c_master.status;

	// Handle errors
	if(hwStatus &
		(
			ESI_I2C_TX_OVERFLOW
			| ESI_I2C_RX_OVERFLOW
			| ESI_I2C_RX_UNDERFLOW
			| ESI_I2C_ARB_LOST
			| ESI_I2C_TX_UNDERFLOW
			| ESI_I2C_NACK
			| ESI_I2C_BUS_BUSY
		)
	)
	{
		IsrContext.status = I2cMStatus_Error;
        _DataFlow.DMA_I2C_TX_CTL = DMA_I2C_DIS;
		esi_i2c_disable(&_i2c_master);
		DisableI2cInterrupts();
		_i2c_master.status = ESI_I2C_TX_OVERFLOW
				| ESI_I2C_RX_OVERFLOW
				| ESI_I2C_RX_UNDERFLOW
				| ESI_I2C_ARB_LOST
				| ESI_I2C_TX_UNDERFLOW
				| ESI_I2C_NACK
				| ESI_I2C_BUS_BUSY; // Clear sticky status flags
		return;
	}

	// Handle TX
	if(IsrContext.status == I2cMStatus_Busy_Tx)
	{
		while((hwStatus & ESI_I2C_TX_FULL) == 0)
		{
			if(IsrContext.txBytesSent < IsrContext.txSize)
			{
				_i2c_master.tx_data = IsrContext.txBuffer[IsrContext.txBytesSent++];
			}
			else
			{
				break;
			}
			hwStatus = _i2c_master.status;
		}

		// Make sure all TX data is fully sent before disabling HW
		if(IsrContext.txBytesSent == IsrContext.txSize)
		{
			// TX action is complete
			// See if we need to transition to RX
			if(IsrContext.rxBuffer != NULL)
			{
				IsrContext.status = I2cMStatus_Busy_TransitionToRx;
			}
			else
			{
				// Just end operation
				IsrContext.status = I2cMStatus_Idle;
				DisableI2cInterrupts();
			}
		}
	}

	// Handle RX
	if(IsrContext.status == I2cMStatus_Busy_Rx)
	{
		while( (hwStatus & ESI_I2C_RX_EMPTY) == 0 )
		{
			uint8_t readData = (uint8_t)_i2c_master.rx_data;
			if(IsrContext.rxBytesReceived < IsrContext.rxSize)
			{
				IsrContext.rxBuffer[IsrContext.rxBytesReceived++] = readData;
			}
			else
			{
				break;
			}
			hwStatus = _i2c_master.status;
		}

		if((IsrContext.rxBytesReceived == IsrContext.rxSize))
		{
			// RX action is complete
			IsrContext.status = I2cMStatus_Idle;
			DisableI2cInterrupts();
		}

		rxDone = 1;
		SetRxBufferStatus(1);
	}

	// Handle TX to RX transition (restart-read)
	if( (IsrContext.status == I2cMStatus_Busy_TransitionToRx)
		&& (hwStatus & ESI_I2C_TX_EMPTY)
		&& (IsrContext.rxBuffer != NULL)
	  )
	{
		_i2c_master.tx_data = ESI_I2C_TX_START | ESI_I2C_TX_STOP_ON_NACK | ESI_I2C_TX_STOP;
		_i2c_master.tx_data = 1 + IsrContext.rxSize;
		_i2c_master.tx_data = (IsrContext.I2cAddress << 1) | 0x1;
		IsrContext.status = I2cMStatus_Busy_Rx;

		DisableI2cTxInterrupts();
		EnableI2cRxInterrupts();
	}

    esi_interrupt_acknowledge(VectorNumber_Vi2cMaster);
}



static void DisableI2cInterrupts()
{
	_i2c_master.control &= ~(ESI_I2C_ARB_LOST_IE_MASK | ESI_I2C_NACK_IE_MASK);
	DisableI2cTxInterrupts();
	DisableI2cRxInterrupts();
}
static void DisableI2cTxInterrupts()
{
	_i2c_master.control &= ~(ESI_I2C_TX_IE_MASK);
	_i2c_master.txae_thresh = 0;
}
static void DisableI2cRxInterrupts()
{
	_i2c_master.control &= ~(ESI_I2C_RX_IE_MASK);
	_i2c_master.rxaf_thresh = 0;
}
static void EnableI2cTxInterrupts()
{
	_i2c_master.control |= ESI_I2C_TX_IE_MASK | ESI_I2C_NACK_IE_MASK | ESI_I2C_STOP_IE_MASK;
	//_i2c_master.txae_thresh = 1 | ESI_I2C_TXAE_INT_ENABLE;
}
static void EnableI2cRxInterrupts()
{
	_i2c_master.control |= ESI_I2C_RX_IE_MASK | ESI_I2C_NACK_IE_MASK | ESI_I2C_STOP_IE_MASK;
	//_i2c_master.rxaf_thresh = 3 | ESI_I2C_RXAF_INT_ENABLE;
}

#endif // I2C_MASTER_HW
