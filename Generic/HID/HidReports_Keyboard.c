#include "HidReports_Keyboard.h"
#include "Config_Plugin_LogicalScalar.h"
#include "Utils.h"
#include <string.h>


/**************************************************************
* HID keyboard key code definitions
*
**************************************************************/
// Special, reserved keypad signals
#define KP_NULL                     0x00  // Reserved for NULL keystroke
#define KP_CURSORING                0xff  // Reserved for cursoring
#define KP_CLEAR_KEYPAD             0xfe  // Reserved for keypad clear signal

// Actual HID key codes (see http://www.freebsddiary.org/APC/usb_hid_usages.php)
#define KP_NUM_LOCK                 0x53
#define KP_SLASH                    0x54
#define KP_ASTERISK                 0x55
#define KP_MINUS                    0x56
#define KP_SEVEN                    0x5f
#define KP_EIGHT                    0x60
#define KP_NINE                     0x61
#define KP_PLUS                     0x57
#define KP_FOUR                     0x5c
#define KP_FIVE                     0x5d
#define KP_SIX                      0x5e
#define KP_ONE                      0x59
#define KP_TWO                      0x5a
#define KP_THREE                    0x5b
#define KP_ENTER                    0x58
#define KP_ZERO                     0x62
#define KP_POINT                    0x63
#define KP_BACKSPACE                0x2a

// The following are "consumer device" codes (volume up/down, etc.)
// If the high-order bit is set, (0x80), the key will be sent as
// a consumer device packet.

#define KP_CONSUMER_MASK             0x80
#define KP_CONSUMER_REPEATABLE_MASK (0x60 | 0x80) // Continued touch repeatedly sends the key (eg. Volume UP/DOWN)
#define KP_NEXTTRACK                (0x01 | 0x80)
#define KP_PREVTRACK                (0x02 | 0x80)
#define KP_STOP                     (0x04 | 0x80)
#define KP_PLAYPAUSE                (0x08 | 0x80)
#define KP_MUTE                     (0x10 | 0x80)
#define KP_VOLUME_UP                (0x20 | 0x80)
#define KP_VOLUME_DOWN              (0x40 | 0x80)

#define REPORT_LENGTH   10    // 7 data + 2 length + 1 id


static uint8_t GetKeycodeFromCoordinates(uint16_t x, uint16_t y);


static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    )
{
    Hid_Report_t    *report = (Hid_Report_t*)outputBuffer;
    uint8_t         keycode = KP_NULL;
    bool            *lastContactValid;
    (void)hidHwContext;

    if ((hFormatterContext == NULL) ||
        (contactData == NULL) ||
        (outputBuffer == NULL) ||
        (bufferLength == NULL) ||
        (*bufferLength < REPORT_LENGTH))
    {
        return osErrorParameter;
    }

    // Treat the hFormatterContext value as a boolean
    lastContactValid = (bool*)hFormatterContext;

    if ((contactData->contactValidMask & 0x01) &&
        !(*lastContactValid))
    {
        // Touchdown
        keycode = GetKeycodeFromCoordinates(contactData->contacts[0].x, contactData->contacts[0].y);
        *lastContactValid = true;
    }
    else if (!(contactData->contactValidMask & 0x01) &&
        (*lastContactValid))
    {
        // Liftoff
        keycode = KP_NULL;
        *lastContactValid = false;
    }
    else
    {
        return HID_NO_REPORT_RETURN_VALUE;
    }

    report->length_LittleEndian = STORE_LITTLE_ENDIAN_16(REPORT_LENGTH);
    report->id = HID_Rep_ID_Keyboard;
    report->data[0] = 0;    // Modifier Key 1
    report->data[1] = 0;    // Modifier Key 2
    report->data[2] = keycode;
    report->data[3] = 0;
    report->data[4] = 0;
    report->data[5] = 0;
    report->data[6] = 0;

    *bufferLength = REPORT_LENGTH;

    return osOK;
}

const Hid_InputFormatter_t   HidReports_Keyboard = {
    .id = HID_Rep_ID_Keyboard,
    .inputReportMode = Hid_InputReportMode_Relative,
    .Formatter = HidReport_FormatReport
};


static uint8_t GetKeycodeFromCoordinates(uint16_t x, uint16_t y)
{
    uint16_t                            midLogicalX, midLogicalY;
    uint8_t                             keycode;
    ConfigDataHeader_t const            *config;
    Config_Plugin_LogicalScalar_RW_t    *logicalScalarConfigRW;

    config = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_LogicalScalar, 0));
    if ((config == NULL) ||
        (config->rwData == NULL) ||
        (config->rwLength == 0))
    {
        return KP_NULL;
    }

    logicalScalarConfigRW = (Config_Plugin_LogicalScalar_RW_t*)config->rwData;

    midLogicalX = (uint16_t)logicalScalarConfigRW->X.logicalMaximum >> 1;
    midLogicalY = (uint16_t)logicalScalarConfigRW->Y.logicalMaximum >> 1;

    if ((x < midLogicalX) &&
        (y < midLogicalY))
    {
        // 0,0 quadrant
        keycode = KP_SEVEN;
    }
    else if ((x >= midLogicalX) &&
        (y < midLogicalY))
    {
        // 1,0 quadrant
        keycode = KP_NINE;
    }
    else if ((x < midLogicalX) &&
        (y >= midLogicalY))
    {
        // 0,1 quadrant
        keycode = KP_ONE;
    }
    else
    {
        // 1,1 quadrant
        keycode = KP_THREE;
    }

    return keycode;
}
