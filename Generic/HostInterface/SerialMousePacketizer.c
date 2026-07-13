#include <stdint.h>
#include <string.h>
#include "CRQ_ButtonApi.h"
#include "FeedControl.h"
#include "CRQ_SerialClientApi.h"
#include "CRQ_TimestampApi.h"
#include "SerialMousePacketizer.h"

SerialMousePacketizerData_t SerialMousePacketizerData;

static uint8_t SendSerialBuffer( uint8_t* pBuffer, uint8_t Size );

void SerialMousePacketizer_Init( const Config_HidReports_Mouse_RO_t *mouseConfigRO, GenericMouseGestures_Reset_t mouseResetFunction, GenericMouseGestures_ProcessFrame_t mouseProcessFrameFunction )
{
    memset( &SerialMousePacketizerData, 0, sizeof( SerialMousePacketizerData ) );

    SerialMousePacketizerData.mouseResetFunc = mouseResetFunction;
    SerialMousePacketizerData.mouseProcessFunc = mouseProcessFrameFunction;
    SerialMousePacketizerData.mouseConfigRO = mouseConfigRO;

    SerialMousePacketizerData.doubleTapCounter = INT8_MAX;

    mouseResetFunction( SerialMousePacketizerData.mouseConfigRO->gestureSettings );

    FeedControl__Enable_PS2();
}

void SerialMousePacketizer_ProcessNewContacts( Contacts_t *contacts )
{
    uint8_t packet[4];
    uint8_t packet_length = 3;
    uint8_t buttons;

    if ( FeedControl__IsFeedEnabled_PS2() == false )
    {
        return;
    }

    SerialMousePacketizerData.mouseProcessFunc( contacts, &SerialMousePacketizerData.mouseData );

    buttons = ( uint8_t ) ( ( contacts->buttons & ( CRQ_ButtonLeft | CRQ_ButtonRight ) ) |
                            ( ( SerialMousePacketizerData.mouseData.PriButton ) ? CRQ_ButtonLeft : 0 ) |
                            ( ( SerialMousePacketizerData.mouseData.TapSingle ) ? CRQ_ButtonLeft : 0 ) |
                            ( ( SerialMousePacketizerData.mouseData.SecButton ) ? CRQ_ButtonRight : 0 ) |
                            ( ( SerialMousePacketizerData.mouseData.TapSingSec ) ? CRQ_ButtonRight : 0 ) );

    // Manage double tap gesture
    if ( ( SerialMousePacketizerData.doubleTapCounter <= SerialMousePacketizerData.mouseConfigRO->doubleTapHoldCount ) &&
         ( SerialMousePacketizerData.doubleTapCounter >= 0 ) )
    {
        // 2nd tap should be depressed
        buttons |= CRQ_ButtonLeft;
        ++( SerialMousePacketizerData.doubleTapCounter );
    }
    else if ( SerialMousePacketizerData.doubleTapCounter < 0 )
    {
        // 2nd tap should be up
        ++( SerialMousePacketizerData.doubleTapCounter );
    }
    else
    {
        // No existing double tap gesture
        // Check if we need to handle a double tap
        if ( SerialMousePacketizerData.mouseData.TapDouble )
        {
            SerialMousePacketizerData.doubleTapCounter = SerialMousePacketizerData.mouseConfigRO->doubleTapDelayCount;
            SerialMousePacketizerData.mouseData.TapDouble = false;
        }
    }

    if ( ( SerialMousePacketizerData.mouseData.xDeltaAccum == 0 ) &&
         ( SerialMousePacketizerData.mouseData.yDeltaAccum == 0 ) &&
         ( SerialMousePacketizerData.mouseData.xPanDeltaAccum == 0 ) &&
         ( SerialMousePacketizerData.mouseData.yPanDeltaAccum == 0 ) &&
         ( SerialMousePacketizerData.lastButtons == buttons ) )
    {
        // No Delta change. Just return.
        return;
    }

#if (SERIAL_HOST_PACKET_RATE_US > 0)
    uint32_t timestampUs = Cirque_GetTimestampUs();
    uint32_t timeSinceLastPacketUs = timestampUs - SerialMousePacketizerData.lastReportTimestampUs;

    // Report button status difference immediately. Movement only packets are rate limited.
    if ( ( SerialMousePacketizerData.lastButtons == buttons ) && (timeSinceLastPacketUs < SERIAL_HOST_PACKET_RATE_US ) )
    {
    	return;
    }
#endif

    SerialMousePacketizerData.lastButtons = buttons;

    // Make deltas unsigned so bitshift operations below don't sign extend
    uint8_t xDeltas = (uint8_t)SerialMousePacketizerData.mouseData.xDeltaAccum;
    uint8_t yDeltas = (uint8_t)SerialMousePacketizerData.mouseData.yDeltaAccum;

    // Invert deltas if needed
    uint8_t configFlags = ( ( Config_HidReports_Mouse_RW_t* ) ( SerialMousePacketizerData.mouseConfigRO->configDataHeader.rwData ) )->flags;
    if ( configFlags & MouseFlags_InvertX )
    {
        xDeltas = (uint8_t)(-((int8_t)xDeltas));
    }

    if ( configFlags & MouseFlags_InvertY )
    {
        yDeltas = (uint8_t)(-((int8_t)yDeltas));
    }

    // 7-bit packets
    packet[0] =
    	(1u << 6) | 											// Start Packet Indicator
        ( ( buttons & CRQ_ButtonLeft ) != 0 ? (1u << 5) : 0 ) | // Primary button (1 == pressed)
        ( ( buttons & CRQ_ButtonRight ) != 0 ? (1u << 4) : 0 ) |// Secondary button (1 == pressed)

		( ( yDeltas & 0xC0u) >> 4 ) | 							// Upper 2 bits of Y delta
		( ( xDeltas & 0xC0u) >> 6 ) | 							// Upper 2 bits of X delta
        0;
    packet[1] = xDeltas & 0x3F;									// Lower 6 bits of X delta
    packet[2] = yDeltas & 0x3F;									// Lower 6 bits of Y delta

    if ( 0 == SendSerialBuffer( packet, packet_length ) )
    {
        // Clear accumulators if data is sent
        SerialMousePacketizer_ClearAccumulators();

#if (SERIAL_HOST_PACKET_RATE_US > 0)
        SerialMousePacketizerData.lastReportTimestampUs = timestampUs;
#endif
    }
}

void SerialMousePacketizer_ClearAccumulators( void )
{
    SerialMousePacketizerData.mouseData.xDeltaAccum = 0;
    SerialMousePacketizerData.mouseData.yDeltaAccum = 0;
    SerialMousePacketizerData.mouseData.xPanDeltaAccum = 0;
    SerialMousePacketizerData.mouseData.yPanDeltaAccum = 0;
}

static uint8_t SendSerialBuffer( uint8_t* pBuffer, uint8_t Size )
{
	const uint8_t success = 0;
	const uint8_t failure = 1;

	CRQ_SerialClientFlags_t status = Cirque_SerialClient_SendBuffer(pBuffer, Size);

	if(status != CRQ_SerialClient_OK)
	{
		return failure;
	}

	return success;
}
