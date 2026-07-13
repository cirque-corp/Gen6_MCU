/*
 * HidHandler_SerialPassthrough.h
 *
 * Copyright (c) 2022 Cirque Corp. Restrictions apply.
 * See: www.cirque.com/sw-license
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef HID_HANDLER__SERIALPASSTHROUGH_H__
/** @cond GUARD_MACRO */
#define HID_HANDLER__SERIALPASSTHROUGH_H__    /**< Guard macro */
/** @endcond */



#include "Hid.h"
//#include "HidReports.h"

#define HID_SERIAL_PASSTHROUGH_REPORT_SIZE    (100)   /**< The data byte count in a FW update report */
#define SERIAL_PASSTHROUGH_TOTAL_REPORT_LENGTH (2 + 1 + HID_SERIAL_PASSTHROUGH_REPORT_SIZE) /**< Total HID report length. Length bytes, ReportID, Report data */

#define HID_REPORTS_SERIAL_PASSTHROUGH        \
		0x06, 0x01, 0xff,                   /*  USAGE_PAGE (Vendor Defined Page 1) */ \
		0x09, 0x02,                         /*  USAGE (Vendor Usage 0x02)          */ \
		0xa1, 0x01,                         /*  COLLECTION (Application)           */ \
		0x09, 0x00,                         /*      USAGE (Vendor Usage 0x00)      */ \
		0x85,  HID_Rep_ID_SerialPassthrough, /*   REPORT_ID (18)                   */ \
		0x15, 0x00,                         /*      LOGICAL_MINIMUM(0)             */ \
		0x26, 0xff, 0x00,                   /*      LOGICAL_MAXIMUM(255)           */ \
		0x75, 0x08,                         /*      REPORT_SIZE (8)                */ \
		0x96,                               /*      REPORT_COUNT (???)             */ \
				HID_SERIAL_PASSTHROUGH_REPORT_SIZE & 0xFF,                            \
				(HID_SERIAL_PASSTHROUGH_REPORT_SIZE >> 8) & 0xFF,                     \
		0xb1, 0x02,                         /*      FEATURE (Data,Var,Abs)         */ \
		0xc0                                /*  END_COLLECTION                     */


extern const HidHandler_IdHandlerPair_t HidHandler_SerialPassthrough;

typedef enum {
    APP_OK,
    APP_INVALID
} Hid_AppFunc_status_t;


typedef
	osStatus (*Hid_SerialPassthrough_PortConfig)(
#if (HAPTIC_UART == 1)
    uint16_t 	portNo,
	uint8_t     dataFormat[3],
	uint16_t 	baud,
	uint16_t    mode				// ex. STM32 FW update, we need to turn STM32 to BL mode to handle the later serial comm.
#endif
#if (HAPTIC_I2C == 1)
	void
#endif
    );

typedef
	osStatus (*Hid_SerialPassthrough_Read)(
    uint16_t    *pDataLength,
	uint8_t  	*pData,
	uint8_t     *status
    );

typedef
	osStatus (*Hid_SerialPassthrough_Write)(
    uint16_t    dataLength,
	uint8_t const *pData
    );

typedef
	osStatus (*Hid_SerialPassthrough_Finish)( );

typedef
    osStatus (*Hid_SerialPassthrough_SetupRead)(
            uint16_t readLength);

/** Serial_App_If_t*/
typedef struct {
    Hid_SerialPassthrough_PortConfig  	SerialPortConfig;       /**< Function pointer to app's SerialConfig  */
    Hid_SerialPassthrough_Read        	SerialPortRead;         /**< Function pointer to app's SerialRead */
    Hid_SerialPassthrough_Write        	SerialPortWrite;        /**< Function pointer to app's SerialWrite */
    Hid_SerialPassthrough_Finish		SerialPortFinish;       /**< Function pointer to app's SerialFinish */
    Hid_SerialPassthrough_SetupRead     SerialPortSetupRead;         /**< Function pointer to app's SerialRead */
} Serial_App_If_t;

extern bool Hid_Serial_Passthrough_Init(
        Hid_SerialPassthrough_PortConfig configure,
        Hid_SerialPassthrough_Read read,
        Hid_SerialPassthrough_Write write,
        Hid_SerialPassthrough_Finish finish,
        Hid_SerialPassthrough_SetupRead setupRead);

//extern osStatus passthrough_rd(uint16_t *pDataLength, uint8_t  	*pData);
//extern osStatus passthrough_wr(uint16_t dataLength, uint8_t const *pData);
//extern osStatus passthrough_conf(uint16_t 	portNo,uint8_t     dataFormat[3], uint16_t 	baud, uint16_t    mode);
//extern osStatus passthrough_fin();

#endif //HID_HANDLER__SERIALPASSTHROUGH_H__

#ifdef __cplusplus
}
#endif
