#include "HidReports_CirqueAbs.h"
#include "string.h"
#include "Utils.h"

#define REPORT_LENGTH           53
#define MAX_REPORT_CONTACTS     5
#define BYTES_PER_CONTACT       5

static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    )
{

    Hid_Report_t                        *report = (Hid_Report_t*)outputBuffer;
    uint8_t                             i;
    Config_HidReports_CirqueAbs_RW_t    *configRW;
    CirqueAbsReport_Ctx_t               *ctx;
    (void)hidHwContext;

    if ((contactData == NULL) ||
        (outputBuffer == NULL) ||
        (bufferLength == NULL) ||
        (*bufferLength < REPORT_LENGTH))
    {
        return osErrorParameter;
    }

    if (hFormatterContext == NULL) return osErrorParameter;

    if (*hFormatterContext == NULL)
    {
#if 0
        ConfigDataHeader_t const    *config;
        config = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_HidReport_CirqueAbs, 0));
        if ((config == NULL) ||
            (config->rwData == NULL) ||
            (config->rwLength == 0))
        {
            return osErrorOS;
        }
        *hFormatterContext = osAllocMemory( sizeof( CirqueAbsReport_Ctx_t ) );
        if (*hFormatterContext == NULL) return osErrorNoMemory;

        // We can't just pass the config pointer as the hFormatterContext since the HID
        // code will call osFreeMemory on all non-NULL handles for the formatters it uses.
        ( ( CirqueAbsReport_Ctx_t* ) *hFormatterContext )->configRW = ( Config_HidReports_CirqueAbs_RW_t* ) config->rwData;
        ( ( CirqueAbsReport_Ctx_t* ) *hFormatterContext )->lastReportWasValid = false;
#else
        return osErrorParameter;
#endif
    }

    ctx = ( CirqueAbsReport_Ctx_t* ) *hFormatterContext;
    configRW = ctx->configRW;

    // Check if there are any valid contacts. If not, make sure we send one frame's
    // worth of data to state that, then don't send any more empty frames.
    if ( ( contactData->contactValidMask == 0 ) && ( contactData->buttons == 0 ) )
    {
        // No valid contacts
        if ( !ctx->lastReportWasValid )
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

    for (i = 0; i < MAX_REPORT_CONTACTS; ++i)
    {
        report->data[1 + (i * BYTES_PER_CONTACT)] = ((contactData->smallContactMask & (1u << i)) ? 0x08u : 0) |   //FPalm[i] Pen data
                                                    ((contactData->largeContactMask & (1u << i)) ? 0x80u : 0);    //FPalm[i] Palm data
        report->data[2 + (i * BYTES_PER_CONTACT)] = (uint8_t)(contactData->contacts[i].x & 0xFF);         //X lower byte
        report->data[3 + (i * BYTES_PER_CONTACT)] = (uint8_t)((contactData->contacts[i].x >> 8) & 0xFF);  //X upper byte
        report->data[4 + (i * BYTES_PER_CONTACT)] = (uint8_t)(contactData->contacts[i].y & 0xFF);         //Y lower byte
        report->data[5 + (i * BYTES_PER_CONTACT)] = (uint8_t)((contactData->contacts[i].y >> 8) & 0xFF);  //Y upper byte
    }
    report->data[0] = contactData->contactValidMask; //Valid contact mask

    report->data[26] = ( uint8_t ) contactData->buttons;   //Buttons

    if (configRW->enableAdvancedAbsData)
    {
        uint32_t FZAccum = 0;
        uint16_t FZScalar = (uint16_t)configRW->fzScalar;

        report->data[27] = 0;   //FTrack[0]
        report->data[28] = 0;   //FTrack[1]
        report->data[29] = 0;   //FTrack[2]
        report->data[30] = 0;   //FTrack[3]
        report->data[31] = 0;   //FTrack[4]

        for (i = 0; i < MAX_REPORT_CONTACTS; ++i)
        {
            FZAccum = 0;    //FZX[i];
            FZAccum *= FZScalar;
            FZAccum >>= 8;
            report->data[32 + i] = (uint8_t)FZAccum;

            FZAccum = 0;    //FZY[i];
            FZAccum *= FZScalar;
            FZAccum >>= 8;
            report->data[37 + i] = (uint8_t)FZAccum;
        }

        report->data[42] = 0;   //FPalmTime[0]
        report->data[43] = 0;   //FPalmTime[1]
        report->data[44] = 0;   //FPalmTime[2]
        report->data[45] = 0;   //FPalmTime[3]
        report->data[46] = 0;   //FPalmTime[4]

        report->data[47] = 0;   //kilroys

        report->data[48] = 0;   //timestamp lower byte
        report->data[49] = 0;   //timestamp upper byte
    }
    else
    {
        memset(&(report->data[27]), 0, (((size_t)report) + REPORT_LENGTH) - (size_t)(&(report->data[27])));
    }

#if (GEN_PEAK_IN_CIRQUE_ABS_REPORT == 1)
    LE_set_u16(&(report->data[27]), contactData->peakSensitivityX);
    LE_set_u16(&(report->data[29]), contactData->peakSensitivityY);
#endif

    *bufferLength = REPORT_LENGTH;

    return osOK; // Not fully implemented yet
}

const Hid_InputFormatter_t   HidReports_CirqueAbs = {
    .id = HID_Rep_ID_AbsoluteMode,
    .inputReportMode = Hid_InputReportMode_Advanced_Absolute,
    .Formatter = HidReport_FormatReport
};
