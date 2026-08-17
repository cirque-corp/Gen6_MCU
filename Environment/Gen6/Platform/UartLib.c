#include "UartLib.h"

#include "olympus_1p2.h"
#include "Isr.h"

#include "PlatformFunctions.h"

#include <stddef.h>
#include <esirisc/interrupt.h>

#define MAIN_OSC_RATE (75000000u)
#define UART_STATUS_ERROR_BITS (A_UART_STATUS__TXO | \
    A_UART_STATUS__RXO | A_UART_STATUS__RXB | \
    A_UART_STATUS__FE | A_UART_STATUS__PE)

static const uint8_t MaxTxGPIO = 11;
static const uint8_t MaxRxGPIO = 17;

struct UartData
{
	esi_uart_t	*hw;
	RingBuffer	*txBuffer;
	RingBuffer	*rxBuffer;
	bool initialized;
};

static struct UartData HwInstances[2] = {
	[0] = {
		.hw = &_uart0,
		.initialized = false,
	},

	[1] = {
		.hw = &_uart1,
		.initialized = false,
	}
};

void SetupUartMux(size_t UartInstanceIndex, uint8_t txGpio, uint8_t rxGpio)
{
	uint32_t txGpioMask = (1 << txGpio);
	uint32_t rxGpioMask = (1 << rxGpio);

	// Setup UART MUX selection
	uint32_t gpioMuxReg = _SysController.GPIO_MUX1;
	gpioMuxReg &= ~( ( A_SYS_GPIO_MUX1__SEL_MASK << ( A_SYS_GPIO_MUX1__UART0Tx_SEL_SHIFT + ( 8 * UartInstanceIndex ) ) ) |
			( A_SYS_GPIO_MUX1__SEL_MASK << ( A_SYS_GPIO_MUX1__UART0Rx_SEL_SHIFT + ( 8 * UartInstanceIndex ) ) ) );
	gpioMuxReg |= ( txGpio << ( A_SYS_GPIO_MUX1__UART0Tx_SEL_SHIFT + ( 8 * UartInstanceIndex ) ) ) |
			( rxGpio << ( A_SYS_GPIO_MUX1__UART0Rx_SEL_SHIFT + ( 8 * UartInstanceIndex ) ) );
	_SysController.GPIO_MUX1 = gpioMuxReg;
	_GPIO.OE = (_GPIO.OE | txGpioMask) & ~rxGpioMask;
	_GPIO.IE = ( _GPIO.IE | rxGpioMask) & ~txGpioMask;
	_GPIO.ALT_FUNCT |= txGpioMask | rxGpioMask;
}

UartInstance UartInit(
	size_t UartInstanceIndex,
	uint8_t txGpio, uint8_t rxGpio,
	RingBuffer *txBuffer,
	RingBuffer *rxBuffer,
	const UartSetup_t *setupData)
{
	struct UartData *ctx;

	if(
		(UartInstanceIndex > sizeof(HwInstances)/sizeof(HwInstances[0]))
		|| (txGpio > MaxTxGPIO)
		|| (rxGpio > MaxRxGPIO)
		|| (setupData == NULL)
	  )
	{
		return (UartInstance)NULL;
	}

	ctx = &HwInstances[UartInstanceIndex];

	ctx->txBuffer = txBuffer;
	ctx->rxBuffer = rxBuffer;

	SetupUartMux(UartInstanceIndex, txGpio, rxGpio);

	// Setup baud rate timer
	uint32_t systemClock = MAIN_OSC_RATE / (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_CFG_MASK);
	ctx->hw->cycles_per_bit = systemClock / setupData->targetBaudRate;

	// Setup control
	uint32_t controlReg = ESI_UART_ENABLE_MASK | ESI_UART_RX_IE_MASK;

	if(setupData->bitsPerByte == Bits_7)
		controlReg |= ESI_UART_7_DATA_BITS;
	else
		controlReg |= ESI_UART_8_DATA_BITS;

	if(setupData->parity == Parity_None)
		controlReg |= ESI_UART_PARITY_OFF;
	else if(setupData->parity == Parity_Even)
		controlReg |= ESI_UART_PARITY_EVEN;
	else if(setupData->parity == Parity_Odd)
		controlReg |= ESI_UART_PARITY_ODD;

	if(setupData->stopBits == StopBits_1)
		controlReg |= ESI_UART_1_STOP_BIT;
	else if(setupData->stopBits == StopBits_2)
		controlReg |= ESI_UART_2_STOP_BITS;

	ctx->hw->control = controlReg;

	ctx->initialized = true;

	return ctx;
}

void UartSendByte(UartInstance ctx, uint8_t data)
{
	if(ctx->txBuffer != NULL)
	{
		// If a buffer is available, let's use it.
		// Wait outside interrupt disable until space opens up
		while(rb_is_full(ctx->txBuffer));

		uint32_t intStatus = Platform_DisableInterrupts();
		// We shouldn't need to check rb_is_full again since
		// this is the only place we are adding data to this
		// ring buffer.
		rb_write(ctx->txBuffer, &data, 1);

		// Turn on the Transmit interrupt and let the ISR push data through
		ctx->hw->control |= ESI_UART_TX_IE_MASK;
		Platform_EnableInterrupts(intStatus);
	}
	else
	{
		// No buffer so manually feed the data into the TX FIFO
		while ( ( ctx->hw->status & ESI_UART_TX_FULL ) != 0 );
		ctx->hw->tx_data = data;
	}
}

// return whether or not the entire was sent, if not, nothing is sent
bool UartSendBufferNoBlock(UartInstance ctx, const uint8_t *data, size_t data_length)
{
    bool returnCode = false;

	uint32_t intStatus = Platform_DisableInterrupts();
	if(ctx->txBuffer != NULL)
	{
		// If a buffer is available, let's use it.
		if(rb_remain(ctx->txBuffer) >= data_length)
		{
	        rb_write(ctx->txBuffer, data, data_length);

	        // Turn on the Transmit interrupt and let the ISR push data through
	        ctx->hw->control |= ESI_UART_TX_IE_MASK;

	        returnCode = true;
		}
	}
	else
	{
		size_t space_in_fifo = 4 - ctx->hw->tx_count;
		if(data_length <= space_in_fifo)
		{
			for(unsigned ix = 0; ix < data_length; ix++) {
				ctx->hw->tx_data = data[ix];
			}
		    returnCode = true;
		}

	}
	Platform_EnableInterrupts(intStatus);
	return returnCode;
}

void UartCommonIsr(UartInstance ctx, size_t vectorNumber)
{
	if(!ctx->initialized)
	{
		esi_interrupt_acknowledge(vectorNumber);
		return;
	}

	bool rx_active = false;
	while( ( ctx->hw->status & ESI_UART_RX_EMPTY ) == 0 )
	{
		rx_active = true;
		uint8_t data = ctx->hw->rx_data;
		if(ctx->rxBuffer != NULL)
        {
        	rb_write(ctx->rxBuffer, &data, 1);
        }
	}

	if(ctx->txBuffer != NULL)
	{
		while((( ctx->hw->status & ESI_UART_TX_FULL ) == 0 ) && !rb_is_empty(ctx->txBuffer))
		{
			rb_read(ctx->txBuffer, (uint8_t*)&ctx->hw->tx_data, 1, true);
		}
	}

	// Turn off TX interrupts
	if ( ctx->hw->status & ESI_UART_TX_EMPTY)
	{
		ctx->hw->control &= ~ESI_UART_TX_IE_MASK;
	}

    // Clear errors
	ctx->hw->status = UART_STATUS_ERROR_BITS;

    esi_interrupt_acknowledge(vectorNumber);

    if (rx_active)
	{
		//If the rx fifo is Not Empty, call the interrupt until it is empty
	   	if( (ctx->hw->status & ESI_UART_RX_EMPTY) == 0 )
	   	{
	   		esi_interrupt_set_pending(1 << vectorNumber); // Manually re-evaluate this ISR
	   	}
	}
}

#if (SECURE_BL_MODE == 1)
	void __attribute__((interrupt)) __uart0_interrupt(void)
#else
	void __attribute__((interrupt)) Uart0Isr(void)
#endif
{
	UartCommonIsr(&HwInstances[0], VectorNumber_Vuart0);
}

#if (SECURE_BL_MODE == 1)
	void __attribute__((interrupt)) __uart1_interrupt(void)
#else
	void __attribute__((interrupt)) Uart1Isr(void)
#endif
{
	UartCommonIsr(&HwInstances[1], VectorNumber_Vuart1);
}
