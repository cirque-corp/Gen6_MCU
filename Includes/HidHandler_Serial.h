/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_HANDLER__SERIAL_H__
/** @cond GUARD_MACRO */
#define __HID_HANDLER__SERIAL_H__    /**< Guard macro */
/** @endcond */

#include <stdbool.h>
#include <stddef.h>
#include "Hid.h"
#include "HidReports.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

/** The number of data bytes that can be sent or received in a single Serial report */
#ifndef HID_SERIAL_DATA_BYTES_PER_REPORT
#define HID_SERIAL_DATA_BYTES_PER_REPORT 60
#endif

/** The number of bytes in a single Serial report, including usable serial length */
#define HID_SERIAL_REPORT_LENGTH (1 + HID_SERIAL_DATA_BYTES_PER_REPORT)

/** The number of bytes in a HIDoverI2C Input report, including 2 bytes of length and ReportID */
#define HID_SERIAL_I2C_INPUT_REPORT_LENGTH  (HID_SERIAL_REPORT_LENGTH + 3)

/** The number of bytes in a HIDoverI2C Output report, it is the same format as the INPUT report */
#define HID_SERIAL_I2C_OUTPUT_REPORT_LENGTH  HID_SERIAL_I2C_INPUT_REPORT_LENGTH

/** Report descriptor for Serial input and output reports.
 */
#define HID_REPORTS_SERIAL        \
    0x06, 0x00, 0xff,                   /*  USAGE_PAGE (Vendor Defined Page 1) */ \
    0x09, 0x01,                         /*  USAGE (IO Device 0x01)             */ \
    0xa1, 0x01,                         /*  COLLECTION (Application)           */ \
	0x85, HID_Rep_ID_Serial,            /*      REPORT_ID                      */ \
	0x15, 0x00,                         /*      LOGICAL_MINIMUM(0)             */ \
	0x26, 0xff, 0x00,                   /*      LOGICAL_MAXIMUM(255)           */ \
    0x75, 0x08,                         /*      REPORT_SIZE (8)                */ \
    0x95,                               /*      REPORT_COUNT ()                */ \
    HID_SERIAL_REPORT_LENGTH,	        /*                                     */ \
    0x09, 0x01,                         /*  	USAGE (IO Device 0x01)         */ \
    0x81, 0x02,							/*      INPUT (Data,Var,Abs)           */ \
    0x09, 0x01,                         /*  	USAGE (IO Device 0x01)         */ \
    0x91, 0x02,                   		/*      OUTPUT (Data,Var,Abs)          */ \
    0xc0                                /*  END_COLLECTION                     */


/** Callback function type that will receive data as it is transmitted from the host */
typedef void( *HidSerial_ByteReceivedCallback_t ) ( uint8_t );


/** Initialization function for the Serial over HID system.
 *  @param rxDataCallback Function to be called when serial data comes in from the host
 *  @param hHID An initialized handle to a set of HID functions
 *  @param hidFuncs A pointer to the HID API to be used.
 *  @param pHidSerialOutputBuffer A pointer to the output buffer.
 *  @param HidSerialOutputBufferSize The output buffer size.
 *  @param pHidSerialInputBuffer A pointer to the input buffer.
 *  @param HidSerialInputBufferSize The input buffer size.
 *  @return osOK if successful. Otherwise, error.
 */
osStatus HidSerial_Init( HidSerial_ByteReceivedCallback_t rxDataCallback, CRQ_HID_t hHID, const CRQ_HidFunctions_t *hidFuncs,
						 uint8_t* pHidSerialOutputBuffer, uint32_t HidSerialOutputBufferSize,
						 uint8_t* pHidSerialInputBuffer, uint32_t HidSerialInputBufferSize);

#if (HID_SERIAL_RUNTIME_DISABLE == 1)
/** Disable the operation of the HID Serial code
 *  @note This can be used to dual-purpose the send/receive
 *  buffers
 *  @note The init routine defaults to being enabled
 *  @param disable True to disable HID Serial, False to enable it
 */
void HidSerial_EnableDisable(bool disable);
#endif

/** Send a buffer of data 
 *  @param buffer A pointer to an array of serial data to be sent to the host
 *  @param length The number of bytes to be sent in buffer
 *  @return osOK if successful, otherwise error
 */
osStatus HidSerial_SendData( uint8_t *buffer, size_t length );

/** Check if dataSize bytes can be sent 
 *  @return osOK if successful, otherwise error
 */
osStatus HidSerial_CanSendData( uint32_t dataSize );

/** Process sending data buffers 
 *  @return osOK if successful, otherwise error
 */
osStatus HidSerial_Process( void );

/** Check if send buffer is empty
 *  @return true if empty, false otherwise
 */
bool HidSerial_IsSendBufferEmpty( void );

/** Check if receive buffer is empty
 *  @return true if empty, false otherwise
 */
bool HidSerial_IsReceiveBufferEmpty( void );

/** HID output report handler for serial over HID */
extern const HidHandler_IdHandlerPair_t HidHandler_Serial_OutputReport;

#endif //__HID_HANDLER__SERIAL_H__


#ifdef __cplusplus
}
#endif
