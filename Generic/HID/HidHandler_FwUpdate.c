#include "HidHandler_FwUpdate.h"
#include "BL.h"
#include "BL_interface.h"
#include "HidHandler_ExtendedAccess.h"
#include "Utils.h"
#include <string.h>
#if (UPSET_RECOVERY_SUPPORT == 1)
#include "UpsetRecovery.h"
#endif
#include "PlatformFunctions.h"

#if (SECURE_BL_MODE == 1)

#include "Selector_FwHeader.h"
#include "Selector_FuncTable.h"

uint8_t BL_LastErr = NV_err_none;

static uint8_t *SelectorMessageBuffer = NULL;
static uint16_t SelectorMessageBufferLength = 0;
static uint16_t SelectorMessageLength;
static bool IsBufferUnderFwUpdateControl;

osStatus HidHandler_FwUpdate_Init(uint8_t *buffer, uint16_t bufferLength)
{
    if ((buffer == NULL) ||
        (bufferLength < MIN_SELECTOR_MESSAGE_BUFFER_LENGTH)
        )
    {
        return osErrorParameter;
    }

    SelectorMessageBuffer = buffer;
    SelectorMessageBufferLength = bufferLength;
    IsBufferUnderFwUpdateControl = false;
    return osOK;
}

static void ReleaseBuffer(void)
{
    if (!IsBufferUnderFwUpdateControl)
    {
    IsBufferUnderFwUpdateControl = false;
	    Platform_HidHandler_FwUpdate_BufferControl(false);
    }
}
#endif


typedef struct _BL_memory_access_info
{
    bool read_pending;
    uint32_t start_address;
    uint16_t num_bytes;

} BL_memory_access_info;
static volatile BL_memory_access_info BL_memory_access_info1 = { false, 0, 0 };


#if (HID_FW_UPDATE_USE_EVENT_HANDLING == 1)
typedef struct BL_EventData_t {
	uint8_t cmd;
    uint8_t reserved[3]; // For 4-byte alignment of union element

	union BlCmdData_u {
#if (SECURE_BL_MODE == 1)
		struct GetHashData_t {
			uint8_t flashRegion;
			uint8_t hashType;
			uint8_t nonce[8];
			uint8_t err; // of type SelectorErrors_t
			uint8_t hashResult[48];
		} getHash;
#endif // (SECURE_BL_MODE == 1)
	} cmdData;
} BL_EventData_t;

BL_EventData_t BL_EventData;
bool BL_EventDataInUse = false;

typedef struct BL_EventFlags_t {
	uint8_t ReleaseMsgBufferAfterRead : 1;
    uint8_t InterpretReadAddressAsRaw : 1;
	uint8_t reserved : 6;
} BL_EventFlags_t;

BL_EventFlags_t BL_EventFlags = { 0 };

bool HidHandler_FwUpdate_PendEvent(const BL_EventData_t *blDataToPend)
{
	bool rc = false;

	if(blDataToPend != NULL)
	{
		int32_t intStatus = Platform_DisableInterrupts();

		if(!BL_EventDataInUse)
		{
			BL_EventData = *blDataToPend;
			BL_EventDataInUse = true;
			rc = true;
		}

		Platform_EnableInterrupts(intStatus);
	}

	return rc;
}

void HidHandler_FwUpdate_ProcessEvents(void)
{
	if(BL_EventDataInUse)
	{
		switch(BL_EventData.cmd)
		{
#if (SECURE_BL_MODE == 1)
		case BL_cmd_get_fw_hash:
		{
			uint8_t *nonce = NULL;
			size_t nonceLength = 0;
			size_t hashLength = SelectorMessageBufferLength - sizeof(BL_EventData.cmdData.getHash);

			// check if nonce is all zeros
			for(int i = 0; i < sizeof(BL_EventData.cmdData.getHash.nonce); ++i)
			{
				if(BL_EventData.cmdData.getHash.nonce[i] != 0)
				{
					nonce = &BL_EventData.cmdData.getHash.nonce[0];
					nonceLength = sizeof(BL_EventData.cmdData.getHash.nonce);
					break;
				}
			}

			SelectorErrors_t err = SelectorFunctionTable.HashRegion(BL_EventData.cmdData.getHash.flashRegion,
					BL_EventData.cmdData.getHash.hashType,
					nonce, nonceLength,
					&BL_EventData.cmdData.getHash.hashResult[0], &hashLength);

            if (err == ERROR_UNSUPPORTED_HASH)
            {
                hashLength = 0;
            }

			BL_EventData.cmdData.getHash.err = err;

			// Trigger a read
			BL_EventFlags.ReleaseMsgBufferAfterRead = 1;
            BL_EventFlags.InterpretReadAddressAsRaw = 1;
			BL_memory_access_info1.start_address = (uint32_t)(&(BL_EventData.cmdData.getHash));
			BL_memory_access_info1.num_bytes = (uint16_t)(sizeof(BL_EventData.cmdData.getHash) + hashLength - 1);
			BL_memory_access_info1.read_pending = true;

			break;
		}
#endif // (SECURE_BL_MODE == 1)

		default:
			break;
		}

		BL_EventDataInUse = false;
	}
}
#endif // (HID_FW_UPDATE_USE_EVENT_HANDLING == 1)

static osStatus FeatureReportHandler (
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    osStatus status = osOK;
    uint8_t const *pReport;

#if (SECURE_BL_MODE == 0)
    BL_interface * pBLI = BL_GetInterface();

    if (pBLI == NULL)
    {
        return osErrorResource;
    }
#endif

    if ((handle == NULL) ||
        (hidData == NULL))
    {
        return osErrorParameter;
    }

    if (requestType == HID_Req_GetReport)
    {
        status = (osStatus)Cirque_Hid.GetBuffer(handle, &hidData->data[0], &hidData->lengths[0]);

        if (status == osOK)
        {
            hidData->validCount = 1;

            if (hidData->lengths[0] >= (FWUPDATE_TOTAL_REPORT_LENGTH))
            {
#if (SECURE_BL_MODE == 1)
                static const BL_status fakeBlStatus = {
                    .sentinel_0 = sentinel_Image_0,
                    .sentinel_1 = sentinel_Image_1,
                    .version = BL_ver_18,
                    //.last_err; This will get added in after being copied to a RAM variable
                    .flags = {
                        .active_image = 1,
                        .valid_image = 1,
                        .is_secure = 1,
                    },
                };
                BL_status blStatus = fakeBlStatus;

                if (*(SelectorFunctionTable.status) != NO_ERROR)
                {
                    blStatus.last_err = SelectorErrMask | *(SelectorFunctionTable.status);
                    *((uint8_t*)SelectorFunctionTable.status) = NO_ERROR;
                }
                else
                {
                    blStatus.last_err = BL_LastErr;
                }
#else
                BL_status blStatus = pBLI->stat;
#endif
                BL_status *pBLStatus;
                uint8_t *buffer = hidData->data[0];
                uint16_t Checksum = 0;

                hidData->lengths[0] = FWUPDATE_TOTAL_REPORT_LENGTH;

                // Place report length and report ID in return buffer before the BL_status data
                *(buffer++) = FWUPDATE_TOTAL_REPORT_LENGTH & 0xFF;
                *(buffer++) = (FWUPDATE_TOTAL_REPORT_LENGTH >> 8) & 0xFF;
                *(buffer++) = HID_Rep_ID_FWUpdate;

#if (SECURE_BL_MODE == 0) // Image mode sentinels set already
                // Replace sentinel bytes to indicate app FW is running and not Bootloader FW
                blStatus.sentinel_0 = sentinel_Image_0;
                blStatus.sentinel_1 = sentinel_Image_1;
#endif // (SECURE_BL_MODE == 0)

                *((BL_status*)buffer) = blStatus;
                pBLStatus = ( BL_status* ) buffer;
                buffer += sizeof(blStatus);



                // check for memory access request
                if (BL_memory_access_info1.read_pending)
                {
                    CRQ_HidData_t responses = { 0 };
                    uint8_t const* pChecksumStart;
                    uint16_t sizeOfDataInBuffer;
                    size_t responseIndex;

                    BL_memory_access_info1.read_pending = false;

                    // save checksum start address
                    pChecksumStart = buffer;

                    // address
                    buffer = LE_set_u32( buffer, BL_memory_access_info1.start_address );

                    // length
                    buffer = LE_set_u16( buffer, BL_memory_access_info1.num_bytes );

                    sizeOfDataInBuffer = (uint16_t)(buffer - hidData->data[0]);

                    // read data
                    responses.validCount = 1;
                    responses.data[0] = buffer;
                    responses.lengths[0] = BL_memory_access_info1.num_bytes;
#if (HID_FW_UPDATE_USE_EVENT_HANDLING == 1)
                    if (BL_EventFlags.InterpretReadAddressAsRaw == 1)
                    {
                        memcpy(responses.data[0], (void*)BL_memory_access_info1.start_address, responses.lengths[0]);
                        BL_EventFlags.InterpretReadAddressAsRaw = 0;
                    }
                    else
#endif
                    {
                        status = ExtendedAccess_ProcessGetRequest(sensor, (uint8_t *)pChecksumStart, sizeof(uint32_t) + sizeof(uint16_t), &responses);
                    }

                    // If successful, copy data in responses buffers into the single, contiguous I2C buffer.
                    // This is done for simplicity. A more complex thing to do would be to modify the hidData
                    // buffer set to contain the intended data without copying everything.
                    if (status == osOK)
                    {
                        if (sizeOfDataInBuffer + responses.lengths[0] + responses.lengths[1] <= FWUPDATE_TOTAL_REPORT_LENGTH)
                        {
                            // Copy data from responses buffer into hidData's buffer
                            for (responseIndex = 0; responseIndex < responses.validCount; ++responseIndex)
                            {
                                if (responses.data[responseIndex] != buffer)
                                {
                                    memcpy(buffer, responses.data[responseIndex], responses.lengths[responseIndex]);
                                }
                                buffer += responses.lengths[responseIndex];
                            }

                            Checksum = Fletcher16((void const*)pChecksumStart, (uint32_t)(buffer - pChecksumStart));

                            LE_set_u16( buffer, Checksum );

                            pBLStatus->last_err = NV_err_none;
#if (SECURE_BL_MODE == 1)
                            BL_LastErr = NV_err_none;
#else
                            pBLI->stat.last_err = NV_err_none;
#endif
                        }
                        else
                        {
                            status = osErrorParameter;
                        }
                    }
                    else
                    {
                        status = osOK;  // restore status so HidHandler response is processed
                        pBLStatus->last_err = NV_err_offset_out_of_range;
#if (SECURE_BL_MODE == 1)
                        BL_LastErr = NV_err_offset_out_of_range;
#else
                        pBLI->stat.last_err = NV_err_offset_out_of_range;
#endif
                        buffer -= 2;    // Back up buffer to re-write length bytes
                        buffer[0] = 0;
                        buffer[1] = 0;
                        buffer += 2;

                        Checksum = Fletcher16( ( void const* ) pChecksumStart, ( uint32_t ) ( buffer - pChecksumStart ) );

                        LE_set_u16( buffer, Checksum );
                    }

#if (HID_FW_UPDATE_USE_EVENT_HANDLING == 1) && (SECURE_BL_MODE == 1)
                    if(BL_EventFlags.ReleaseMsgBufferAfterRead)
                    {
                    	BL_EventFlags.ReleaseMsgBufferAfterRead = 0;
                        Platform_HidHandler_FwUpdate_BufferControl(false);

                    }
#endif
                }
                else // Unsolicited read should zero out the address and length buffers if no read is pending
                {
                    // address
                    buffer = LE_set_u32(buffer, 0);

                    // length
                    buffer = LE_set_u16(buffer, 0);
                }
            }
            else
            {
                status = osErrorNoMemory;
            }
        }
    }
    else if (requestType == HID_Req_SetReport)
    {
        pReport = &((hidData->data[0])[3]);
        uint8_t cmd = *pReport;

        switch (cmd)
        {
#if (SECURE_BL_MODE == 1)
        case BL_cmd_copy_selector_message:
        {
            if (!IsBufferUnderFwUpdateControl)
            {
                Platform_HidHandler_FwUpdate_BufferControl(true);
                IsBufferUnderFwUpdateControl = true;
                SelectorMessageLength = 0;
            }

            uint16_t messageOffset;
            uint16_t dataSegmentLength;
            const uint8_t *buf = pReport + 1;
            buf = LE_get_u16(buf, &messageOffset);
            buf = LE_get_u16(buf, &dataSegmentLength);

            if (messageOffset + dataSegmentLength > SelectorMessageBufferLength)
            {
            	BL_LastErr = NV_err_offset_out_of_range;
            }
            else
            {
                memcpy(&SelectorMessageBuffer[messageOffset], buf, dataSegmentLength);
                if (SelectorMessageLength < messageOffset + dataSegmentLength)
                {
                    SelectorMessageLength = messageOffset + dataSegmentLength;
                }
            }

            break;
        }
        case BL_cmd_send_selector_message:
        {

#if (UPDATE_INHIBIT_FEATURE == 1)
            if (Platform_IsUpdateInhibitAsserted() == true)
            {
                BL_LastErr = NV_err_protection_violation;
            }
            else
#endif //(UPDATE_INHIBIT_FEATURE == 1)
            if (IsBufferUnderFwUpdateControl)
            {
#ifdef UPSET_RECOVERY_SUPPORT
            	// don't allow upset recovery
            	UpsetRecovery_ClearUpsetKey();
#endif // UPSET_RECOVERY_SUPPORT

                SelectorErrors_t err = SelectorFunctionTable.SendMessage(&SelectorMessageBuffer[0], SelectorMessageLength);
                if (err != NO_ERROR)
                {
                    BL_LastErr = NV_err_offset_out_of_range;

#ifdef UPSET_RECOVERY_SUPPORT
                	UpsetRecovery_SetUpsetKey();
#endif // UPSET_RECOVERY_SUPPORT
                }
                ReleaseBuffer();
            }
            else
            {
            	BL_LastErr = NV_err_access_violation;
            }
            break;
        }

        case BL_cmd_done_with_selector_message:
        {
            ReleaseBuffer();
            break;
        }

        case BL_cmd_read_unique_data:
        {
        	const uint8_t *data;
        	size_t length;

        	SelectorErrors_t err = SelectorFunctionTable.GetUniqueData(&data, &length);
        	if(err == NO_ERROR)
        	{
        		BL_memory_access_info1.start_address = (uint32_t)data;
        		BL_memory_access_info1.num_bytes = (uint16_t)length;
        		BL_memory_access_info1.read_pending = true;
        	}
        	else
        	{
        		BL_LastErr = NV_err_unknown;
        	}

            break;
        }

#if (HID_FW_UPDATE_USE_EVENT_HANDLING == 1)
        case BL_cmd_get_fw_hash:
        {
        	Platform_HidHandler_FwUpdate_BufferControl(true);

        	BL_EventData_t *event = (BL_EventData_t*)SelectorMessageBuffer;
        	event->cmd = cmd;

        	const uint8_t *buf = pReport + 1;

        	event->cmdData.getHash.flashRegion = *(buf++);
        	event->cmdData.getHash.hashType = *(buf++);
        	memcpy(&event->cmdData.getHash.nonce[0], buf, sizeof(event->cmdData.getHash.nonce));
        	event->cmdData.getHash.err = NO_ERROR;

        	// Use extra room in message buffer to hold hash result
        	//event->cmdData.getHash.hashResult;

        	if( !HidHandler_FwUpdate_PendEvent(event) )
        	{
                BL_LastErr = NV_err_last_cmd_not_complete;
        	}

        	break;
        }
#endif // (HID_FW_UPDATE_USE_EVENT_HANDLING == 1)

#else
            case BL_cmd_invoke_bootloader:
            {
#if (UPSET_RECOVERY_SUPPORT == 1)
            	// don't allow upset recovery
            	UpsetRecovery_ClearUpsetKey();
#endif

                pBLI->enter_bootloader();
                // does not return
                break;
            }
#endif // (SECURE_BL_MODE == 1)

            case BL_cmd_write_memory:
            {
                uint32_t Address;
                uint16_t Length;
                uint16_t Checksum;
                uint8_t const* pChecksumStart = pReport;

#if (SECURE_BL_MODE == 1)
                BL_LastErr = NV_err_none;
#else
                pBLI->stat.last_err = NV_err_none;
#endif

                // get address
                pReport++;
                pReport = LE_get_u32(pReport, &Address);

                // get num bytes
                pReport = LE_get_u16(pReport, &Length);

                // bail if invalid length
                if (Length > BL_WRITE_MAX_BYTES)
                {
#if (SECURE_BL_MODE == 1)
                    BL_LastErr = NV_err_offset_out_of_range;
#else
                    pBLI->stat.last_err = NV_err_offset_out_of_range;
#endif
                    break;
                }

                // pReport now points to write data

                // get checksum
                Checksum = *(pReport + Length + 1);
                Checksum <<= 8;
                Checksum |= *(pReport + Length);
                
                // validate checksums match
                //                                       CmdByte  + AddrBytes  + LengthBytes  + DataBytes 
                if( Checksum == Fletcher16( pChecksumStart, 1u    +    4u      +      2u      +  Length) )
                {
                    uint8_t *extAccess_Data = &((hidData->data[0])[4]);  // Skip command byte
                    uint16_t extAccess_Size = 4 + 2 + Length;

                    if ( osOK != ExtendedAccess_ProcessSetRequest( sensor, extAccess_Data, extAccess_Size ) )
                    {
#if (SECURE_BL_MODE == 1)
                        BL_LastErr = NV_err_access_violation;
#else
                        pBLI->stat.last_err = NV_err_access_violation;
#endif
                    }
                }
                else
                {
#if (SECURE_BL_MODE == 1)
                    BL_LastErr = NV_err_chksum_mismatch;
#else
                    pBLI->stat.last_err = NV_err_chksum_mismatch;
#endif
                }


                break;
            }
                                
            case BL_cmd_read_memory:
            {
#if (SECURE_BL_MODE == 1)
                BL_LastErr = NV_err_none;
#else
                pBLI->stat.last_err = NV_err_none;
#endif
                                    
                // get address
                pReport++;
                pReport = LE_get_u32( pReport, (uint32_t*)&BL_memory_access_info1.start_address);
                                                                        
                // get num bytes
                pReport = LE_get_u16( pReport, (uint16_t*)&BL_memory_access_info1.num_bytes);
                                    
                // clip at max
                if( BL_memory_access_info1.num_bytes > BL_READ_MAX_BYTES )
                {
#if (SECURE_BL_MODE == 1)
                    BL_LastErr = NV_err_offset_out_of_range;
#else
                    pBLI->stat.last_err = NV_err_offset_out_of_range;
#endif
                    break;
                }
                                    
                // notify that read is pending
                BL_memory_access_info1.read_pending = true;
                                    
                break;
            }

            case BL_cmd_reset:
            {
                BL_memory_access_info1.read_pending = false;
#if (SECURE_BL_MODE == 1)
                BL_LastErr = NV_err_none;
#else
                pBLI->stat.last_err = NV_err_none;
#endif
                break;
            }

            default:
            {
#if (SECURE_BL_MODE == 1)
                BL_LastErr = NV_err_cmd_unknown;
#else
                pBLI->stat.last_err = NV_err_cmd_unknown;
#endif
                break;
            }
        }

        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;
    }

    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_FwUpdate = {
    .id = HID_Rep_ID_FWUpdate,
    .Handler = FeatureReportHandler,
};


/****** Helper functions ******/
