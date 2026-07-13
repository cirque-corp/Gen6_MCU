#include "HidReports_AlpsAbs.h"
#include "CRQ_ButtonApi.h"
#include "Config.h"
#include "string.h"
#include "Utils.h"

#define MAX_REPORT_CONTACTS     5
#define BYTES_PER_CONTACT       5   /**< 2 for X coordinate, 2 for Y, and 1 for Z value */
#define REPORT_LENGTH           (2 + 1 + 2 + (BYTES_PER_CONTACT * MAX_REPORT_CONTACTS))    /**< 2 bytes of length, 1 byte of reportId, 2 bytes for palm and finger count, 5 bytes per finger  */

/** This version of the AlpsABS report is designed to pack in the XY sensitivity
 *  and timestamp information needed for calculating linearity data. The tool on
 *  the other end will need to know how the data is packed, but as long as the
 *  tool reports XY coordinates, you should be able to get the data needed by post-
 *  processing the saved data file.
 */

typedef struct
{
    bool    lastReportWasValid;
} HidReport_Ctx_t;

static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    )
{
    HidReport_Ctx_t *ctx;
    Hid_Report_t      *report = (Hid_Report_t*)outputBuffer;
    uint8_t         i;
    (void)hidHwContext;

    if ((hFormatterContext == NULL) ||
        (contactData == NULL) ||
        (outputBuffer == NULL) ||
        (bufferLength == NULL) ||
        (*bufferLength < REPORT_LENGTH))
    {
        return osErrorParameter;
    }

    if (*hFormatterContext == NULL)
    {
        // Allocate space for ctx structure
        *hFormatterContext = osAllocMemory(sizeof(HidReport_Ctx_t));
        if (*hFormatterContext == NULL) return osErrorNoMemory;

        // Set initial data
        ((HidReport_Ctx_t*)(*hFormatterContext))->lastReportWasValid = false;
    }

    ctx = (HidReport_Ctx_t*)(*hFormatterContext);

    // Check if there are any valid contacts. If not, make sure we send one frame's
    // worth of data to state that, then don't send any more empty frames.
    if (contactData->contactValidMask == 0)
    {
        // No valid contacts
        if (!ctx->lastReportWasValid)
        {
            // Don't do another empty frame
            return HID_NO_REPORT_RETURN_VALUE;
        }
        ctx->lastReportWasValid = false;
    }
    else
    {
        ctx->lastReportWasValid = true;
    }

    report->length_LittleEndian = STORE_LITTLE_ENDIAN_16(REPORT_LENGTH);
    report->id = HID_Rep_ID_AbsoluteMode;

    report->data[0] = 0x3F & (uint8_t)((contactData->buttons << 1) | ((contactData->buttons & CRQ_ButtonX) ? 0x1 : 0));  //Palm / buton data
    report->data[1] = 0;    //Valid number of contacts / Noise Timer bits

    for (i = 0; i < MAX_REPORT_CONTACTS - 2; ++i)
    {
        if (contactData->contactValidMask & (1 << i))
        {
            ++(report->data[1]);
            report->data[2 + (i * BYTES_PER_CONTACT)] = (uint8_t)(contactData->contacts[i].x & 0xFF);           //X lower byte
            report->data[3 + (i * BYTES_PER_CONTACT)] = (uint8_t)((contactData->contacts[i].x >> 8) & 0xFF);    //X upper byte
            report->data[4 + (i * BYTES_PER_CONTACT)] = (uint8_t)(contactData->contacts[i].y & 0xFF);           //Y lower byte
            report->data[5 + (i * BYTES_PER_CONTACT)] = (uint8_t)((contactData->contacts[i].y >> 8) & 0xFF);    //Y upper byte
        }
        else
        {
            report->data[2 + (i * BYTES_PER_CONTACT)] = 0xFF;
            report->data[3 + (i * BYTES_PER_CONTACT)] = 0xFF;
            report->data[4 + (i * BYTES_PER_CONTACT)] = 0xFF;
            report->data[5 + (i * BYTES_PER_CONTACT)] = 0xFF;
        }
        report->data[6 + (i * BYTES_PER_CONTACT)] = (contactData->largeContactMask & (1u << i)) ? 0x80u : 0;
    }
    
    // Timestamp in place of 4th contact
    report->data[2 + (3 * BYTES_PER_CONTACT)] = (uint8_t)(contactData->timestampUs & 0xFF);
	report->data[3 + (3 * BYTES_PER_CONTACT)] = (uint8_t)((contactData->timestampUs >> 8) & 0xFF);
	report->data[4 + (3 * BYTES_PER_CONTACT)] = (uint8_t)((contactData->timestampUs >> 16) & 0xFF);
	report->data[5 + (3 * BYTES_PER_CONTACT)] = (uint8_t)((contactData->timestampUs >> 24) & 0xFF);
    report->data[6 + (3 * BYTES_PER_CONTACT)] = 0;

    // Peak sensitivity in place of 5th contact
    report->data[2 + (4 * BYTES_PER_CONTACT)] = (uint8_t)(contactData->peakSensitivityX & 0xFF);
    report->data[3 + (4 * BYTES_PER_CONTACT)] = (uint8_t)((contactData->peakSensitivityX >> 8) & 0xFF);
    report->data[4 + (4 * BYTES_PER_CONTACT)] = (uint8_t)(contactData->peakSensitivityY & 0xFF);
    report->data[5 + (4 * BYTES_PER_CONTACT)] = (uint8_t)((contactData->peakSensitivityY >> 8) & 0xFF);
    report->data[6 + (4 * BYTES_PER_CONTACT)] = 0;

    *bufferLength = REPORT_LENGTH;

    return osOK; // Not fully implemented yet
}

const Hid_InputFormatter_t   HidReports_AlpsAbsWithLinearityData = {
    .id = HID_Rep_ID_AbsoluteMode,
    .inputReportMode = Hid_InputReportMode_Advanced_Absolute,
    .Formatter = HidReport_FormatReport,
};
