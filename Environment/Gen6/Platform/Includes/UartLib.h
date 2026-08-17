#ifndef __UART_LIB_H__
#define __UART_LIB_H__

#include "GenericRingBuffer.h"

/** Opaque pointer to UART instance data */
typedef struct UartData *UartInstance;

typedef enum UartBitsPerByte_t
{
	Bits_8 = 0,
	Bits_7 = 1,
} UartBitsPerByte_t;

typedef enum UartStopBits_t
{
	StopBits_1 = 0,
	StopBits_2 = 1,
} UartStopBits_t;

typedef enum UartParity_t
{
	Parity_None = 0,
	Parity_Even = 1,
	Parity_Odd = 2,
} UartParity_t;

typedef struct UartSetup_t
{
	uint32_t targetBaudRate; /**< Bits per seconds target */
	UartBitsPerByte_t bitsPerByte; /**< 8 or 7 bits per byte */
	UartStopBits_t stopBits; /**< Stop bits */
	UartParity_t parity; /**< Parity setting */
} UartSetup_t;

/** Initialize a physical UART HW instance
 *  @param UartInstanceIndex A number, starting with 0, of the HW instance to be used
 *  @param txGpio The GPIO index number, starting with 0, that should be used as a UART TX line
 *  @param rxGpio The GPIO index number, starting with 0, that should be used as a UART RX line
 *  @param txBuffer A pointer to a fully initialized and allocated buffer for transmit data
 *  @param rxBuffer A pointer to a fully initialized and allocated buffer for receive data
 *  @return A NULL value of failure, a non-NULL value if successful
 */
UartInstance UartInit(
	size_t UartInstanceIndex,
	uint8_t txGpio, uint8_t rxGpio,
	RingBuffer *txBuffer,
	RingBuffer *rxBuffer,
	const UartSetup_t *setupData);


/** Send a byte over UART
 *  @param ctx A pointer to an initialized UART
 *  @param data The byte of data to send over the UART
 */
void UartSendByte(UartInstance ctx, uint8_t data);
void UartSendBuffer(UartInstance ctx, uint8_t *data, size_t length);

#endif //__UART_LIB_H__
