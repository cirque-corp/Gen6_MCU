/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CIRQUE_DEBUG_OUT_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_DEBUG_OUT_API_H__ /**< Guard macro */
/** @endcond */

/** 
 *  @example CRQ_DebugOutApi_USARTSerial.c An example of the DebugOut API implemented using a
 *  hardware serial UART block. This is based on the STM32 register set.
 */

/** 
 *  @example CRQ_DebugOutApi_UsbSerial.c An example of the DebugOut API implemented using a
 *  hardware USB block running the USB CDC virtual COM port class. This is based on the STM32 register set.
 */

#include <stdint.h>
#include <stdbool.h>


/** Function prototype for byte received callback */
typedef void(*CRQ_DebugOut_ByteReceivedCallback_t) (uint8_t);




/** Initialize DebugOut hardware and register data received callback function
*/
typedef bool(*CRQ_DebugOut_Init)(CRQ_DebugOut_ByteReceivedCallback_t callback);

/** Register data received callback function
*/
typedef bool(*CRQ_DebugOut_RegisterCallback_t)(CRQ_DebugOut_ByteReceivedCallback_t callback);

/** Send a byte of data out
*  @param byteToSend A byte of transmit data
*/
typedef void(*CRQ_DebugOut_SendByte_t)(uint8_t byteToSend);

/** Send a uint16 value
*  @param ShortToSend The short to send. Sent in little-endian order.
*/
typedef void(*CRQ_DebugOut_SendShort_t)(uint16_t shortToSend);

/** Send a uint32 value
*  @param longToSend The long to send. Sent in little-endian order.
*/
typedef void(*CRQ_DebugOut_SendLong_t)(uint32_t longToSend);

/** Send a byte buffer
*  @param pBuffer A pointer to the byte buffer
*  @param numBytes Number of bytes to send
*/
typedef void(*CRQ_DebugOut_SendByteBuffer_t)(uint8_t* pBuffer, uint32_t numBytes);

/** Send a string value
*  @param szString A null-terminated string pointer
*/
typedef void(*CRQ_DebugOut_SendString_t)(int8_t* szString);

/** Send an integer value as an ASCII string
*  @param value Value to send as a string
*  @param bZeroPad true to zero pad
*/
typedef void(*CRQ_DebugOut_SendValueInAscii_t)(int32_t value, bool bZeroPad);

/** Flush the send queue (if there is one)
*/
typedef bool(*CRQ_DebugOut_CanSendData_t)(uint32_t dataSize);


/** Functions forming the DebugOut API set */
typedef struct
{
    CRQ_DebugOut_Init                   Init;                   /**< Init HW and register callback */
    CRQ_DebugOut_RegisterCallback_t     RegisterCallback;       /**< Register byte-received callback */
    CRQ_DebugOut_SendByte_t             SendByte;               /**< Send data */
    CRQ_DebugOut_SendShort_t            SendShort;              /**< Send data */
    CRQ_DebugOut_SendLong_t             SendLong;               /**< Send data */
    CRQ_DebugOut_SendByteBuffer_t       SendByteBuffer;         /**< Send data */
    CRQ_DebugOut_SendString_t           SendString;             /**< Send data */
    CRQ_DebugOut_SendValueInAscii_t     SendSignedValueInAscii; /**< Send data */
    CRQ_DebugOut_CanSendData_t	        CanSend; 				/**< Can send data */
    
} CRQ_DebugOutApi_t;


/** Project-defined API function set */
extern const CRQ_DebugOutApi_t* Cirque_DebugOutApiList[4];

#endif  //__CIRQUE_DEBUG_OUT_API_H__


#ifdef __cplusplus
}
#endif
