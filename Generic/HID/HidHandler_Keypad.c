#include <string.h>
#include "HidHandler_Keypad.h"
#include "Utils.h"

bool Keypad_NumLockStatus;

/*****  Helper functions  *****/
int8_t GetButtonIndexFromCoordinates( const Config_HidHandler_Keypad_RO_t * configRO, uint16_t x, uint16_t y );
void SendKeyPress( CRQ_HidHw_t hidHwContext, uint8_t *outputBuffer, uint16_t *bufferLength, uint8_t keyCode, uint8_t keyModifier);


osStatus HidKeypad_Init( const Config_HidHandler_Keypad_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair )
{
    Config_HidHandler_Keypad_NonPersist_t *projectAllocatedContext = ( Config_HidHandler_Keypad_NonPersist_t *) configRO->configDataHeader.nonPersistData;
    
    if ( ( projectAllocatedContext == NULL ) )
    {
        return osErrorParameter;
    }

    Keypad_NumLockStatus = false;

    memset( projectAllocatedContext, 0, sizeof( *projectAllocatedContext ) );

    formatterPair->context = (void *)configRO;
    formatterPair->handler = &HidReports_Keypad;

    return osOK;
}

void HidKeypad_Enable( const Config_HidHandler_Keypad_RO_t *configRO, CRQ_HidHw_t hidHwContext )
{
    Config_HidHandler_Keypad_NonPersist_t *ctx = ( Config_HidHandler_Keypad_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    ctx->enableKeypad = 1;

    if ( !Keypad_NumLockStatus )
    {
        uint8_t buffer[KEYPAD_INPUT_REPORT_SIZE];
        uint16_t length = sizeof(buffer);
        SendKeyPress( hidHwContext, buffer, &length, KEYCODE_KEYPAD_NUM_LOCK, 0);
    }
}

void HidKeypad_Disable( const Config_HidHandler_Keypad_RO_t *configRO )
{
    Config_HidHandler_Keypad_NonPersist_t *ctx = ( Config_HidHandler_Keypad_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    ctx->enableKeypad = 0;
    ctx->state = KeypadState_LookingForContact;
    memset(&ctx->contactModStateCtx, 0, sizeof(ctx->contactModStateCtx));
    ctx->prevContactMask = 0;
}


static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
)
{
    const Config_HidHandler_Keypad_RO_t * configRO = ( const Config_HidHandler_Keypad_RO_t * ) *hFormatterContext;
    Config_HidHandler_Keypad_RW_t *configRW = ( Config_HidHandler_Keypad_RW_t* ) configRO->configDataHeader.rwData;
    Config_HidHandler_Keypad_NonPersist_t *ctx = ( Config_HidHandler_Keypad_NonPersist_t* ) configRO->configDataHeader.nonPersistData;

    if ( ctx->enableKeypad )
    {
        ContactMod_PreProcess(&ctx->contactModStateCtx, contactData);

        // Consider valid contacts and contacts that have been artificially lifted off
        uint8_t contactMask = contactData->contactValidMask | contactData->artificialLiftoffMask;

        uint8_t newContacts = ( ctx->prevContactMask ^ contactMask ) & contactMask;
        ctx->prevContactMask = contactMask;

        switch ( ctx->state )
        {
            case KeypadState_LookingForContact:
            {
                if ( newContacts != 0 )
                {
                    ctx->trackingContactNumber = (uint8_t)IndexOfFirstSetBit( contactMask );
                    ctx->trackingTimestamp = contactData->timestampUs;
                    ctx->trackingButtonIndex = GetButtonIndexFromCoordinates( configRO, contactData->contacts[ctx->trackingContactNumber].x, contactData->contacts[ctx->trackingContactNumber].y );
                    if (configRW->allowTapsOutsideButtons && (ctx->trackingButtonIndex == -1))
                    {
                        ctx->state = KeypadState_WaitingForContactsToClear;
                    }
                    else
                    {
                    	ctx->state = KeypadState_TrackingContact;
                    }
                }
                break;
            }

            case KeypadState_TrackingContact:
            {
                if ( CountBits( contactMask | ctx->prevContactMask ) > 1 )
                {
                    // Can't track more than one contact at a time
                    ctx->state = KeypadState_WaitingForContactsToClear;
                }
                else
                {
                    uint8_t mask = 1 << ctx->trackingContactNumber;
                    bool sendKey = false;

                    //button click
                    if (contactData->buttons)
                    {
                        ctx->state = KeypadState_WaitingForButtonToClear;
                        sendKey = false;
                    }

                    //tap liftoff
                    else if (!(mask & contactMask))
                    {
                        if(mask & ctx->prevContactValidMask)
                        {
                            // Extend the lifted off contact one extra frame so we can invalidate it with PTP
                            ContactMod_ExtendAndPalmLiftoffContact(&ctx->contactModStateCtx, contactData, ctx->trackingContactNumber);
                        }

                        ctx->state = KeypadState_LookingForContact;

                        if ((contactData->timestampUs - ctx->trackingTimestamp < configRW->buttonTapDurationUs ) &&
                            (ctx->trackingButtonIndex != -1)    )
                        {
                            sendKey = true;
                        }
                    }
                    //contact moved out of button area
                    else if ( ctx->trackingButtonIndex != GetButtonIndexFromCoordinates(
                            configRO,
                            contactData->contacts[ctx->trackingContactNumber].x,
                            contactData->contacts[ctx->trackingContactNumber].y )
                            ||
                            ((ctx->keyDisableMask & (1 << ctx->trackingButtonIndex)) != 0))
                    {
                        sendKey = false;
                        ctx->state = KeypadState_WaitingForContactsToClear;
                    }

                    if (sendKey == true)
                    {
                        Config_HidHandler_SendKeyPress_t sendkey = (configRO->sendKeyPressOverride) ?
                                configRO->sendKeyPressOverride : SendKeyPress;
                        sendkey( hidHwContext, outputBuffer, bufferLength, configRO->keyCodes[ctx->trackingButtonIndex], 0);
                    }
                }
                break;
            }

            case KeypadState_WaitingForContactsToClear:
            {
                if ( contactMask == 0 )
                {
                    ctx->state = KeypadState_LookingForContact;
                }
                break;
            }

            case KeypadState_WaitingForButtonToClear:
            {
                if (!contactData->buttons)
                {
                    Config_HidHandler_SendKeyPress_t sendkey = (configRO->sendKeyPressOverride) ?
                            configRO->sendKeyPressOverride : SendKeyPress;

                    sendkey( hidHwContext, outputBuffer, bufferLength, configRO->keyCodes[ctx->trackingButtonIndex], 0);
                    ctx->state = KeypadState_WaitingForContactsToClear;
                }
                else if ( ctx->trackingButtonIndex != GetButtonIndexFromCoordinates(
                        configRO,
                        contactData->contacts[ctx->trackingContactNumber].x,
                        contactData->contacts[ctx->trackingContactNumber].y ) )
                {
                    ctx->state = KeypadState_WaitingForContactsToClear;
                }
                break;
            }
            default:
                break;
        }

        ctx->prevContactValidMask = contactData->contactValidMask;
    }

    return HID_NO_REPORT_RETURN_VALUE;
}

const Hid_InputFormatter_t  HidReports_Keypad = {
    .id = HID_Rep_ID_Touchpad,
    .inputReportMode = Hid_InputReportMode_All,
    .Formatter = HidReport_FormatReport
};

static osStatus OutputReportHandler(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
)
{
    (void)handle;
    (void)sensor;
    (void)requestType;

    if ( hidData->data[0][3] & 0x01 )
    {
        Keypad_NumLockStatus = true;
        HidKeypad_NumLockChanged_Callback( true );
    }
    else
    {
        Keypad_NumLockStatus = false;
        HidKeypad_NumLockChanged_Callback( false );
    }

    hidData->validCount = 0;
    hidData->data[0] = NULL;
    hidData->lengths[0] = 0;

    return osOK;
}

const HidHandler_IdHandlerPair_t HidHandler_Keypad_OutputReport = {
    .id = HID_Rep_ID_Keyboard,
    .Handler = OutputReportHandler,
};

/*****  Helper functions  *****/

int8_t GetButtonIndexFromCoordinates( const Config_HidHandler_Keypad_RO_t * configRO, uint16_t x, uint16_t y )
{
    ContactData_t point = { .x = x,.y = y };
    return (int8_t)ZoneHelper_Rect_IndexOfFirstContainingZone(&configRO->keyLocations[0], CONFIG_HID_HANDLER_KEYPAD_NUM_SUPPORTED_KEYS, &point);
}

void SendKeyPress( CRQ_HidHw_t hidHwContext, uint8_t *outputBuffer, uint16_t *bufferLength, uint8_t keyCode, uint8_t keyModifier)
{
    (void)bufferLength;

    if ( Cirque_HidHw->GetPendSize( hidHwContext ) >= ( size_t ) ( 2 * KEYPAD_INPUT_REPORT_SIZE ) )
    {
        memset( outputBuffer, 0, KEYPAD_INPUT_REPORT_SIZE );
        outputBuffer[0] = KEYPAD_INPUT_REPORT_SIZE;
        outputBuffer[2] = HID_Rep_ID_Keyboard;
        outputBuffer[3] = keyModifier;
        outputBuffer[5] = keyCode;

        // Key press
        Cirque_HidHw->PendData( hidHwContext, KEYPAD_INPUT_REPORT_SIZE, outputBuffer );

        if(keyCode && keyModifier)
        {
        	// Release key first
            outputBuffer[5] = 0;
            Cirque_HidHw->PendData( hidHwContext, KEYPAD_INPUT_REPORT_SIZE, outputBuffer );
        }

        // Key release key and modifier
        outputBuffer[3] = 0;
        outputBuffer[5] = 0;
        Cirque_HidHw->PendData( hidHwContext, KEYPAD_INPUT_REPORT_SIZE, outputBuffer );
    }
}

