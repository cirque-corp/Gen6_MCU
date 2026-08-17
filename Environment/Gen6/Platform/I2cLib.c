#include "I2cLib.h"
#include "olympus_1p2.h"
#include <string.h>
#include <esirisc/interrupt.h>
#if (HOST_DR_USE_DELAY == 1)
#include "CRQ_HostDataReadyApi_Gpio.h"
#endif
#include "Platform.h"
#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
#include "CRQ_TimestampApi.h"
#endif

#if !defined I2C_TX_TIMEOUT_US
#define I2C_TX_TIMEOUT_US (500u)
#endif

#define I2C_READ_NOT_WRITE_BIT    0x01

typedef enum {
    i2c_write_op = 0,
    i2c_read_op = 1,
    i2c_no_op,
} i2c_operation_t;

typedef struct {
    uint8_t                         i2cHwInstance;          /**< 0-based number of I2C HW block to initialize */
    
    i2c_operation_t                 currentOperation;       /**< Track what operation is currently in progress */
    
    uint16_t                        i2cAddress;             /**< I2C address the HW should respond to (10-bit or 7-bit format) */
    void                            *callbackParameter;
    I2c_MasterWriteCallback_t       WriteCallback;
    I2c_MasterReadCallback_t        ReadCallback;
    I2c_MasterReadDoneCallback_t    ReadDoneCallback;
    
    uint16_t                        receiveBufMaxSize;      /**< The max size of transaction expected to this address */
    uint16_t                        receiveBufValidSize;    /**< Count of valid data bytes in receive buffer */
    uint8_t                         *receiveBuffer;         /**< buffer to hold I2C transaction data */
    
    const uint8_t                   *sendBuffer;            /**< buffer used for Master Read operations */
    uint16_t                        sendBufLength;          /**< length of send buffer */
    
    uint16_t                        validDataIndex;         /**< Index of current read/write location */
    uint16_t                        transactionByteCount;   /**< Total number of Tx/Rx bytes*/

    bool                            isThereMoreData;        /**< Indicates the need to call the read callback again before ending the transaction */

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
#if (I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
    uint8_t							sclGpioNum;				/**< GPIO number of SCL pin */
#endif
    bool							txTimerValid;			/**< True if txTimestampUs is valid */
    uint32_t						txTimestampUs;			/**< Timestamp at which point a byte of data is expected to have been clocked out and another interrupt received */
    uint16_t						resetCount;				/**< Count of the time's its been reset */
#endif

#if (I2C_HW_BUG_FIXED__ATOMIC_FLAG_REG_OPERATIONS == 0)
    /** These are I2C interrupt flags that have been dealt with but not
     *  cleared from the register, to avoid a bug where a simultaneous
     *  attempt to clear any bit and the HW trying to set a bit are conflicted. */
    uint32_t						processedButNotClearedFlags;
#endif
} I2c_Ctx_t;

I2c_Ctx_t    I2cContext = { 0 };

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
#include "GpioIsrManager.h"

static void CancelMissedNackHwWorkaround(void)
{
    // Invalidate the txTimer
    I2cContext.txTimerValid = false;

#if (I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
    // Disable GPIO interrupt
    _GPIO.INT_EN &= ~( 1 << I2cContext.sclGpioNum );
    _GPIO.INT_RAW_FLGS = ( 1 << I2cContext.sclGpioNum );
#endif
}

void I2c_CheckTxTimer(uint32_t timestampUs)
{
	if( I2cContext.txTimerValid
			&&
		((timestampUs - I2cContext.txTimestampUs) > I2C_TX_TIMEOUT_US)
		)
	{
        // Reset I2C if Host is stuck with SCL high and SDA low trying to perform a STOP
        if( ((_I2cSlave.CTL & A_I2C_CTL__SCL_VAL) != 0)
            &&
            ((_I2cSlave.CTL & A_I2C_CTL__SDA_VAL) == 0))
        {
            // The last TX byte was not successful. Back it out
            if(I2cContext.validDataIndex > 0)
            {
                --I2cContext.validDataIndex;
            }
            _I2cSlave.CTL |= A_I2C_CTL__RST; // reset i2c state machine
            I2cContext.resetCount++;
        }

        CancelMissedNackHwWorkaround();
	}
}
uint16_t I2c_GetResetCount()
{
	uint32_t state = esi_interrupt_disable();
	uint16_t resetCount = I2cContext.resetCount;
	esi_interrupt_restore(state);
	return resetCount;
}
#if (I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
void SCLGpioIsrCallback(void* pGpioIsrData)
{
    // This ISR can be called under two circumstances.
    // 1.) The txTimerValid is false and we've just hit our first clock
    // edge since loading the I2C TX register.
    // 2.) The txTimerValid is true and we've just detected our next
    // clock edge since the first one.
    //
    // The failure scenario is where we've missed the NACK and we are
    // holding SDA low and the HOST doesn't let SCL down because it
    // is waiting for SDA to rise for a STOP condition. Here, there
    // is only one clock-edge; the rising edge. If we see any other
    // edge, then we are not in this scenario and can give up on this
    // work-around.

    if(I2cContext.txTimerValid == false)
    {
        // State 1.) Mentioned above

        // Start the TX timer. The timer-tick interrupt will trigger
        // if we don't get an I2C interrupt in a timely manner.
        I2cContext.txTimestampUs = Cirque_GetTimestampUs();
        I2cContext.txTimerValid = true;

        // Acknowledge the edge interrupt
        _GPIO.INT_RAW_FLGS = ( 1 << I2cContext.sclGpioNum );

        // Check if SCL is still high
        if( (_I2cSlave.CTL & A_I2C_CTL__SCL_VAL) != 0 )
        {
            // Leave interrupt enabled looking for another edge
        }
        else
        {
            // We've detected a 2nd edge
            CancelMissedNackHwWorkaround();
        }
    }
    else
    {
        // State 2.) Mentioned above

        // We've detected a 2nd edge
        CancelMissedNackHwWorkaround();
    }
}
#endif //(I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
#endif // (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)




I2cHandle I2c_Init(
    I2c_InitData_t   *initData
    )
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
    volatile uint8_t status; // Used to clear volatile read registers
#pragma GCC diagnostic pop

#if !(EXCLUDE_PARAMETER_CHECKING == 1)    
    // Check parameters
    if ((initData == NULL) ||
        (initData->ReadCallback == NULL) ||
        (initData->WriteCallback == NULL) ||
        (initData->i2cHwInstance != 0) ||
        (initData->i2cAddress & 0xFF80) ||    // Only 7-bit address accepted
        (initData->bufferSize == 0))
    {
        goto ErrorExit;
    }
#endif

    // Use buffer provided
    I2cContext.receiveBuffer = initData->receiveBuffer;
    if (I2cContext.receiveBuffer == NULL) goto ErrorExit;

    I2cContext.receiveBufMaxSize = (uint16_t)initData->bufferSize;
    I2cContext.callbackParameter = initData->callbackParam;
    I2cContext.ReadCallback = initData->ReadCallback;
    I2cContext.WriteCallback = initData->WriteCallback;
    I2cContext.ReadDoneCallback = initData->ReadDoneCallback;
    I2cContext.i2cAddress = initData->i2cAddress;
    I2cContext.i2cHwInstance = initData->i2cHwInstance;
    I2cContext.receiveBufValidSize = 0;
    I2cContext.validDataIndex = 0;
    I2cContext.transactionByteCount = 0;
    I2cContext.currentOperation = i2c_no_op;
    I2cContext.sendBuffer = NULL;
    I2cContext.sendBufLength = 0;
#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
    I2cContext.resetCount = 0;
#endif
    
    // Apply GPIO mux settings
    I2cPinMux_t muxSettings = Get_I2C_pin_mux();
    uint8_t i2cMuxAsSingleByte = (0xF & muxSettings.sclGpio) | ((0xF & muxSettings.sdaGpio) << 4);
	_SysController.GPIO_MUX1 = (_SysController.GPIO_MUX1 &
			~(
				(A_SYS_GPIO_MUX1__SEL_MASK << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT)
				|
				(A_SYS_GPIO_MUX1__SEL_MASK << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT)
			))
			|
			(i2cMuxAsSingleByte << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT);
	uint32_t i2cGpioMask = (1 << muxSettings.sclGpio) | (1 << muxSettings.sdaGpio);
	_GPIO.ALT_FUNCT |= i2cGpioMask;
	_GPIO.IE |= i2cGpioMask;
	_GPIO.OD |= i2cGpioMask;

    // Initialize the HW
	_I2cSlave.CTL &= ~A_I2C_CTL__EN;	// Stop I2C module
    _I2cSlave.TXD = 0xFF;                                    // SDA Port High
    _I2cSlave.SLV_ADDR                  = (uint8_t)I2cContext.i2cAddress;            // Slave address set
    _I2cSlave.MODE                = 0;                                    // Drive buffer Strength Set. Set to 1 for Fast-Mode Plus
    _I2cSlave.IRQ_MASK = A_I2C_IRQ_MASK__START | A_I2C_IRQ_MASK__STOP; // Don't interrupt on start condition. Only enable STOP condition after an address match
#if (I2C_FAST_MODE_PLUS == 1)
    _I2cSlave.MODE = A_I2C_MODE__FMP_EN;								// Enable FastMode+ if defined
#endif
    _I2cSlave.CTL |= A_I2C_CTL__EN;		// Start I2C module
    status = (uint8_t)_I2cSlave.FLAG_CLR;                                // Clear I2C Interrupt & INT_STATUS

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0) && (I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
    GpioIsrData sclGpioIsrData =
    {
    	.Callback = SCLGpioIsrCallback,
    	.pCallbackData = NULL,

    };

    I2cContext.sclGpioNum = muxSettings.sclGpio;

    uint32_t gpioMask = ( 1 << I2cContext.sclGpioNum );

	_GPIO.INT_TYPE |= gpioMask; // Edge-sensitive interrupt
	_GPIO.INT_BOTH_EDGE |= gpioMask;  // Both edges

    GpioIsrManager_RegisterIsrCallback(I2cContext.sclGpioNum, &sclGpioIsrData);
#endif

    return (I2cHandle)&I2cContext;

ErrorExit:

    return (I2cHandle)NULL;
}

osStatus I2c_Delete(
    I2cHandle   hI2c
    )
{
    I2c_Ctx_t    *i2cCtx = (I2c_Ctx_t*)hI2c;
    
    if (i2cCtx == NULL) return osErrorParameter;
    
    _I2cSlave.CTL &= ~A_I2C_CTL__EN;	// Stop I2C module

    i2cCtx->receiveBuffer = NULL;
    i2cCtx->receiveBufMaxSize = 0;
    i2cCtx->ReadCallback = NULL;
    i2cCtx->WriteCallback = NULL;

    return osOK;
}

osStatus I2c_GetBuffer(
    I2cHandle   hI2c,
    uint8_t     **buffer,
    uint16_t    *size
    )
{
    I2c_Ctx_t    *i2cCtx = (I2c_Ctx_t*)hI2c;

#if !(EXCLUDE_PARAMETER_CHECKING == 1)
    if ((hI2c == NULL) ||
        (buffer == NULL) ||
        (size == NULL))
    {
        return osErrorParameter;
    }
#endif

    *buffer = i2cCtx->receiveBuffer;
    *size = i2cCtx->receiveBufMaxSize;

    return osOK;
}

#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __i2c_interrupt(void)
#else
void __attribute__((interrupt)) I2cSlaveIsr(void)
#endif
{
	volatile uint8_t raw_flags, receive_status, receive_data;
    osStatus    status;
    
    raw_flags = _I2cSlave.FLAG;
	receive_data    = (uint8_t)_I2cSlave.RXD;
	receive_status = raw_flags
#if (I2C_HW_BUG_FIXED__ATOMIC_FLAG_REG_OPERATIONS == 0)
	 & ~(I2cContext.processedButNotClearedFlags)
#endif
	;

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
    bool startTxTimer = false;
	I2cContext.txTimerValid = false; // Reset TX timer since we now have another interrupt
#endif

	if(receive_status & A_I2C_FLAG__STOP)
	{
		_I2cSlave.IRQ_MASK = A_I2C_IRQ_MASK__START | A_I2C_IRQ_MASK__STOP; // Disable STOP condition interrupt until next address match

		if(I2cContext.currentOperation == i2c_write_op)
		{
			// Report write data to the upper layer.
			I2cContext.WriteCallback(I2cContext.callbackParameter, I2cContext.receiveBuffer, I2cContext.receiveBufValidSize);
			I2cContext.currentOperation = i2c_no_op;
		}
		else if(I2cContext.currentOperation == i2c_read_op)
		{
			// Master has ended transmission and we didn't get a chance above to call ReadDone. Call read callback to report how much the master read
			I2cContext.transactionByteCount += I2cContext.validDataIndex;
			I2cContext.ReadDoneCallback(I2cContext.callbackParameter, I2cContext.transactionByteCount);
			I2cContext.currentOperation = i2c_no_op;
		}
	}

	if(receive_status & A_I2C_FLAG__ADDR)
	{
#if (HOST_DR_USE_DELAY == 1)
		// Process any pending Host DR actions before callback functions run
		// The I2C clock should be stretched, so it is OK change the HostDR
		// state. (Otherwise it could be coincident with SCL and cause false
		// clock pulses.
		HostDataReady_ProcessDelay();
#endif
		if(I2cContext.currentOperation == i2c_write_op)
		{
			// Report write data to the upper layer.
			I2cContext.WriteCallback(I2cContext.callbackParameter, I2cContext.receiveBuffer, I2cContext.receiveBufValidSize);
			I2cContext.currentOperation = i2c_no_op;
		}

		// Start of transaction
		if((receive_data & I2C_READ_NOT_WRITE_BIT) == i2c_read_op)
		{
			I2cContext.currentOperation = i2c_read_op;

			// Get read data from upper layer
			I2cContext.isThereMoreData = false;
			status = I2cContext.ReadCallback(I2cContext.callbackParameter, &I2cContext.sendBuffer, &I2cContext.sendBufLength, &I2cContext.isThereMoreData);
			if(status != osOK) goto EarlyExit;

			// Initialize read index
			I2cContext.validDataIndex = 0;
			I2cContext.transactionByteCount = 0;

			if(I2cContext.validDataIndex < I2cContext.sendBufLength)
				_I2cSlave.TXD = I2cContext.sendBuffer[I2cContext.validDataIndex++];
			else
				_I2cSlave.TXD = 0xA5;

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
			startTxTimer = true;
#endif
		}
		else
		{
			I2cContext.currentOperation = i2c_write_op;
			I2cContext.validDataIndex = 0;
			I2cContext.transactionByteCount = 0;
			I2cContext.receiveBufValidSize = 0;
		}
	}
	else if(receive_status & (A_I2C_FLAG__RX_DATA | A_I2C_FLAG__TX_DATA) )
	{
		if(I2cContext.currentOperation == i2c_read_op)
		{
			if( (receive_status & A_I2C_FLAG__NACK) == 0 )
			{
				if (I2cContext.validDataIndex < I2cContext.sendBufLength)
				{
					_I2cSlave.TXD = I2cContext.sendBuffer[I2cContext.validDataIndex++];
				}
				else
				{
					if (I2cContext.isThereMoreData)
					{
						// Get read data from upper layer
						I2cContext.isThereMoreData = false;
						status = I2cContext.ReadCallback(I2cContext.callbackParameter, &I2cContext.sendBuffer, &I2cContext.sendBufLength, &I2cContext.isThereMoreData);
						if (status != osOK) goto EarlyExit;

						// Initialize read index
						I2cContext.transactionByteCount += I2cContext.validDataIndex;
						I2cContext.validDataIndex = 0;

						if (I2cContext.validDataIndex < I2cContext.sendBufLength)
							_I2cSlave.TXD = I2cContext.sendBuffer[I2cContext.validDataIndex++];
						else
							_I2cSlave.TXD = 0xA5;
					}
					else
					{
						_I2cSlave.TXD = 0xA5;
					}
				}

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
				startTxTimer = true;
#endif

			}
		}
		else if(I2cContext.currentOperation == i2c_write_op)
		{
			if(I2cContext.receiveBufValidSize <= I2cContext.receiveBufMaxSize)
				I2cContext.receiveBuffer[I2cContext.receiveBufValidSize++] = receive_data;
		}
	}

EarlyExit:

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)

#if (I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
    // Enable GPIO interrupt if we need to check for transmission.
	// It is important to do this BEFORE releasing clock stretching
	// via FLAG register.
    if (startTxTimer)
    {
    	// Enable SCL GPIO interrupt. When it rises, the timer will be started
    	_GPIO.INT_RAW_FLGS = ( 1 << I2cContext.sclGpioNum );
    	_GPIO.INT_EN |= ( 1 << I2cContext.sclGpioNum );
    }
#else
    if (startTxTimer)
    {
        // Start the TX timer. The timer-tick interrupt will trigger
        // if we don't get an I2C interrupt in a timely manner.
        I2cContext.txTimestampUs = Cirque_GetLowResTimestampUs();
        I2cContext.txTimerValid = true;
    }
#endif //(I2C_HW_BUG__ACK_FALSE_POSITIVE__NO_SUPPORT_FOR_LAZY_HOST == 0)
#endif //(I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)

#if (I2C_HW_BUG_FIXED__ATOMIC_FLAG_REG_OPERATIONS == 0)
    // Only clear flags when at least one of them causes
    // SCL to stretch. This way, we can be assured that
    // the I2C HW won't be attempting to set a bit while
    // this FW is clearing a/some bit/bits.
	if((raw_flags & (I2C_FLAGS_THAT_CLOCK_STRETCH)) != 0)
#endif
    {
    	_I2cSlave.FLAG = raw_flags;	// Clear only status bytes we've dealt with
#if (I2C_HW_BUG_FIXED__ATOMIC_FLAG_REG_OPERATIONS == 0)
    	I2cContext.processedButNotClearedFlags = 0;
#endif
    }
#if (I2C_HW_BUG_FIXED__ATOMIC_FLAG_REG_OPERATIONS == 0)
	else
	{
		I2cContext.processedButNotClearedFlags = raw_flags;
		// We would need to disable IRQs via the IRQ_MASK register
		// here, but the STOP condition should be the only one that
		// executes this code, and that one is already being handled.
	}
#endif
    esi_interrupt_acknowledge(VectorNumber_Vi2cSlave);

#if (HOST_DR_USE_DELAY == 1)
	if(receive_status & A_I2C_FLAG__STOP)
	{
		// Process any pending Host DR actions after STOP condition. This should
		// be OK because we've just finished a check for a START condition of
		// another transaction. If we quickly process HostDR actions now, we
		// are probably going to avoid DR rising coincident with SCL and cause a
		// problem for the I2C HW state machine.
		HostDataReady_ProcessDelay();
	}
#endif

    if(receive_status & A_I2C_FLAG__ADDR)
    {
    	_I2cSlave.IRQ_MASK = A_I2C_IRQ_MASK__START;	// Enable STOP condition interrupt
    }

    // reset interrupt trigger if there are any pending I2C events to process
    // but only events that we have an IRQ set for
    if( (_I2cSlave.FLAG & ~_I2cSlave.IRQ_MASK) != 0 )
    {
        esi_interrupt_set_pending(1 << VectorNumber_Vi2cSlave); // Manually re-evaluate this ISR
    }
    return;
}
