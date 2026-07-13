
#include <stdint.h>

#include "QuickMeasView.h"
#include "CRQ_DebugOutApi_UART.h"

#include "PlatformFunctions.h"

#include "ProjectConfig.h"

#include "UartLib.h"

// Start of Configuration
#if (DEBUG_UART_CONFIG_ID == 2) // UART0, TX: ICIO8, RX: ICIO7
#define UART_INSTANCE 0
#define GPIO_RX (7)
#define GPIO_TX (8)

#elif (DEBUG_UART_CONFIG_ID == 3) // UART0, TX: ICIO2, RX: ICIO1
#define UART_INSTANCE 0
#define GPIO_RX (1)
#define GPIO_TX (2)

#elif (DEBUG_UART_CONFIG_ID == 4) // UART0, TX: ICIO4, RX: ICIO3
#define UART_INSTANCE 0
#define GPIO_RX (3)
#define GPIO_TX (4)

#elif (DEBUG_UART_CONFIG_ID == 5) // UART0, TX: ICIO1, RX: ICIO0
#define UART_INSTANCE 0
#define GPIO_RX (0)
#define GPIO_TX (1)

#elif (DEBUG_UART_CONFIG_ID == 6) // UART0, TX: ICIO9, RX: ICIO8
#define UART_INSTANCE 0
#define GPIO_RX (8)
#define GPIO_TX (9)

#elif (DEBUG_UART_CONFIG_ID == 7) // UART0, TX: ICIO10, RX: ICIO11
#define UART_INSTANCE 0
#define GPIO_RX (11)
#define GPIO_TX (9)

#elif (DEBUG_UART_CONFIG_ID == 0) // Disabled

#else
#error No config set for serial UART!
#endif // DEBUG_UARTx_CFG_TX_RX_*

#define GPIO_MASK_RX (1 << GPIO_RX)
#define GPIO_MASK_TX (1 << GPIO_TX)
// End of Configuration

#if (DEBUG_UART_CONFIG_ID == 0) // Disabled
static bool RegisterCallback(CRQ_DebugOut_ByteReceivedCallback_t callback) { return true; }
static bool Serial_UART_Init( CRQ_DebugOut_ByteReceivedCallback_t callback /*uint32_t BaudRate*/ ) { return true; }
static void Serial_SendByte( uint8_t ByteToSend ) {}
static void Serial_SendShort( uint16_t ShortToSend ) {}
static void Serial_SendLong( uint32_t LongToSend ) {}
static void Serial_SendByteBuffer( uint8_t* pBuffer, uint32_t NumBytes ) {}
static void Serial_SendString( int8_t* szString ) {}
static void Serial_SendSignedValueInAscii( int32_t Value, bool bZeroPad ) {}
bool Serial_CanSend( uint32_t dataSize ) { return false; }
#else

static const UartSetup_t UartSetup = {
	.targetBaudRate = 921600,
	.bitsPerByte = Bits_8,
	.stopBits = StopBits_1,
	.parity = Parity_None,
};

static CRQ_DebugOut_ByteReceivedCallback_t ByteReceivedCallback;
static UartInstance UartCtx = NULL;
static RingBuffer ReceiveBuffer;
static uint8_t RX_buf[10];


void Cirque_DebugOutApi_UART_ProcessRxData()
{
	while(!rb_is_empty(&ReceiveBuffer))
	{
		uint8_t data;
		uint32_t intStatus = Platform_DisableInterrupts();
		rb_read(&ReceiveBuffer, &data, sizeof(data), true);
		Platform_EnableInterrupts(intStatus);

		if(ByteReceivedCallback != NULL)
		{
			ByteReceivedCallback(data);
		}
	}
}

static bool RegisterCallback(CRQ_DebugOut_ByteReceivedCallback_t callback)
{
    ByteReceivedCallback = callback;
    return true;
}

/** Initialize the Serial hardware for debug interface
 */
static bool Serial_UART_Init( CRQ_DebugOut_ByteReceivedCallback_t callback /*uint32_t BaudRate*/ )
{
	RegisterCallback(callback);

    rb_init(&ReceiveBuffer, RX_buf, sizeof(RX_buf));
    
	UartCtx = UartInit( UART_INSTANCE, GPIO_TX, GPIO_RX,
		NULL,			// Transmit will be not be buffered, but immediately block
		&ReceiveBuffer,
		&UartSetup);
    
    return (UartCtx != NULL) ? true : false;
}

/** Send a byte of data out the serial port
 *  @param byteToSend A byte of transmit data
 */
static void Serial_SendByte( uint8_t ByteToSend )
{
	UartSendByte(UartCtx, ByteToSend);
}

/** Send a uint16 value
 *  @param ShortToSend The short to send.
 */
static void Serial_SendShort( uint16_t ShortToSend )
{
    Serial_SendByte( (uint8_t)(ShortToSend) );
    Serial_SendByte( (uint8_t)(ShortToSend >> 8) );
}

/** Send a uint32 value
 *  @param longToSend The long to send.
 */
static void Serial_SendLong( uint32_t LongToSend )
{
    Serial_SendByte( (uint8_t)(LongToSend) );
    Serial_SendByte( (uint8_t)(LongToSend >> 8) );
    Serial_SendByte( (uint8_t)(LongToSend >> 16) );
    Serial_SendByte( (uint8_t)(LongToSend >> 24) );
}

/** Send a byte buffer
 *  @param pBuffer A pointer to the byte buffer
 *  @param numBytes Number of bytes to send
 */
static void Serial_SendByteBuffer( uint8_t* pBuffer, uint32_t NumBytes )
{
	uint32_t temp32;

	for( temp32 = 0; temp32 < NumBytes; temp32++ )
	{
		Serial_SendByte( *(pBuffer + temp32) );
	}
}
        
/** Send a string value
 *  @param szString A null-terminated string pointer
 */
static void Serial_SendString( int8_t* szString ) 
{
    while (*szString != 0) {
        Serial_SendByte((uint8_t)*szString);
        szString++;
    }      
}

/** Send an integer value as an ASCII string
 *  @param value Value to send as a string
 *  @param bZeroPad true to zero pad
 */
static void Serial_SendSignedValueInAscii( int32_t Value, bool bZeroPad )
{
    uint8_t outputArray[12];
    uint8_t validChars;

    validChars = SignedValueToAsciiString(Value, bZeroPad, outputArray);
    validChars -= 1; // Remove null-termination

    Serial_SendByteBuffer(outputArray, validChars);
}

/** Determine if a given data size can be sent
 *  @param dataSize size of data to check
 */
bool Serial_CanSend( uint32_t dataSize )
{
	return true;
}
#endif

const CRQ_DebugOutApi_t Cirque_DebugOutApi_UART_Functions =
{
    .Init = Serial_UART_Init,
    .RegisterCallback = RegisterCallback,
    .SendByte = Serial_SendByte,
    .SendShort = Serial_SendShort,
    .SendLong = Serial_SendLong,
    .SendByteBuffer = Serial_SendByteBuffer,
    .SendString = Serial_SendString,
    .SendSignedValueInAscii = Serial_SendSignedValueInAscii,
    .CanSend = Serial_CanSend,
};
