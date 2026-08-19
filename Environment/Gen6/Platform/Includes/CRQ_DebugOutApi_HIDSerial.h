#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    CRQ_DebugOutApi_HIDSerial.h
 * @brief   This file contains the declaration of the Debug Out API for
 *			HID serial
 *
 * @date    2018-12-12
 * @copyright (C) 2018 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifndef __CRQ_DEBUG_OUT_API_HID_SERIAL_H__
/** @cond GUARD_MACRO */
#define __CRQ_DEBUG_OUT_API_HID_SERIAL_H__
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "CirqueApi.h"
#include "CRQ_DebugOutApi.h"

/**
 * @fn bool HIDSerial_Init( CRQ_DebugOut_ByteReceivedCallback_t callback );
 *
 * @brief HID serial initialize.
 *
 * @param callback The callback.
 *
 * @return True if it succeeds, false if it fails.
 */
bool HIDSerial_Init( CRQ_DebugOut_ByteReceivedCallback_t callback /*uint32_t BaudRate*/ );

/**
 * @fn void HIDSerial_Deinit(void);
 *
 * @brief Shutdown the serial HW.
 */
void HIDSerial_Deinit(void);

/**
 * @fn void HIDSerial_SendByte( uint8_t ByteToSend );
 *
 * @summary Send a byte of data out the serial port.
 *
 * @param ByteToSend A byte of transmit data.
 */
void HIDSerial_SendByte( uint8_t ByteToSend );

/**
 * @fn void HIDSerial_SendShort( uint16_t ShortToSend );
 *
 * @summary Send a uint16 value.
 *
 * @param ShortToSend The short to send.
 */
void HIDSerial_SendShort( uint16_t ShortToSend );

/**
 * @fn void HIDSerial_SendLong( uint32_t LongToSend );
 *
 * @summary Send a uint32 value.
 *
 * @param LongToSend The long to send.
 */
void HIDSerial_SendLong( uint32_t LongToSend );

/**
 * @fn void HIDSerial_SendByteBuffer( uint8_t* pBuffer, uint32_t NumBytes );
 *
 * @summary Send a byte buffer.
 *
 * @param [in,out] pBuffer  A pointer to the byte buffer.
 * @param 		   NumBytes Number of bytes to send.
 */
void HIDSerial_SendByteBuffer( uint8_t* pBuffer, uint32_t NumBytes );

/**
 * @fn void HIDSerial_SendString( int8_t* szString );
 *
 * @summary Send a string value.
 *
 * @param [in,out] szString A null-terminated string pointer.
 */
void HIDSerial_SendString( int8_t* szString ); 

/**
 * @fn void HIDSerial_SendSignedValueInAscii( int32_t Value, bool bZeroPad );
 *
 * @summary Send an integer value as an ASCII string.
 *
 * @param Value    Value to send as a string.
 * @param bZeroPad true to zero pad.
 */
void HIDSerial_SendSignedValueInAscii( int32_t Value, bool bZeroPad );

/**
 * @fn bool HIDSerial_CanSend( uint32_t dataSize );
 *
 * @brief determine if a given data size can be sent
 *
 * @param dataSize The data size.
 *
 * @return True if it can be sent, false otherwise.
 */
bool HIDSerial_CanSend( uint32_t dataSize );

/**
 * @fn void HIDSerial_RxCallback(uint8_t* buf, uint32_t length);
 *
 * @brief Callback, called when the HID serial receive.
 *
 * @param [in,out] buf    If non-null, the buffer.
 * @param 		   length The length.
 */
void HIDSerial_RxCallback(uint8_t* buf, uint32_t length);



extern const CRQ_DebugOutApi_t Cirque_DebugOutApi_HIDSerial_Functions;	/**< The HID serial debug out functions */

#endif //__CRQ_DEBUG_OUT_API_HID_SERIAL_H__


#ifdef __cplusplus
}
#endif
