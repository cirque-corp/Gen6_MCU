/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CIRQUE_SERIAL_CLIENT_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_SERIAL_CLIENT_API_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

/** API flags */
typedef enum
{
    CRQ_SerialClient_OK = 0,
    CRQ_SerialClient_TxBusy = 1 << 0,
    CRQ_SerialClient_BusError = 1 << 1,
} CRQ_SerialClientFlags_t;

/** Sends a byte of data over the Serial Client bus
 *  @param data Data byte to send over Serial.
 *  @return Status of operation
 */
typedef CRQ_SerialClientFlags_t( *CRQ_SerialClientApi_SendByte ) ( uint8_t data );

/** Sends a packet of data over the Serial Client bus
 *  @param data Data byte to send over Serial.
 *  @param data_length Number of bytes to send
 *  @return Status of operation
 */
typedef CRQ_SerialClientFlags_t( *CRQ_SerialClientApi_SendBuffer ) ( uint8_t *data, size_t data_length );

/** Project-defined API function for code to send data over the Serial bus */
extern CRQ_SerialClientApi_SendByte Cirque_SerialClient_SendByte;

/** Project-defined API function for code to send data over the Serial bus */
extern CRQ_SerialClientApi_SendBuffer Cirque_SerialClient_SendBuffer;




/** Report from Serial HW that a byte has been received
 *  @param data Data byte that was received
 *  @param flags Bitmasked flags to communicate other Serial-related conditions
 */
typedef void( *CRQ_SerialClientApi_ByteReceived ) ( uint8_t data, CRQ_SerialClientFlags_t flags );

/** Report from Serial HW that a byte has finished sending
 *  @param flags Bitmasked flags to communicate other Serial-related conditions
 */
typedef void( *CRQ_SerialClientApi_ByteSent ) ( CRQ_SerialClientFlags_t flags );

/** Project-defined API function for the Serial HW to report a received byte */
extern CRQ_SerialClientApi_ByteReceived Cirque_SerialClient_ByteReceived;
/** Project-defined API function for the Serial HW to report completion of a sent byte */
extern CRQ_SerialClientApi_ByteSent Cirque_SerialClient_ByteSent;




/** Project-defined API function called by the Serial Client code to indicate to the system that a reset was requested */
void Cirque_SerialClient_ResetRequested( void );

#endif  //__CIRQUE_SERIAL_CLIENT_API_H__


#ifdef __cplusplus
}
#endif
