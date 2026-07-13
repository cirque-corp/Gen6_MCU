#include <string.h>
#include "HidHandler_LightZones.h"

osStatus HidLightZones_Init( const Config_HidHandler_LightZones_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair )
{
    Config_HidHandler_LightZones_NonPersist_t *projectAllocatedContext = ( Config_HidHandler_LightZones_NonPersist_t *) configRO->configDataHeader.nonPersistData;
    Config_HidHandler_LightZones_RW_t *lightZoneData = ( Config_HidHandler_LightZones_RW_t*) configRO->configDataHeader.rwData;

    if ( ( projectAllocatedContext == NULL ) || ( lightZoneData == NULL ) )
    {
        return osErrorParameter;
    }

    memset( projectAllocatedContext, 0, sizeof( *projectAllocatedContext ) );

    formatterPair->context = (void *)configRO;
    formatterPair->handler = &HidReports_LightZones;

    HidLightZones_StateChanged_Callback( LightZoneState_AllOff );

    return osOK;
}

void HidLightZones_ChangeState( const Config_HidHandler_LightZones_RO_t *configRO, LightZoneState_t newState )
{
    Config_HidHandler_LightZones_NonPersist_t *ctx = ( Config_HidHandler_LightZones_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    ctx->nextPwmState = newState;
}


static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
)
{
    const Config_HidHandler_LightZones_RO_t * configRO = ( const Config_HidHandler_LightZones_RO_t * ) *hFormatterContext;
    const Config_HidHandler_LightZones_RW_t * configRW = ( Config_HidHandler_LightZones_RW_t * ) configRO->configDataHeader.rwData;
    Config_HidHandler_LightZones_NonPersist_t *ctx = ( Config_HidHandler_LightZones_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    uint8_t triggerContact = 0;
    (void)hidHwContext;
    (void)outputBuffer;
    (void)bufferLength;

    // If a previous contact was extended a frame beyond its normal
    // liftoff packet in order to invalidate it, make sure it is lifted
    // off now.
    if( ctx->forcedLiftoffMask != 0 )
    {
    	contactData->contactValidMask &= ~ctx->forcedLiftoffMask;
    	ctx->forcedLiftoffMask = 0;
    }

    uint8_t liftoffContacts = ( ctx->prevContactMask ^ contactData->contactValidMask ) & ctx->prevContactMask;
    uint8_t newContacts = ( ctx->prevContactMask ^ contactData->contactValidMask ) & contactData->contactValidMask;
    ctx->prevContactMask = contactData->contactValidMask;

    if ( newContacts )
    {
        for ( uint8_t i = 0; i < NUM_OF_TRACKABLE_CONTACTS; ++i )
        {
            if ( newContacts & ( 1 << i ) )
            {
                ctx->trackingContactMask |= ( 1 << i );
                ctx->trackingContacts[i] = contactData->contacts[i];
                ctx->trackingTimestampUs[i] = contactData->timestampUs;
            }
        }
    }

    // If contacts violate tap time or button area, remove them from tracking mask
    for ( uint8_t i = 0; i < NUM_OF_TRACKABLE_CONTACTS; ++i )
    {
    	uint8_t activeMask = ctx->trackingContactMask & contactData->contactValidMask;
		if(activeMask & (1 << i))
        {
            if ( ( contactData->contacts[i].y >= configRW->buttonBoundary_LessThanY )
                 ||
                 (
                   ( contactData->contacts[i].x >= configRW->buttonBoundary_ZoneLeft_LessThanX )
                     &&
                   ( contactData->contacts[i].x <= configRW->buttonBoundary_ZoneRight_GreaterThanX )
                 )
                 ||
                 ( contactData->largeContactMask & (1 << i ) )
              )
            {
                ctx->trackingContactMask &= (uint8_t)~( 1 << i );
            }
            else if ( contactData->timestampUs - ctx->trackingTimestampUs[i] > (configRW->buttonDurationMs * 1000u) )
			{
            	if ( configRW->buttonAction == LightZoneButtonAction_Tap)
				{
            		ctx->trackingContactMask &= (uint8_t)~( 1 << i );
				}
            	else // ( configRW->buttonAction == LightZoneButtonAction_TapAndHold)
            	{
                    triggerContact |= ( 1 << i ); // Time has been reached, so process the action.
            	}
			}
        }
    }

    if ( liftoffContacts | triggerContact )
    {
        for ( uint8_t i = 0; i < NUM_OF_TRACKABLE_CONTACTS; ++i )
        {
            if ( ( (liftoffContacts | triggerContact) & ( 1 << i ) ) && ( ctx->trackingContactMask & ( 1 << i ) ) )
            {
                if ( ( configRW->buttonAction == LightZoneButtonAction_TapAndHold )
                     &&
                     ( contactData->timestampUs - ctx->trackingTimestampUs[i] <= ( configRW->buttonDurationMs * 1000u ) )
                     )
                {
                    // If TapAndHold time is violated, don't activate zone
                    continue;
                }

                if ( ctx->trackingContacts[i].y < configRW->buttonBoundary_LessThanY )
                {
                	bool zoneActivated = false;

                    if ( ctx->trackingContacts[i].x < configRW->buttonBoundary_ZoneLeft_LessThanX )
                    {
                        ctx->nextPwmState = ( ctx->pwmState == LightZoneState_LeftZone_On ) ?
                            LightZoneState_AllOff : LightZoneState_LeftZone_On;
                        zoneActivated = true;
                    }
                    else if ( ctx->trackingContacts[i].x > configRW->buttonBoundary_ZoneRight_GreaterThanX )
                    {
                        ctx->nextPwmState = ( ctx->pwmState == LightZoneState_RightZone_On ) ?
                            LightZoneState_AllOff : LightZoneState_RightZone_On;
                        zoneActivated = true;
                    }

                    if(zoneActivated)
                    {
                        if ( liftoffContacts & ( 1 << i ) )
                        {
                            contactData->contacts[i] = ctx->trackingContacts[i];
                            contactData->largeContactMask |= ( 1 << i );
                            contactData->contactValidMask |= ( 1 << i );
                            ctx->forcedLiftoffMask |= ( 1 << i );
                        }
                        else // ( triggerContact & ( 1 << i ) )
                        {
                            // Just mark as palm
                            contactData->largeContactMask |= ( 1 << i );
                        }
                    }
                }
            }
        }

        ctx->trackingContactMask &= ~( liftoffContacts | triggerContact );
    }

    if ( !HidLightZones_CanZoneActivate_Callback() )
    {
        ctx->nextPwmState = LightZoneState_AllOff;
    }


    if ( PWM_IsSequenceDone() && ( ctx->pwmState != ctx->nextPwmState ) )
    {
        uint8_t pwmGpio;
        bool runInReverse;

        switch ( ctx->nextPwmState )
        {
            default:
            case LightZoneState_AllOff:
                if ( ctx->pwmState == LightZoneState_LeftZone_On )
                {
                    pwmGpio = configRW->ZoneLeftGpioId;
                }
                else //LightZoneState_RightZone_On
                {
                    pwmGpio = configRW->ZoneRightGpioId;
                }

                runInReverse = true;
                ctx->pwmState = LightZoneState_AllOff;
                break;

            case LightZoneState_LeftZone_On:
                if ( ctx->pwmState == LightZoneState_AllOff )
                {
                    pwmGpio = configRW->ZoneLeftGpioId;
                    runInReverse = false;
                    ctx->pwmState = LightZoneState_LeftZone_On;
                }
                else //LightZoneState_RightZone_On
                {
                    pwmGpio = configRW->ZoneRightGpioId;
                    runInReverse = true;
                    ctx->pwmState = LightZoneState_AllOff;
                }
                break;

            case LightZoneState_RightZone_On:
                if ( ctx->pwmState == LightZoneState_AllOff )
                {
                    pwmGpio = configRW->ZoneRightGpioId;
                    runInReverse = false;
                    ctx->pwmState = LightZoneState_RightZone_On;
                }
                else //LightZoneState_LeftZone_On
                {
                    pwmGpio = configRW->ZoneLeftGpioId;
                    runInReverse = true;
                    ctx->pwmState = LightZoneState_AllOff;
                }
                break;
		}


        HidLightZones_StateChanged_Callback( ctx->pwmState );

		PWM_StartSequence( &configRW->lightUpSequence, pwmGpio, runInReverse );
	}


    return HID_NO_REPORT_RETURN_VALUE;
}

const Hid_InputFormatter_t  HidReports_LightZones = {
    .id = HID_Rep_ID_Touchpad,
    .inputReportMode = Hid_InputReportMode_All,
    .Formatter = HidReport_FormatReport
};
