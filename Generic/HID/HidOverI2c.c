#include "HidOverI2c.h"
#include "I2cLib.h"
#include "HidI2cStandard.h"
#include "Config_SysInfo.h"
#include "Config.h"
#include <string.h>
#include "CRQ_HostDataReadyApi.h"
#include "GenericRingBuffer.h"
#include "PlatformFunctions.h"

#if (GUISEPIPE == 1)
#include "GuisePipe.h"
#endif

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#ifndef HID_I2C__REPORT_MAIL_QUEUE_SIZE
#define HID_I2C__REPORT_MAIL_QUEUE_SIZE 10 // Enough for all 5 contacts to be reported twice (assuming 1 contact per packet)
#endif

// default HID over I2C send buffer size, override in ProjectConfig.h if desired
#ifndef HIDOVERI2C_SEND_BUFFER_SIZE
#define HIDOVERI2C_SEND_BUFFER_SIZE (128)
#endif

// Receive Buffer
static uint8_t I2C_ReceiveBuffer[I2C_RX_BUFFER_SIZE];

typedef union
{
    struct
    {
        uint16_t reportId:4;
        uint16_t reportType:2;
        uint16_t :2;
        uint16_t opcode:4;
        uint16_t :4;

   } cmd;

    uint16_t u16;
} HidI2c_CommandRegister;

typedef struct {
    uint16_t        length;
    uint16_t        sentLength;
    CRQ_HidData_t   hidData;    /**< This structure allows for flexibility for sending data (read-only) */
} HidI2c_Buffer_t;

typedef struct {
    CRQ_HID_t               hHID;
    Hid_RequestHandler_t    requestCallback;
    I2cHandle               hI2c;
    HidI2cDescriptor_t      descriptor;
    uint16_t                hidDescAddress;
    bool                    i2cReadInProgress;
    bool                    suppressResetResponse;
    HidI2c_Buffer_t         *activeBuffer;
    HidI2c_Buffer_t         commandResponse;
    osMailQId               reportMailQ;
    RingBuffer              sendBufferRing;
    uint8_t                 sendBuffer[HIDOVERI2C_SEND_BUFFER_SIZE];
} HidI2c_Ctx_t;


static HidI2c_Ctx_t DefaultHidI2c_Ctx;

osMailQStaticAlloc( DefaultHidOverI2cMailQ, HID_I2C__REPORT_MAIL_QUEUE_SIZE, sizeof( HidI2c_Buffer_t ) )

static osStatus I2cMasterWriteCallback (
    CRQ_HidHw_t handle,
    uint8_t     *data,      /**< Pointer to data received from the I2C Master */
    uint16_t    length
    );

static osStatus I2cMasterReadCallback (
    CRQ_HidHw_t handle,
    const uint8_t **data,      /**< Pointer to data to be sent to the I2C Master */
    uint16_t    *length,
    bool        *isThereMore
    );

static osStatus I2cMasterReadCompleteCallback (
    CRQ_HidHw_t handle,
    uint16_t    bytesSuccessfullyTransmitted    /**< Number of bytes that were transmitted and ACK'd by the master */
    );

static Cirque_Status_t HidOverI2c_Clear(
    CRQ_HidHw_t handle
    );

static void HidOverI2c_Reset(
    CRQ_HidHw_t handle
    );


static CRQ_HidHw_t HidOverI2c_Init(
    Hid_HwInit_t    *hidHwInit
    )
{
    HidI2c_Ctx_t    *ctx = NULL;
    osMailQDef_t    mailDef = {
        .queue_sz = HID_I2C__REPORT_MAIL_QUEUE_SIZE,
        .item_sz = sizeof(HidI2c_Buffer_t),
    };
    ConfigDataHeader_t const    *config;

    I2c_InitData_t   i2cInitData = {
        .i2cHwInstance = hidHwInit->HidInitInfo->hwId,
        .callbackParam = NULL,
        .WriteCallback = I2cMasterWriteCallback,
        .ReadCallback = I2cMasterReadCallback,
        .ReadDoneCallback = I2cMasterReadCompleteCallback,
    };

    // Check input parameters
    if ((hidHwInit == NULL) ||
        (hidHwInit->HidRequestHandler == NULL) ||
        (hidHwInit->HidInitInfo->vendorId == 0) ||
        (hidHwInit->HidInitInfo->reportDescriptorLength == 0) ||
        (hidHwInit->HidInitInfo->maxResponseLength == 0)
        )
    {
        return (CRQ_HidHw_t)NULL;
    }

    // Init the Host DR
    Cirque_HostDataReadyApi->Init();
    
    config = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_SysInfo, 0));
    if (config == NULL)
    {
        return (CRQ_HidHw_t)NULL;
    }
    i2cInitData.i2cAddress = (uint16_t)GetI2cSettings().I2C_address;

    // Use default, statically allocated ctx structure
    ctx = &DefaultHidI2c_Ctx;
    memset(ctx, 0, sizeof(*ctx));

    rb_init(&ctx->sendBufferRing, ctx->sendBuffer, sizeof(ctx->sendBuffer));

    // Populate ctx structure
    ctx->hHID = hidHwInit->hHID;

    ctx->requestCallback = hidHwInit->HidRequestHandler;

    ctx->descriptor.wHIDDescLength = STORE_LITTLE_ENDIAN_16(sizeof(ctx->descriptor));
    ctx->descriptor.bcdVersion = STORE_LITTLE_ENDIAN_16(0x0100);
    ctx->descriptor.wReportDescLength = STORE_LITTLE_ENDIAN_16(hidHwInit->HidInitInfo->reportDescriptorLength);
    ctx->descriptor.wReportDescRegister = STORE_LITTLE_ENDIAN_16(HID_ADDR_REPORT_DESCRIPTOR_REGISTER);
    ctx->descriptor.wInputRegister = STORE_LITTLE_ENDIAN_16(HID_ADDR_INPUT_REGISTER);
    ctx->descriptor.wMaxInputLength = STORE_LITTLE_ENDIAN_16(hidHwInit->HidInitInfo->maxInputReportLength);
    ctx->descriptor.wOutputRegister = STORE_LITTLE_ENDIAN_16(HID_ADDR_OUTPUT_REGISTER);
    ctx->descriptor.wMaxOutputLength = STORE_LITTLE_ENDIAN_16(hidHwInit->HidInitInfo->maxOutputReportLength);
    ctx->descriptor.wCommandRegister = STORE_LITTLE_ENDIAN_16(HID_ADDR_COMMAND_REGISTER);
    ctx->descriptor.wDataRegister = STORE_LITTLE_ENDIAN_16(HID_ADDR_DATA_REGISTER);
    ctx->descriptor.wVendorID = STORE_LITTLE_ENDIAN_16(hidHwInit->HidInitInfo->vendorId);
    ctx->descriptor.wProductID = STORE_LITTLE_ENDIAN_16(hidHwInit->HidInitInfo->productId);
    ctx->descriptor.wVersionID = STORE_LITTLE_ENDIAN_16(hidHwInit->HidInitInfo->revisionId);
    memset(ctx->descriptor.RESERVED, 0, sizeof(ctx->descriptor.RESERVED));

    ctx->hidDescAddress = GetI2cSettings().HID_desc_address;

    ctx->suppressResetResponse = hidHwInit->HidInitInfo->suppressResetResponse;

    // Initialize Report Queue
    ctx->activeBuffer = NULL;
    /*ctx->reportMailQ = osMailCreate( &mailDef, osThreadGetId() );*/
    ctx->reportMailQ = osMailInit(&mailDef, osThreadGetId(), DefaultHidOverI2cMailQ, sizeof(DefaultHidOverI2cMailQ),
        osMailQ_GetPool(DefaultHidOverI2cMailQ), sizeof(osMailQ_GetPool(DefaultHidOverI2cMailQ)),
        osMailQ_GetMessage(DefaultHidOverI2cMailQ), sizeof(osMailQ_GetMessage(DefaultHidOverI2cMailQ)) );
    if (ctx->reportMailQ == NULL) goto ErrorExit;

    // Initialize I2C HW
    i2cInitData.callbackParam = (void*)ctx;
    i2cInitData.bufferSize = sizeof( I2C_ReceiveBuffer );
    i2cInitData.receiveBuffer = I2C_ReceiveBuffer;
    ctx->hI2c = I2c_Init(&i2cInitData);
    if (ctx->hI2c == NULL) goto ErrorExit;
    
    // Send reset response to host
    HidOverI2c_Reset((CRQ_HidHw_t)ctx);


    return (CRQ_HidHw_t)ctx;

ErrorExit:

    if (ctx != NULL)
    {
#if (NO_HID_DELETE == 0)
        if (ctx->hI2c != NULL) I2c_Delete(ctx->hI2c);
#endif
    }
    return (CRQ_HidHw_t)NULL;
}

#if (NO_HID_DELETE == 0)
static void HidOverI2c_Delete(
    CRQ_HidHw_t handle
    )
{
    HidI2c_Ctx_t    *ctx = (HidI2c_Ctx_t *)handle;

    if (ctx != NULL)
    {
        if (ctx->hI2c != NULL) I2c_Delete(ctx->hI2c);
    }
}
#endif //NO_HID_DELETE

static osStatus SetMasterInData(
    HidI2c_Ctx_t    *ctx,
    CRQ_HidData_t   *hidData,
    bool            isInputReport
    )
{
    HidI2c_Buffer_t *report;


    if (isInputReport)
    {
        report = (HidI2c_Buffer_t *)osMailAlloc(ctx->reportMailQ, 0);

        // If the queue is full, Don't do anything
        if (report != NULL)
        {
            uint32_t interruptStatus = Platform_DisableInterrupts();

            if (rb_remain(&ctx->sendBufferRing) >= hidData->lengths[0])
            {
                rb_write(&ctx->sendBufferRing, hidData->data[0], hidData->lengths[0]);

                report->hidData.data[0] = NULL;
                report->length = hidData->lengths[0];
                report->sentLength = 0;
                osMailPut(ctx->reportMailQ, report);

                // Assert DR if not in the middle of an I2C read transaction
                if (!ctx->i2cReadInProgress)
                {
#if (HOST_DR_USE_DELAY == 1)
                    Cirque_HostDataReadyApi->DelaySetClear(true);
#else
                    Cirque_HostDataReadyApi->Set();
#endif
                }
            }
            else
            {
                // No space in ring buffer, so return report to the MailQ pool
                osMailFree(ctx->reportMailQ, report);
                report = NULL;
            }

            Platform_EnableInterrupts(interruptStatus);
        }
    }
    else
    {
        // If there is an activeBuffer containing input report data, push it back to the queue so this command response takes precedence
        if ((ctx->activeBuffer != NULL) && (ctx->activeBuffer != &ctx->commandResponse))
        {
            osMailPutFront(ctx->reportMailQ, ctx->activeBuffer);
            ctx->activeBuffer = NULL;
        }

        report = &ctx->commandResponse;

        // Command Response
        // Always use the passed-in buffer for command responses. Don't truncate and copy.
        report->hidData = *hidData;
        switch (hidData->validCount)
        {
        case 1:
            report->length = hidData->lengths[0];
            break;
        case 2:
            report->length = hidData->lengths[0] + hidData->lengths[1];
            break;
        case 3:
            report->length = (uint16_t)(hidData->lengths[0] + hidData->lengths[1] + hidData->lengths[2]);
            break;
        default:
            report->length = 0;
            break;
        }
        report->sentLength = 0;

        ctx->activeBuffer = report;
    }

    if (report == NULL)
    {
        return osErrorNoMemory;
    }
    else
    {
        return osOK;
    }

}

static void HidOverI2c_Reset(
    CRQ_HidHw_t handle
    )
{
    HidI2c_Ctx_t    *ctx = (HidI2c_Ctx_t *)handle;

    if (ctx != NULL)
    {
        uint32_t interruptStatus = Platform_DisableInterrupts();
        
        HidOverI2c_Clear( handle );

        if (!ctx->suppressResetResponse)
        {
        	uint8_t ResetResponse[] = { 0, 0 };

            // Send ResetResponse packet, according to the HID over I2C spec
            CRQ_HidData_t hidData = { .validCount = 1, .data = { ResetResponse }, .lengths = { sizeof(ResetResponse) } };
            SetMasterInData(ctx, &hidData, true);
        }

        Platform_EnableInterrupts(interruptStatus);
    }
}

static Cirque_Status_t HidOverI2c_PendReport(
    CRQ_HidHw_t handle,
    uint16_t    size,
    uint8_t     *data
    )
{
#if (GUISEPIPE == 1)
	Config_GuisePipe_RO_t* pConfigGuisePipe = (Config_GuisePipe_RO_t*)Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_GuisePipe, 0));
	GuisePipeInfo_t guisePipeInfo = {
		.pConfigRO = &pConfigGuisePipe->config,
		.pConfigRW = (GuisePipeConfigRW_t*)pConfigGuisePipe->configDataHeader.rwData,
	};

	uint8_t buf[GUISEPIPE_PACKET_SIZE] = {0};
	if(GuisePipe_Process(&guisePipeInfo, data, size, buf))
	{
		CRQ_HidData_t hidData = { .validCount = 1, .data = { buf }, .lengths = { sizeof(buf) } };
		return (Cirque_Status_t)SetMasterInData((HidI2c_Ctx_t*)handle, &hidData, true);
	}
#endif // GUISEPIPE

    CRQ_HidData_t hidData = { .validCount = 1, .data = { data }, .lengths = { size } };
    return (Cirque_Status_t)SetMasterInData((HidI2c_Ctx_t*)handle, &hidData, true);
}

static Cirque_Status_t HidOverI2c_GetBuffer(
    CRQ_HidHw_t handle,
    uint8_t     **buffer,
    uint16_t    *bufferSize
    )
{
    HidI2c_Ctx_t    *ctx = (HidI2c_Ctx_t *)handle;

    if ((ctx == NULL) ||
        (buffer == NULL) ||
        (bufferSize == NULL))
    {
        return Cirque_ErrorParameter;
    }

    return (Cirque_Status_t)I2c_GetBuffer(ctx->hI2c, buffer, bufferSize);
}

static Cirque_Status_t HidOverI2c_Clear(
    CRQ_HidHw_t handle
    )
{
    HidI2c_Ctx_t    *ctx = ( HidI2c_Ctx_t * ) handle;

    if ( ctx != NULL )
    {
        size_t i;
        uint32_t interruptStatus = Platform_DisableInterrupts();

        // Clear active buffer if being used
        // And it isn't a command response
        // And it hasn't started being sent yet
        if ( ( ctx->activeBuffer != NULL )
        		&& ( ctx->activeBuffer != &ctx->commandResponse )
				&& (ctx->activeBuffer->sentLength == 0) )
        {
            rb_read_commit( &ctx->sendBufferRing, ctx->activeBuffer->length );

            osMailFree( ctx->reportMailQ, ctx->activeBuffer );

            ctx->activeBuffer = NULL;
        }

        // Clear all pending packets
        for ( i = 0; i < HID_I2C__REPORT_MAIL_QUEUE_SIZE; ++i )
        {
            osEvent QueueEntry = osMailGet( ctx->reportMailQ, 0 );

            if ( QueueEntry.status == osOK )
            {
                HidI2c_Buffer_t *report = ( HidI2c_Buffer_t* ) QueueEntry.value.p;

                rb_read_commit( &ctx->sendBufferRing, report->length );

                osMailFree( ctx->reportMailQ, report );
            }
            else
            {
                break;
            }
        }

        // De-assert data Ready line
#if (HOST_DR_USE_DELAY == 1)
        Cirque_HostDataReadyApi->DelaySetClear(false);
#else
        Cirque_HostDataReadyApi->Clear();
#endif

        Platform_EnableInterrupts(interruptStatus);
    }
    
    return Cirque_OK;
}

static size_t HidOverI2c_GetPendSize(
    CRQ_HidHw_t handle
    )
{
    HidI2c_Ctx_t    *ctx = ( HidI2c_Ctx_t * ) handle;

    return rb_remain( &ctx->sendBufferRing );
}

const CRQ_HidHwFunctions_t Cirque_HidHw_I2c =
{
    .Init = HidOverI2c_Init,
#if (NO_HID_DELETE == 0)
    .Delete = HidOverI2c_Delete,
#endif
    .Reset = HidOverI2c_Reset,
    .PendData = HidOverI2c_PendReport,
    .GetBuffer = HidOverI2c_GetBuffer,
    .Clear = HidOverI2c_Clear,
    .GetPendSize = HidOverI2c_GetPendSize,
};

static osStatus I2cMasterWriteCallback(
    CRQ_HidHw_t handle,
    uint8_t     *data,      /**< Pointer to data received from the I2C Master */
    uint16_t    length
    )
{
    HidI2c_Ctx_t            *ctx = (HidI2c_Ctx_t *)handle;
    uint8_t const           *ptr = data;
    uint16_t                remainingBytes = length;
    uint16_t                addr;
    uint16_t                size = 0;
    osStatus                status;
    HidI2c_CommandRegister  cr;
    uint8_t                 reportId;

    // Due to limitations with the I2C hardware layer, this callback function must be
    // able to handle calls after every received byte during an I2C write transaction.
    // So, we need to check the data to make sure everything is present
    if (remainingBytes < 2) return osErrorParameter;

    ptr = LE_get_u16(ptr, &addr);
    remainingBytes -= (uint16_t)sizeof(addr);

    switch (addr)
    {
    case HID_ADDR_OUTPUT_REGISTER:
        if ( remainingBytes < 2 )    return osErrorParameter;
        LE_get_u16( ptr, &size );

        if ( remainingBytes < size ) return osErrorParameter;
        break;

    case HID_ADDR_COMMAND_REGISTER:
        if (remainingBytes < 2)    return osErrorParameter;

        // the next two bytes are the command register value
        ptr = LE_get_u16(ptr, &cr.u16);
        remainingBytes -= (uint16_t)sizeof(cr.u16);
        
        // After the Command Register (2 bytes) and the HID_ADDR_COMMAND_REGISTER (2 bytes),
        // we have HID_ADDR_DATA_REGISTER (2 bytes), length field (2 bytes), and report data

        // If reportId is 0xF, the spec says that the next byte contains the reportId
        // using all 8 available bits.
        if (cr.cmd.reportId == 0xF)
        {
            if (remainingBytes < 1)
                return osErrorParameter;

            ptr = LE_get_u8(ptr, &reportId);
            remainingBytes -= (uint16_t)sizeof(reportId);
        }
        else
        {
            reportId = (uint8_t)cr.cmd.reportId;
        }
        
        // In order to accomodate Flare's lack of a stop condition interrupt and needing
        // to go byte-by-byte, we will assume that at least the HID_ADDR_DATA_REGISTER
        // bytes will be sent after a command and that the command cannot exist alone.
        // Unless the command is one that does not use the HID_ADDR_DATA_REGISTER
        if ((remainingBytes == 0) &&
            ((cr.cmd.opcode == HID_Req_Reset) || (cr.cmd.opcode == HID_Req_SetPower))
            )
        {
            break;                      // continue with processing
        }

#if (HID_TP_DISABLE_FEATURE == 1)
        if ((cr.cmd.opcode == HID_Req_VendorDefined))
        {
            break;
        }
#endif

        if (remainingBytes < 2)    return osErrorParameter;    // more data at this point must be the DATA register.

        if (HID_ADDR_DATA_REGISTER == ((ptr[1] << 8) | ptr[0]))
        {
            ptr += sizeof(uint16_t);        // Skip HID_ADDR_DATA_REGISTER
            remainingBytes -= (uint16_t)sizeof(uint16_t);
            // Fall through to the DATA register case as it can follow certain COMMAND register opcodes.
        }
        else
        {
            break;
        }


    case HID_ADDR_DATA_REGISTER:
        if ((cr.cmd.opcode == HID_Req_SetReport) ||
            (cr.cmd.opcode == HID_Req_SetIdle) ||
            (cr.cmd.opcode == HID_Req_SetProtocol))
        {
            if (remainingBytes < sizeof(size)) return osErrorParameter;   // data length field
            LE_get_u16(ptr, &size); // Don't forward the pointer. We want to pass along all data in DATA_REGISTER, including size

            // Check to make sure all data is received before continuing
            if (remainingBytes < size) return osErrorParameter;
        }

        break;  // continue with processing

    default:
        break;  // continue with processing
    }





    if (addr == ctx->hidDescAddress)
    {
        CRQ_HidData_t hidData = { .validCount = 1, .data = { (uint8_t*)(&ctx->descriptor) }, .lengths = { sizeof(ctx->descriptor) } };
        SetMasterInData(ctx, &hidData, false);
    }
    else
    {
        CRQ_HidData_t hidData = { 0 };

        switch (addr)
        {
            /*
            case HID_ADDR_DESCRIPTOR:
            HID_out = HID_reports_get_descriptor();
            HID_output_is_cmd_response = true;
            break;
            */
        case HID_ADDR_REPORT_DESCRIPTOR_REGISTER:
            status = ctx->requestCallback(ctx->hHID, HID_Req_VendorDefined, HID_Rep_Feature, HID_Rep_ID_ReportDescriptor, &hidData);
            if ((status == osOK) && (hidData.validCount > 0) && (hidData.lengths[0] != 0))
            {
                SetMasterInData(ctx, &hidData, false);
            }
            break;

        case HID_ADDR_INPUT_REGISTER:
            // re-seed input report
            // data should already be available. No need to re-seed
            //if (ctx->IsBufferInputReport && (gI2cI2cHidInfo->BytesReady != 0))
            //    SetMasterInData(ctx, ctx->BytesReady, ctx->buffer, true);
            break;

        case HID_ADDR_OUTPUT_REGISTER:
            // process the output report
            reportId = ptr[2];
            hidData.validCount = 1;
            hidData.lengths[0] = size;
            hidData.data[0] = ( uint8_t * ) ptr;
            status = ctx->requestCallback( ctx->hHID, HID_Req_SetReport, HID_Rep_Output, reportId, &hidData );
            break;

        case HID_ADDR_COMMAND_REGISTER:
            // process the command
            hidData.validCount = 1;
            hidData.lengths[0] = size;
            hidData.data[0] = (uint8_t *)ptr;
            status = ctx->requestCallback(ctx->hHID, (Hid_RequestType_t)cr.cmd.opcode, (Hid_ReportType_t)cr.cmd.reportType, reportId, &hidData);
            if ((status == osOK) && (hidData.validCount > 0) && (hidData.lengths[0] != 0))
            {
                SetMasterInData(ctx, &hidData, false);
            }
            break;
/*
        case HID_ADDR_DATA_REGISTER:
            //ptr = HID_get_u16(ptr, &HID_data_register);
            break;
*/

#if (HID_I2C__EXT_READ_WRITE == 1)
        case HID_ADDR_EXT_WRITE_REGISTER:
        {
            /*
            To implement the Extended write action, we'll be creating an
            HID_Rep_ID_Ext_Access_Legacy feature report and passing it up
            to the HID layer.
            To accomplish this, we need to modify the checksum value to not
            include the HID_ADDR_EXT_WRITE_REGISTER value in the checksum
            before passing on the data.
            */
            uint8_t *checksum;

            // Make sure we have all the data we need
            if ((remainingBytes < 6) ||                            // At least the address and length fields
                (remainingBytes < ((ptr[5] << 8) | ptr[4]) + 7))   // All intended bytes (length, address, data, checksum)
            {
                return osErrorParameter;
            }

            // checksum is the last byte received
            checksum = (data + length - 1);

            // Modify checksum to not include I2C-specific register value
            *checksum -= (HID_ADDR_EXT_WRITE_REGISTER & 0xFF) + ((HID_ADDR_EXT_WRITE_REGISTER >> 8) & 0xFF);

            // Assign buffer and size
            hidData.validCount = 1;
            hidData.data[0] = (uint8_t *)ptr;
            hidData.lengths[0] = remainingBytes;

            // Call request handler
            status = ctx->requestCallback(ctx->hHID, HID_Req_SetReport, HID_Rep_Feature, HID_Rep_ID_Ext_Access_Legacy, &hidData);

            break;
        }

        case HID_ADDR_EXT_READ_REGISTER:
        {
            /*
            To implement the Extended read action, we'll be creating an
            HID_Rep_ID_Ext_Access_Legacy feature report and passing it up
            to the HID layer.
            */

            // Make sure we have all the data we need
            if ((remainingBytes < 6))      // The address and length fields
            {
                return osErrorParameter;
            }

            // Assign buffer and size
            hidData.validCount = 1;
            hidData.data[0] = (uint8_t *)ptr;
            hidData.lengths[0] = remainingBytes;

            // Call request handler
            status = ctx->requestCallback(ctx->hHID, HID_Req_GetReport, HID_Rep_Feature, HID_Rep_ID_Ext_Access_Legacy, &hidData);
            if ((status == osOK) && (hidData.validCount > 0) && (hidData.lengths[0] != 0))
            {
                SetMasterInData(ctx, &hidData, false);
            }
            break;
        }
#endif // HID_I2C__EXT_READ_WRITE
        
#if (HID_I2C__EXT_READ_WRITE_RAW == 1)
        case HID_ADDR_EXT_WRITE_RAW_REGISTER:
		{
			/*
			To implement the Extended write action, we'll be creating an
			HID_Rep_ID_Ext_Access_Raw_Legacy feature report and passing it up
			to the HID layer.
			To accomplish this, we need to modify the checksum value to not
			include the HID_ADDR_EXT_WRITE_REGISTER value in the checksum
			before passing on the data.
			*/
			uint8_t *checksum;

			// Make sure we have all the data we need
			if ((remainingBytes < 6) ||                            // At least the address and length fields
				(remainingBytes < ((ptr[5] << 8) | ptr[4]) + 7))   // All intended bytes (length, address, data, checksum)
			{
				return osErrorParameter;
			}

			// checksum is the last byte received
			checksum = (data + length - 1);

			// Modify checksum to not include I2C-specific register value
			*checksum -= (HID_ADDR_EXT_WRITE_RAW_REGISTER & 0xFF) + ((HID_ADDR_EXT_WRITE_RAW_REGISTER >> 8) & 0xFF);

			// Assign buffer and size
            hidData.validCount = 1;
            hidData.data[0] = (uint8_t *)ptr;
            hidData.lengths[0] = remainingBytes;

			// Call request handler
			status = ctx->requestCallback(ctx->hHID, HID_Req_SetReport, HID_Rep_Feature, HID_Rep_ID_Ext_Access_Raw_Legacy, &hidData);

			break;
		}

		case HID_ADDR_EXT_READ_RAW_REGISTER:
		{
			/*
			To implement the Extended read action, we'll be creating an
			HID_Rep_ID_Ext_Access_Raw_Legacy feature report and passing it up
			to the HID layer.
			*/

			// Make sure we have all the data we need
			if ((remainingBytes < 6))      // The address and length fields
			{
				return osErrorParameter;
			}

			// Assign buffer and size
            hidData.validCount = 1;
            hidData.data[0] = (uint8_t *)ptr;
			hidData.lengths[0] = remainingBytes;

			// Call request handler
            status = ctx->requestCallback(ctx->hHID, HID_Req_GetReport, HID_Rep_Feature, HID_Rep_ID_Ext_Access_Raw_Legacy, &hidData);
            if ((status == osOK) && (hidData.validCount > 0) && (hidData.lengths[0] != 0))
            {
                SetMasterInData(ctx, &hidData, false);
            }
			break;
		}
#endif // (HID_I2C__DISABLE_EXT_READ_WRITE_RAW)

        default:
            break;
        }
    }

    return osOK;
}

#if (I2C_HID_EXTRA_DEBUG == 1)
uint8_t TestValue = 0;
HidI2c_Ctx_t *ctxTest = NULL;
uint32_t iTest = 0;
bool* isThereMoreTest = NULL;
uint32_t isThereMoreTest2 = 0;

#define TEST_VALUE_UPDATE(x) TestValue = x
#else

#define TEST_VALUE_UPDATE(x)
#endif

static const uint8_t EmptyReadResponse[2] = { 0x02, 0x00 };

static osStatus I2cMasterReadCallback(
    CRQ_HidHw_t handle,
    const uint8_t **data,     /**< Pointer to data to be sent to the I2C Master */
    uint16_t    *length,
    bool        *isThereMore
    )
{
#if (I2C_HID_EXTRA_DEBUG == 1)
	TEST_VALUE_UPDATE(0);
    isThereMoreTest = isThereMore;
    isThereMoreTest2 = (uint32_t)isThereMore;
#endif
    
    HidI2c_Ctx_t *ctx = (HidI2c_Ctx_t *)handle;

#if (I2C_HID_EXTRA_DEBUG == 1)
    ctxTest = ctx;
#endif
    
    ctx->i2cReadInProgress = true;

    if (ctx->activeBuffer == NULL)
    {
        osEvent QueueEntry = osMailGet(ctx->reportMailQ, 0);

        if (QueueEntry.status == osOK)
        {
            ctx->activeBuffer = (HidI2c_Buffer_t *)QueueEntry.value.p;
        }
    }

    TEST_VALUE_UPDATE(1);

    // De-assert data Ready line
    // No need to use ->DelaySetClear here because it is
    // synchronous to the I2C HW stretching the clock.
    Cirque_HostDataReadyApi->Clear();

    if (ctx->activeBuffer != NULL)
    {

    	TEST_VALUE_UPDATE(2);
        
        if (ctx->activeBuffer != &ctx->commandResponse)
        {
        	TEST_VALUE_UPDATE(3);
            size_t ringBufferLength = 0;
            *data = rb_read_pointer(&ctx->sendBufferRing, ctx->activeBuffer->sentLength, &ringBufferLength);
            if (ringBufferLength < (size_t)(ctx->activeBuffer->length - ctx->activeBuffer->sentLength))
            {
            	TEST_VALUE_UPDATE(0x30);
                *isThereMore = true;
                *length = (uint16_t)ringBufferLength;
            }
            else
            {
            	TEST_VALUE_UPDATE(0x31);
                *isThereMore = false;
                *length = ctx->activeBuffer->length - ctx->activeBuffer->sentLength;
            }
        }
        else
        {
        	TEST_VALUE_UPDATE(4);
            
            // Determine which index we're on
            size_t i;
            uint16_t sentLength = ctx->activeBuffer->sentLength;
            for (i = 0; i < sizeof(ctx->activeBuffer->hidData.lengths) / sizeof(ctx->activeBuffer->hidData.lengths[0]); ++i)
            {
            	TEST_VALUE_UPDATE(0x40);
#if (I2C_HID_EXTRA_DEBUG == 1)
                iTest = i;
#endif
                
                if (sentLength == 0)
                {
                    break;
                }
                sentLength -= ctx->activeBuffer->hidData.lengths[i];
            }
            if (i >= sizeof(ctx->activeBuffer->hidData.lengths) / sizeof(ctx->activeBuffer->hidData.lengths[0]))
            {
            	TEST_VALUE_UPDATE(0x41);
                
                *length = 0;
                *data = NULL;
                *isThereMore = false;
            }
            else
            {
            	TEST_VALUE_UPDATE(0x42);
                
                *length = ctx->activeBuffer->hidData.lengths[i];
                
                TEST_VALUE_UPDATE(0x43);
                
                *data = ctx->activeBuffer->hidData.data[i];

                TEST_VALUE_UPDATE(0x44);
                
                if ((i < (sizeof(ctx->activeBuffer->hidData.lengths) / sizeof(ctx->activeBuffer->hidData.lengths[0]) - 1) &&
                    ctx->activeBuffer->hidData.data[i + 1] != NULL))
                {
                	TEST_VALUE_UPDATE(0x45);
                    
                    *isThereMore = true;
                }
                else
                {
                	TEST_VALUE_UPDATE(0x46);
                    
                    *isThereMore = false;
                    
                    TEST_VALUE_UPDATE(0x47);
                }
                
                TEST_VALUE_UPDATE(6);
            }
        }

        ctx->activeBuffer->sentLength += *length;
    }
    else
    {
        *length = sizeof(EmptyReadResponse);
        *data = EmptyReadResponse;
    }

    TEST_VALUE_UPDATE(7);
    
    return osOK;
}

static osStatus I2cMasterReadCompleteCallback(
    CRQ_HidHw_t handle,
    uint16_t    bytesSuccessfullyTransmitted    /**< Number of bytes that were transmitted and ACK'd by the master */
    )
{
    HidI2c_Ctx_t *ctx = (HidI2c_Ctx_t *)handle;
    osEvent QueueEntry;

    ctx->i2cReadInProgress = false;

    if (ctx->activeBuffer)
    {
        if ((ctx->activeBuffer != &ctx->commandResponse) &&
            (bytesSuccessfullyTransmitted < ctx->activeBuffer->length))
        {
            ctx->activeBuffer->sentLength = 0;

            // Re-assert data Ready line
#if (HOST_DR_USE_DELAY == 1)
			Cirque_HostDataReadyApi->DelaySetClear(true);
#else
			Cirque_HostDataReadyApi->Set();
#endif
        }
        else
        {
            if (ctx->activeBuffer == &ctx->commandResponse)
            {
                ctx->commandResponse.hidData.data[0] = NULL;
                ctx->commandResponse.hidData.validCount = 0;
            }
            else
            {
                rb_read_commit(&ctx->sendBufferRing, ctx->activeBuffer->length);

                // These two operations are assumed to be atomic to the I2C HW since
                // this is called by the I2C isr, along with all other Mail Queue
                // manipulating functions.
                osMailFree(ctx->reportMailQ, ctx->activeBuffer);
            }

            ctx->activeBuffer = NULL;
        }
    }
    else
    {
        // Actual Error. This should never happen unless the host reads without being prompted by DR.
    }

    // Check for any queued items
    if(ctx->activeBuffer == NULL)
    {
		// Load next value to the activeBuffer if there is one
		QueueEntry = osMailGet(ctx->reportMailQ, 0);

		if (QueueEntry.status == osOK)
		{
			ctx->activeBuffer = (HidI2c_Buffer_t *)QueueEntry.value.p;

			// Assert data Ready line
#if (HOST_DR_USE_DELAY == 1)
			Cirque_HostDataReadyApi->DelaySetClear(true);
#else
			Cirque_HostDataReadyApi->Set();
#endif
		}
    }

    return osOK;
}

void HidOverI2c_SuppressResetResponse(CRQ_HidHw_t handle, bool suppress)
{
	HidI2c_Ctx_t *ctx = ( HidI2c_Ctx_t * ) handle;
	ctx->suppressResetResponse = suppress;
}
