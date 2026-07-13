#include <string.h>
#include <stdbool.h>
#include "Utils.h"
#include "HidHandler_SimpleGestures.h"

/*****  Helper functions  *****/


osStatus HidSimpleGestures_Init( const Config_HidHandler_SimpleGestures_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair )
{
    Config_HidHandler_SimpleGestures_NonPersist_t *projectAllocatedContext = ( Config_HidHandler_SimpleGestures_NonPersist_t *) configRO->configDataHeader.nonPersistData;
    
    if ( projectAllocatedContext == NULL )
    {
        return osErrorParameter;
    }

    memset( projectAllocatedContext, 0, sizeof( *projectAllocatedContext ) );

    formatterPair->context = (void *)configRO;
    formatterPair->handler = &HidReports_SimpleGestures;

    return osOK;
}

void HidSimpleGestures_EnableByMask( const Config_HidHandler_SimpleGestures_RO_t *configRO, uint32_t gestureMask )
{
    Config_HidHandler_SimpleGestures_NonPersist_t *ctx = ( Config_HidHandler_SimpleGestures_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    ctx->enableGestureMask |= gestureMask;
}

void HidSimpleGestures_DisableByMask( const Config_HidHandler_SimpleGestures_RO_t *configRO, uint32_t gestureMask )
{
    Config_HidHandler_SimpleGestures_NonPersist_t *ctx = ( Config_HidHandler_SimpleGestures_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    ctx->enableGestureMask &= ~gestureMask;
}


static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t unusedHidHwContext,
    Contacts_t  *contactData,
    uint8_t     *unusedOutputBuffer,
    uint16_t    *unusedBufferLength
)
{
    const Config_HidHandler_SimpleGestures_RO_t * configRO = ( const Config_HidHandler_SimpleGestures_RO_t * ) *hFormatterContext;
    Config_HidHandler_SimpleGestures_RW_t *configRW = ( Config_HidHandler_SimpleGestures_RW_t* ) configRO->configDataHeader.rwData;
    Config_HidHandler_SimpleGestures_NonPersist_t *ctx = ( Config_HidHandler_SimpleGestures_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    (void)unusedHidHwContext;
    (void)unusedOutputBuffer;
    (void)unusedBufferLength;

    uint8_t touchdownContacts = contactData->contactValidMask & ~( ctx->previousContactData.contactValidMask );
    uint8_t liftoffContacts = ~( contactData->contactValidMask ) & ctx->previousContactData.contactValidMask;

    uint16_t swipeAreaWidth = configRW->horzSwipeActiveArea.lowerRightCorner.x - configRW->horzSwipeActiveArea.upperLeftCorner.x;
    const float swipeBorderPercent = 0.15f;
    uint16_t swipeAreaBorder = (uint16_t)(swipeAreaWidth * swipeBorderPercent);

    for ( size_t f = 0; f < NUM_OF_TRACKABLE_CONTACTS; ++f )
    {
        uint8_t mask = 1 << f;
        ContactData_t data = contactData->contacts[f];

        if ( mask & touchdownContacts )
        {
            ctx->candidateGestureMask[f] = 0;

            if ( ctx->enableGestureMask & ( 1 << SimpleGestures_HorizontalSwipe ) )
            {
                // Check Horizontal swipe bounds
                if (ZoneHelper_Rect_IsPointInZone( &configRW->horzSwipeActiveArea, &data) )
                {
                    // Gesture must start in left or right third of active area
                    RectZone_t subZone = configRW->horzSwipeActiveArea;

                    subZone.upperLeftCorner.x += swipeAreaBorder;
                    subZone.lowerRightCorner.x -= swipeAreaBorder;

                    if ( !ZoneHelper_Rect_IsPointInZone( &subZone, &data ) )
                    {
                        ctx->candidateGestureMask[f] |= 1 << SimpleGestures_HorizontalSwipe;
                        ctx->touchdownData[f].point = data;
                        ctx->touchdownData[f].timestampUs = contactData->timestampUs;
                        ctx->maxOtherContacts[f] = ( uint8_t ) CountBits( ~mask & contactData->contactValidMask );
                    }
                }
            }
        }
        else if ( mask & contactData->contactValidMask )
        {
            if ( ctx->candidateGestureMask[f] & ( 1 << SimpleGestures_HorizontalSwipe ) )
            {
                if ( !ZoneHelper_Rect_IsPointInZone( &configRW->horzSwipeActiveArea, &data )
                     ||
                     ( contactData->timestampUs - ctx->touchdownData[f].timestampUs > configRW->horzSwipeMaxTimeMs * 1000u ) )
                {
                    ctx->candidateGestureMask[f] &= (uint32_t)~( 1 << SimpleGestures_HorizontalSwipe );
                }
                else
                {
                    uint8_t otherContactCount = ( uint8_t ) CountBits( ~mask & contactData->contactValidMask );
                    if ( otherContactCount > ctx->maxOtherContacts[f] )
                    {
                        ctx->maxOtherContacts[f] = otherContactCount;
                    }
                }
            }
        }
        else if ( mask & liftoffContacts )
        {
            if ( ctx->candidateGestureMask[f] & ( 1 << SimpleGestures_HorizontalSwipe ) )
            {
                //set bounding box to swipe area
                RectZone_t subZone = configRW->horzSwipeActiveArea;

				SimpleGesture_HorzSwipe_t gestureData = { 0 };
				uint8_t otherContactCount = ( uint8_t ) CountBits( ~mask & contactData->contactValidMask );



				if ( otherContactCount > ctx->maxOtherContacts[f] )
				{
					ctx->maxOtherContacts[f] = otherContactCount;
				}
				gestureData.data.maxOtherContacts = ctx->maxOtherContacts[f] & 0x0Fu;
				gestureData.data.remainingActiveContacts = otherContactCount & 0x0Fu;

				//Did contact touchdown on the right or left half of swipe area
				if ( ctx->touchdownData[f].point.x < (subZone.upperLeftCorner.x + subZone.lowerRightCorner.x ) / 2 )
				{
					// Shrink bounding box to right side
                    subZone.upperLeftCorner.x = subZone.lowerRightCorner.x - swipeAreaBorder;
					gestureData.data.isLeftToRight = 1;
				}
				else
				{
					// Shrink bounding box to left side
                    subZone.lowerRightCorner.x = subZone.upperLeftCorner.x + swipeAreaBorder;
					//gestureData.data.isLeftToRight = 0;
				}

				if (ZoneHelper_Rect_IsPointInZone( &subZone, &ctx->previousContactData.contacts[f] ) )
				{
					// Report Horizontal swipe
					SimpleGestures_HandleGestureComplete( SimpleGestures_HorizontalSwipe, gestureData.u32 );
				}
            }
        }
        else // Inactive contacts
        {

        }
    }

    ctx->previousContactData = *contactData;
    

    return HID_NO_REPORT_RETURN_VALUE;
}

const Hid_InputFormatter_t  HidReports_SimpleGestures = {
    .id = HID_Rep_ID_Touchpad,
    .inputReportMode = Hid_InputReportMode_All,
    .Formatter = HidReport_FormatReport
};

/*****  Helper functions  *****/
