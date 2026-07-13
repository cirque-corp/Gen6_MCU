#include "HidReports_Mouse.h"
#include "Config_HidReports_Mouse.h"
#include "Utils.h"
#include "CRQ_ButtonApi.h"
#include "HidHandler_Keypad.h"

#include <string.h>

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#if (HID_REPORTS_MOUSE_PACKET_RATE_US > 0)
#include "CRQ_TimestampApi.h"
#endif

#ifndef GENERIC_MOUSE_GESTURE_POSTFIX_ID
#define GENERIC_MOUSE_GESTURE_POSTFIX_ID 3
#endif

#if (GENERIC_MOUSE_GESTURE_POSTFIX_ID == 2)
#define GENERIC_MOUSE_GESTURE_POSTFIX FullFeatured
#elif (GENERIC_MOUSE_GESTURE_POSTFIX_ID == 3)
#define GENERIC_MOUSE_GESTURE_POSTFIX NoTwoRest_NoPan_NoDrag
#elif (GENERIC_MOUSE_GESTURE_POSTFIX_ID == 4)
#define GENERIC_MOUSE_GESTURE_POSTFIX NoTwoRest_NoPan_NoMechButton
#elif (GENERIC_MOUSE_GESTURE_POSTFIX_ID == 5)
#define GENERIC_MOUSE_GESTURE_POSTFIX NoTwoRest_NoPan
#elif (GENERIC_MOUSE_GESTURE_POSTFIX_ID == 6)
#define GENERIC_MOUSE_GESTURE_POSTFIX NoTwoRest
#else
#error "Generic Mouse code not configured!"
#endif

#define MOUSE_GESTURE_RESET_NAME_HELPER(x) GenericMouseGestures_ ## x ## _Reset
#define MOUSE_GESTURE_RESET_NAME(RemovedFeatureString) MOUSE_GESTURE_RESET_NAME_HELPER(RemovedFeatureString)
#define MOUSE_GESTURE_RESET(context) MOUSE_GESTURE_RESET_NAME(GENERIC_MOUSE_GESTURE_POSTFIX) (context)

#define MOUSE_GESTURE_PROCESS_NAME_HELPER(x) GenericMouseGestures_ ## x ## _ProcessFrame
#define MOUSE_GESTURE_PROCESS_NAME(RemovedFeatureString) MOUSE_GESTURE_PROCESS_NAME_HELPER(RemovedFeatureString)
#define MOUSE_GESTURE_PROCESS(contactData, context) MOUSE_GESTURE_PROCESS_NAME(GENERIC_MOUSE_GESTURE_POSTFIX) (contactData, context)

static void ApplyDeltaAcceleration(int8_t * pXDeltaVal, int8_t * pYDeltaVal, Config_HidReports_Mouse_RO_t *configRO);
static void ScaleAndClipValue(int8_t * pVal, uint8_t scaler);

// Bit mask using CRQ_Button* flags recording what buttons were last made.
// This helps manage the use of the PendData function between two different users.
static uint8_t LastReportedButtons;

static const uint8_t VectorSquared[16] = {  0,   1,   4,   9,  16,  25,  36,  49,  64,  81, 100, 121, 144, 169, 196, 225};
//                                          0    1    2    3    4    5    6    7    8    9   10   11   12   13   14   15 

osStatus HidInputReport_Mouse_Init(const Config_HidReports_Mouse_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair)
{
    Config_HidReports_Mouse_NonPersist_t *nonPersist;

    if ((configRO == NULL) ||
        (configRO->configDataHeader.rwData == NULL) ||
        (configRO->configDataHeader.nonPersistData == NULL) ||
        (formatterPair == NULL))
    {
        return osErrorParameter;
    }

    formatterPair->context = (void*)configRO;
    formatterPair->handler = &HidReports_Mouse;

    nonPersist = (Config_HidReports_Mouse_NonPersist_t*)configRO->configDataHeader.nonPersistData;
    memset(nonPersist, 0, sizeof(*nonPersist));
    nonPersist->doubleTabCounter = INT8_MAX;
    LastReportedButtons = 0;

    MOUSE_GESTURE_RESET(configRO->gestureSettings);

    return osOK;
}

static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
)
{
    osStatus            status;
    uint8_t             buttons;
    uint8_t             configFlags;
    Config_HidReports_Mouse_RO_t    *configRO;
    Config_HidReports_Mouse_NonPersist_t *ctx;
    Contacts_t  		localContactData;
    GenericMouseGestures_Data_t localMouseData;

    if ( ( hFormatterContext == NULL ) ||
        ( contactData == NULL ) ||
         ( outputBuffer == NULL ) ||
         ( bufferLength == NULL ) ||
         ( *bufferLength < MOUSE_INPUT_REPORT_LENGTH ) )
    {
        return osErrorParameter;
    }

    configRO = ( Config_HidReports_Mouse_RO_t* ) ( *hFormatterContext );
    ctx = ( Config_HidReports_Mouse_NonPersist_t* ) ( configRO->configDataHeader.nonPersistData );


    configFlags = ( ( Config_HidReports_Mouse_RW_t* ) ( configRO->configDataHeader.rwData ) )->flags;


    // Process mouse gestures
    localContactData = *contactData;
    if ( configRO->bInvertYBeforeGestures != 0 )
    {
        uint16_t maxY = configRO->gestureSettings->sensorMaxY;
        uint16_t minY = configRO->gestureSettings->sensorMinY;
        for ( size_t finger = 0;
              finger < sizeof( localContactData.contacts ) / sizeof( localContactData.contacts[0] );
              ++finger )
        {
            if ( localContactData.contactValidMask & ( 1 << finger ) )
            {
                localContactData.contacts[finger].y = (uint16_t)( maxY - localContactData.contacts[finger].y ) + minY;
            }
        }
    }
    MOUSE_GESTURE_PROCESS( &localContactData, &ctx->mouseData );

    localMouseData = ctx->mouseData;

    // -128 is not allowed because when inverted, it stays the same
    if (localMouseData.xDeltaAccum == -128)
    {
        localMouseData.xDeltaAccum = -127;
    }
    if (localMouseData.yDeltaAccum == -128)
    {
        localMouseData.yDeltaAccum = -127;
    }
    if (localMouseData.xPanDeltaAccum == -128)
    {
        localMouseData.xPanDeltaAccum = -127;
    }
    if (localMouseData.yPanDeltaAccum == -128)
    {
        localMouseData.yPanDeltaAccum = -127;
    }

    // Invert deltas if needed
    if ( configFlags & MouseFlags_InvertX )
    {
        localMouseData.xDeltaAccum = -localMouseData.xDeltaAccum;
    }

    if ( configFlags & MouseFlags_InvertY )
    {
        localMouseData.yDeltaAccum = -localMouseData.yDeltaAccum;
    }

#if (HID_REPORTS_MOUSE_INCLUDE_HORIZONTAL_SCROLL == 1)
    if ( configFlags & MouseFlags_InvertHorzScroll )
    {
        localMouseData.xPanDeltaAccum = -localMouseData.xPanDeltaAccum;
    }
#endif

    if ( configFlags & MouseFlags_InvertScroll )
    {
        localMouseData.yPanDeltaAccum = -localMouseData.yPanDeltaAccum;
    }




    // Make sure to take into account the *_StickPointer variants of buttons (eg CRQ_ButtonLeft_StickPointer)
    buttons = ( uint8_t ) ( ( contactData->buttons & ( CRQ_ButtonLeft | CRQ_ButtonRight | CRQ_ButtonMiddle ) ) |
        ( ( ctx->mouseData.PriButton ) ? CRQ_ButtonLeft : 0 ) |
                            ( ( ctx->mouseData.TapSingle ) ? CRQ_ButtonLeft : 0 ) |
                            ( ( ctx->mouseData.SecButton ) ? CRQ_ButtonRight : 0 ) |
                            ( ( ctx->mouseData.TapSingSec ) ? CRQ_ButtonRight : 0 ) );

    // Manage double tap gesture
    if ( ( ctx->doubleTabCounter <= configRO->doubleTapHoldCount ) &&
        ( ctx->doubleTabCounter >= 0 ) )
    {
        // 2nd tap should be depressed
        buttons |= CRQ_ButtonLeft;
        ++( ctx->doubleTabCounter );
    }
    else if ( ctx->doubleTabCounter < 0 )
    {
        // 2nd tap should be up
        ++( ctx->doubleTabCounter );
    }
    else
    {
        // No existing double tap gesture
        // Check if we need to handle a double tap
        if ( ctx->mouseData.TapDouble &&
            ( ctx->doubleTabCounter > configRO->doubleTapHoldCount ) )
        {
            ctx->doubleTabCounter = configRO->doubleTapDelayCount;
            ctx->mouseData.TapDouble = false;
        }
    }

    if ( ( localMouseData.xDeltaAccum == 0 ) && ( localMouseData.yDeltaAccum == 0 ) && ( localMouseData.yPanDeltaAccum == 0 )
#if (HID_REPORTS_MOUSE_INCLUDE_HORIZONTAL_SCROLL == 1)
		&& ( localMouseData.xPanDeltaAccum == 0 )
#endif
#if (GENERIC_MOUSE_GESTURE_PINCH_ENABLE == 1)
		&& ( localMouseData.pinchDeltaAccum == 0 )
#endif
		&& ( ctx->lastButtons == buttons ) )
    {
        // No Delta change. Just return.
        return HID_NO_REPORT_RETURN_VALUE;
    }

    if ( configFlags & MouseFlags_DeltaAccelerationEnabled )
    {
        ApplyDeltaAcceleration( &localMouseData.xDeltaAccum, &localMouseData.yDeltaAccum, configRO );
    }

#if (HID_REPORTS_MOUSE_PACKET_RATE_US > 0)
    uint32_t timestampUs = Cirque_GetTimestampUs();
    uint32_t timeSinceLastPacketUs = timestampUs - ctx->lastPacketTimestampUs;

    // Report button status difference immediately. Movement only packets are rate limited.
    if ( ( ctx->lastButtons == buttons ) && (timeSinceLastPacketUs < HID_REPORTS_MOUSE_PACKET_RATE_US ) )
    {
    	return HID_NO_REPORT_RETURN_VALUE; // Return but don't pend a report or clear deltas
    }
#endif

    ctx->lastButtons = buttons;

    status = HidReports_Mouse_PendReport( hidHwContext, &localMouseData, buttons, ( CRQ_ButtonLeft | CRQ_ButtonRight | CRQ_ButtonMiddle ) );

    if ( status == osOK )
    {
        status = HID_NO_REPORT_RETURN_VALUE;    // Report no return value because this function is calling PendData itself.
		
		// Clear Deltas once they are used
        ctx->mouseData.xDeltaAccum = 0;
        ctx->mouseData.yDeltaAccum = 0;
        ctx->mouseData.xPanDeltaAccum = 0;
        ctx->mouseData.yPanDeltaAccum = 0;
        ctx->mouseData.pinchDeltaAccum = 0;

#if (HID_REPORTS_MOUSE_PACKET_RATE_US > 0)
        ctx->lastPacketTimestampUs = timestampUs;
#endif
    }

    return status;
}

osStatus HidReports_Mouse_PendReport(
    CRQ_HidHw_t hidHwContext,
    const GenericMouseGestures_Data_t *mouseData,
    uint8_t cirqueButtonMask, // Mask of buttons the caller is reporting state of
    uint8_t buttonControlMask // Mask of buttons the caller is in control of
    )
{
    if ( Cirque_HidHw->GetPendSize( hidHwContext ) >= MOUSE_INPUT_REPORT_LENGTH )
    {
        uint8_t         buffer[MOUSE_INPUT_REPORT_LENGTH];
        Hid_Report_t    *report = ( Hid_Report_t* ) buffer;
        uint8_t         reportedButtons = (uint8_t)(( buttonControlMask & cirqueButtonMask ) | ( ~buttonControlMask & LastReportedButtons ));

        LastReportedButtons = reportedButtons;

        report->length_LittleEndian = STORE_LITTLE_ENDIAN_16( MOUSE_INPUT_REPORT_LENGTH );
        report->id = HID_Rep_ID_Mouse;
        // Downshift button masks to put the stick versions of Left, Right, and Middle where the Mouse report expects them to be.
        report->data[0] = ( ( reportedButtons >> 3 ) | ( reportedButtons ) ) & ( CRQ_ButtonLeft | CRQ_ButtonRight | CRQ_ButtonMiddle ); // Buttons. only 1-3 are defined in the report descriptor
        report->data[1] = ( uint8_t ) mouseData->xDeltaAccum;      // X Delta
        report->data[2] = ( uint8_t ) mouseData->yDeltaAccum;      // Y Delta
        report->data[3] = ( uint8_t ) mouseData->yPanDeltaAccum;   // Y Pan Delta
#if (HID_REPORTS_MOUSE_INCLUDE_HORIZONTAL_SCROLL == 1)
        report->data[4] = ( uint8_t ) mouseData->xPanDeltaAccum;   // X Pan Delta
#endif

#if (GENERIC_MOUSE_GESTURE_PINCH_ENABLE == 1)
        uint8_t         keypad_data_buffer[KEYPAD_INPUT_REPORT_SIZE];
        Hid_Report_t    *keypad_report = ( Hid_Report_t* ) keypad_data_buffer;

        keypad_report->length_LittleEndian = STORE_LITTLE_ENDIAN_16(KEYPAD_INPUT_REPORT_SIZE);
        keypad_report->id = HID_Rep_ID_Keyboard;

        keypad_report->data[1] = 0;
        keypad_report->data[2] = 0;

        if(mouseData->pinchDeltaAccum) {
            // overwrite vertical scroll
            report->data[3] = ( uint8_t ) mouseData->pinchDeltaAccum;
            // mark left ctrl as pressed
            keypad_report->data[0] = KEY_MOD_LCTRL;

            char message[20];
            sprintf(message, "pinch: %ld\n", (int32_t)mouseData->pinchDeltaAccum);
            Cirque_DebugOutApi_UART_Functions.SendString((int8_t*)message);

            // Key press
            Cirque_HidHw->PendData( hidHwContext, KEYPAD_INPUT_REPORT_SIZE, (uint8_t*)keypad_report );
        }
#endif

        osStatus result = Cirque_HidHw->PendData( hidHwContext, MOUSE_INPUT_REPORT_LENGTH, (uint8_t*) report );

#if (GENERIC_MOUSE_GESTURE_PINCH_ENABLE == 1)

        if(mouseData->pinchDeltaAccum) {
            // mark left ctrl as released
            keypad_report->data[0] = 0;

            // Key release
            Cirque_HidHw->PendData( hidHwContext, KEYPAD_INPUT_REPORT_SIZE, (uint8_t*) keypad_report );
        }
#endif

        return result;
    }
    else
    {
        return osErrorNoMemory;
    }
}

const Hid_InputFormatter_t   HidReports_Mouse = {
    .id = HID_Rep_ID_Mouse,
    .inputReportMode = Hid_InputReportMode_Relative,
    .Formatter = HidReport_FormatReport
};




//  This algorithm calculates an approximation of the vector magnitude, based on the x and y deltas.
static void ApplyDeltaAcceleration(int8_t * pXDeltaVal, int8_t * pYDeltaVal, Config_HidReports_Mouse_RO_t *configRO)
{
    int32_t     stemp16;
    uint32_t    temp8;

    // Sum the squares to obtain the magnitude of the vector.  vector = sqr(x**2 + y**2)
    stemp16 = ((int32_t)*pXDeltaVal * (int32_t)*pXDeltaVal)
        + ((int32_t)*pYDeltaVal * (int32_t)*pYDeltaVal);

    // Locate the closest integer vector for this sum of squares
    // (This rounds up to the next integer vector, increasing the acceleration)
    for (temp8 = 0; temp8 < sizeof(VectorSquared); temp8++)
    {
        if (stemp16 <= VectorSquared[temp8])
            break;
    }

    // clip index to valid range
    if (temp8 >= sizeof(VectorSquared))
        temp8 = sizeof(VectorSquared)-1;

    // get delta scaler numerator
    temp8 = configRO->accelerationTable[temp8];

    // Accelerate X and Y Deltas
    ScaleAndClipValue(pXDeltaVal, (uint8_t)temp8);
    ScaleAndClipValue(pYDeltaVal, (uint8_t)temp8);
}

static void ScaleAndClipValue(int8_t * pVal, uint8_t scaler) {
    int32_t     stemp16;
    uint32_t    ustemp16;

    stemp16 = (int32_t)* pVal;
    stemp16 *= (int32_t)scaler;

    // now adjusted so shift instead of divide (effectively / 64)

    if (stemp16 < 0) {
        ustemp16 = (uint32_t)(-stemp16);
        ustemp16 >>= 6;
        if (ustemp16 > 127) {
            stemp16 = -127;
        }
        else {
            // probably more correct this way
            stemp16 = (-((int32_t)ustemp16));
        }
    }
    else {
        ustemp16 = (uint16_t)stemp16;
        ustemp16 >>= 6;
        if (ustemp16 > 127) {
            stemp16 = 127;
        }
        else {
            stemp16 = (int16_t)ustemp16;
        }
    }

    *pVal = (int8_t)stemp16;
    return;
}
