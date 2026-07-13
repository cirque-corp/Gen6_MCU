/* Just to test how many compile failure needs to be fixed
 * HapticService.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#if ((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 3))

#include "QuickMeasView.h"
#include "CRQ_DebugOutApi.h"
#include "Config_QuickMeasView.h"

#define DURATION_FOR_INIT				10000
#define DURATION_FOR_GET_FORCE			10000
#define DURATION_FOR_ZONE_CONTACT_DATA 9000
#define DURATION_FOR_PARSING_PACKET    700
#define TIMEOUT_WINDOW 				   500
#define DURATION_TIMEOUT 	   60000
#define MIDDLE_X               (DESCRIPTOR_LOGICAL_SAME_AS_SCALE_PARAMETER_X / 2)

static uint8_t FeedBackLevelForHaptic = 0x03;

#include <string.h>
#include <stdint.h>
#include "ProjectConfig.h"

#include "HidHandler_PTP.h"
#include "DebugGPIO.h"
#if (AFE_OLYMPUS_VER < 102)
#include "olympus_1p0.h"
#else
#include "olympus_1p2.h"
#endif

#include "CRQ_ButtonApi.h"

#include "CRQ_TimestampApi.h"
#include "CRQ_DelayCallbackApi.h"

#include "HapticAPI.h"
#include "HidHandler_HapticInterface.h"
#include "Utils.h"
#include "PlatformFunctions.h"
#include "HidHandler_PTP.h"

#include "HapticService.h"

#include "I2cMasterHw.h"
#include "PowerManager.h"
#include "HapticCommunication.h"

#include "FeedControl.h"

#include "Lenovo_3HBDynamicPalm.h"

#include "Utils.h"


#if 0
#include "CRQ_DebugOutApi_UART.h"
#define DEBUG_SEND_BYTE(x) Cirque_DebugOutApi_UART_Functions.SendByte(x)
#define DEBUG_SEND_BYTE_BUF(ptr,len) Cirque_DebugOutApi_UART_Functions.SendByteBuffer(ptr,len)
#else
#define DEBUG_SEND_BYTE(x)
#define DEBUG_SEND_BYTE_BUF(ptr,len)
#endif

//4 bytes are  for framing bytes and checksum
#define MAX_PACKET_SIZE (HAPTIC_CMD_MAX_SIZE + 4)

#define NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT 3
HapticPayloadFormat HapticApiPayload;
uint8_t PayloadLength;
uint8_t HapticService_NDT_ApiResponse[100];
uint8_t HapticApiPassthruResponse[80];
uint8_t HapticApiPassthruResponseLen;
bool newResponseReady;
static uint32_t timeCommandSent = 0;
static uint32_t timeInitStarted = 0;
uint8_t g_sequenceNumber = 0;
event_field_t responseEvents;
union zoneTouch_u zoneTouchPayload;
bool readFirmwareVersionRequired = false;
bool sendDefaultIntensity = false;
static uint8_t clickPadEvent = 0;
bool getComputedHapticForce = false;
bool getClickEvent = false;
uint32_t timeClickEventSent = 0;
static uint8_t playCommandParameter[3] = {0};

typedef enum ContactInitialPalmState_t
{
    ContactPalmState_NoContacts,
    ContactPalmState_NewContact,
    ContactPalmState_MatureContact,
} ContactInitialPalmState_t;

typedef struct ContactTracking_t
{
    ContactInitialPalmState_t state;
    uint32_t newContactTimestamp;
} ContactTracking_t;

static ContactTracking_t ContactTrackingData = {0};
static const uint32_t MatureContactTime_ms = 40u * 1000u; //PTP standard is 50ms, palm status must be decided by this time.

/*static*/HapticStatus g_status = { .composite = 0, };

HapticConfigType HapticConfig;
WindowsConfigType windowsConfig;

//static bool passthroughResponseReady = false;//used by HID interface to send input report
//static void SetPassthroughFlag();

bool windowsHapticEnable;

command_payload_read_click_configuration_t clickConfiguration;
command_payload_read_fw_version_t firmwareVersion;
command_payload_get_waveform_count_t waveformCount;

command_payload_get_waveform_count_t * responseWaveformCount;
command_payload_read_fw_version_t * responseFwVersion;
command_payload_read_click_configuration_t * responseClickConfig;

extern const Lenovo_3HBDynamicPalmZones_t LenovoDynamicPalmZones;
extern const uint16_t logicalCounts_MaxTapMove;

bool ParseResponse();

static void SendFrame(uint8_t *payload, uint16_t payloadLength,
        uint8_t* responseBuffer, uint8_t payloadLen);
static void SendResetCommand(uint8_t mask);
static void SendGetComputedForceCmd();
static void SendGetEventCmd();
static void SendPlayCmd(command_payload_play_t playPayload);
static void SendConfigurePressForce(uint16_t pressForce);
static void SendConfigurePressIntensity();
static void SendConfigureReleaseForce(uint16_t releaseForce);
static void SendReadClickConfiguration();
static void SendReadFirmwareVerion();
static void SendPassthroughData(uint8_t *data, uint16_t length);
#if (HAPTIC_REPORT_X_Y_TOUCH == 1)
static void SendContactsEvent(ContactInfo *contacts, uint8_t count);
#endif //(HAPTIC_REPORT_X_Y_TOUCH == 1)
static void ProcessSetFeature_Sleep(uint8_t mask);
static void SendConfigureButtonForce(uint16_t buttonForce);
static void SendConfigureButtonReleaseForce(uint16_t buttonForce);
static void SendZoneContactData(Contacts_t* contacts);
static void SendGetClickEventCmd();
static void SendReadContactResponse(uint8_t PayloadLength);

static uint8_t ReadPayloadLenth = 0;
static void SetReadPayloadLenth(uint8_t PayloadLength);
static uint8_t ReturnReadPayloadLength();

static bool verifyResponsePayload(char * responseBuffer);
static bool verifyResponseHeader(HapticPayloadFormat *outgoingPayload,
        HapticPayloadFormat* responseHeader);

///HID FeatureReport SetFeatures///////////////////////////////////////////////
static void ProcessSetFeature_Play(uint8_t *data);

static bool PreviousFrameHBMiddleZoneState = false;

static void setComingDataFlagFromApp(uint8_t value);
static uint8_t getComingDataFalgFromApp();

// This function is used to set the current case for connecting with the pass through
// The pass through from the app only needs to call this funcion, and the reset of the case will be done accordingly.
// All of these four cases can be referenced to the defined enum in the HapticService.h file
static HapticTouch_RegionEnable_case HapticRegionCase;
static void SetHapticButtonAreaCase(uint8_t input)
{
    //magic numbers coorespond to outputs of app for touchpad/button toggle combinations
    HapticTouch_RegionEnable_case caseNumber;
    if (input == 0x00)
    {
        caseNumber = HapticEnableRegion_case_four;
        HapticConfig.zoneToggle.leftButton = 0;
        HapticConfig.zoneToggle.rightButton = 0;
        HapticConfig.zoneToggle.middleButton = 0;
        HapticConfig.zoneToggle.padArea = 0;
        Lenovo_3HBDynamicPalm_ButtonState(false);
        Lenovo_3HBDynamicPalm_TouchpadState(false);
    }
    else if (input == 0x0E)
    {
        caseNumber = HapticEnableRegion_case_three;
        HapticConfig.zoneToggle.leftButton = 1;
        HapticConfig.zoneToggle.rightButton = 1;
        HapticConfig.zoneToggle.middleButton = 1;
        HapticConfig.zoneToggle.padArea = 0;
        Lenovo_3HBDynamicPalm_ButtonState(true);
        Lenovo_3HBDynamicPalm_TouchpadState(false);
    }
    else if (input == 0x01)
    {
        caseNumber = HapticEnableRegion_case_two;
        HapticConfig.zoneToggle.leftButton = 0;
        HapticConfig.zoneToggle.rightButton = 0;
        HapticConfig.zoneToggle.middleButton = 0;
        HapticConfig.zoneToggle.padArea = 1;
        Lenovo_3HBDynamicPalm_ButtonState(false);
        Lenovo_3HBDynamicPalm_TouchpadState(true);
    }
    else if (input == 0x0F)
    {
        caseNumber = HapticEnableRegion_case_one;
        HapticConfig.zoneToggle.leftButton = 1;
        HapticConfig.zoneToggle.rightButton = 1;
        HapticConfig.zoneToggle.middleButton = 1;
        HapticConfig.zoneToggle.padArea = 1;
        Lenovo_3HBDynamicPalm_ButtonState(true);
        Lenovo_3HBDynamicPalm_TouchpadState(true);
    }
    else
    {
        caseNumber = HapticEnableRegion_case_one;
        HapticConfig.zoneToggle.leftButton = 1;
        HapticConfig.zoneToggle.rightButton = 1;
        HapticConfig.zoneToggle.middleButton = 1;
        HapticConfig.zoneToggle.padArea = 1;
        Lenovo_3HBDynamicPalm_ButtonState(true);
        Lenovo_3HBDynamicPalm_TouchpadState(true);
    }
    HapticRegionCase = caseNumber;
}
// This function is return the current case
static HapticTouch_RegionEnable_case GetHapticButtonAreaCase()
{
    return HapticRegionCase;
}

static uint16_t GUIForceChangingValue = 75; // Default is 75
static uint16_t previousGUIForceChangingValue;

void passExpDXYtoHaptic(uint16_t tempData)
{
    GUIForceChangingValue = tempData;

}

static bool ActivateButtonPress;
static void SetActiveButtonPressCondition(bool currentButtonCondition)
{
    ActivateButtonPress = currentButtonCondition;
}

static bool GetActiveButtonPressCondition()
{
    return ActivateButtonPress;
}

//static uint8_t turnOffButtonCounter = 0;

#if (HAPTIC_REPORT_X_Y_TOUCH == 1)
static void computeContactSize(uint8_t electrodeCount_Q3, uint8_t *xArea,
        uint8_t *yArea)
{
    uint16_t computedXArea_mm_Q1 = 0;
    uint16_t computedYArea_mm_Q1 = 0;

    // Convert from Q5.3 electrode count to millimeters_Q1 (12.0mm, 12.5mm, 13.0mm, etc)
    computedXArea_mm_Q1 = (electrodeCount_Q3 * PHYSICAL_X_TENTHS_OF_MM_PER_CELL / 10) >> 2;
    computedYArea_mm_Q1 = (electrodeCount_Q3 * PHYSICAL_Y_TENTHS_OF_MM_PER_CELL / 10) >> 2;

    if (computedXArea_mm_Q1 > 255)
    {
        *xArea = 255;
    }
    else
    {
        *xArea = computedXArea_mm_Q1;
    }
    if (computedYArea_mm_Q1 > 255)
    {
        *yArea = 255;
    }
    {
        *yArea = computedYArea_mm_Q1;
    }
}
#endif //(HAPTIC_REPORT_X_Y_TOUCH == 1)

#ifdef  TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
static void SendZoneContactsEvent(struct zoneTouch_t *contactinfo,
        struct zoneTouch_t *fingerPalminfo)
#else
static void SendZoneContactsEvent(struct zoneTouch_t *contactinfo)
#endif
{
    uint16_t cmd_length;
    union zoneTouch_u touchInfo;
    touchInfo.bits = *contactinfo;

#ifdef  TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
    union zoneTouch_u fingerInfo;
    fingerInfo.bits = fingerPalminfo[0];

    union zoneTouch_u palmInfo;
    palmInfo.bits = fingerPalminfo[1];
#endif

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_event_zone_touch;
#ifdef  TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
    HapticApiPayload.header.payloadLength_BE[0] = 3;
#else
    HapticApiPayload.header.payloadLength_BE[0] = 1;
#endif
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    HapticApiPayload.payload[0] = touchInfo.byte;

#ifdef  TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
    HapticApiPayload.payload[1] = fingerInfo.byte;
    HapticApiPayload.payload[2] = palmInfo.byte;
#endif

#ifdef  TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
    cmd_length = sizeof(HapticPayloadHeader)
            + sizeof(command_payload_configure_press_force_t) + 1;
#else
    cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_press_force_t);
#endif

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)
    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
    SetReadPayloadLenth(6);
#else
    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
#endif

}
static void SendDragEvent(bool dragActive)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_event_contact_drag;
    HapticApiPayload.header.payloadLength_BE[0] = 1;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    HapticApiPayload.payload[0] = dragActive ? 1 : 0;

    cmd_length = sizeof(HapticPayloadHeader) + sizeof(uint8_t);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
}
static void SendZoneContactData(Contacts_t* contacts)
{

    // boundary parameter: y <1300 ---> enter pad zone
    // left    button: x> 1700 , y>1300
    // middle  button: 1200=<x<=1700 , y>1300
    // right   button: x<1200          y>1300

    HapticTouch_RegionEnable_case currentHapticRegionCase =
            GetHapticButtonAreaCase();

    struct zoneTouch_t contactinfo = {0};

#ifdef TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
    struct zoneTouch_t fingerPalmSideinfo[2] = {0};
#endif

    uint8_t i;
    bool reportTruePalmState = true;

    {
        if(contacts->contactValidMask == 0)
        {
            ContactTrackingData.state = ContactPalmState_NoContacts;
        }

        switch(ContactTrackingData.state)
        {
        case ContactPalmState_NoContacts:
            if(contacts->contactValidMask != 0)
            {
                ContactTrackingData.state = ContactPalmState_NewContact;
                ContactTrackingData.newContactTimestamp = contacts->timestampUs;
            }
            break;

        case ContactPalmState_NewContact:
            if((contacts->timestampUs - ContactTrackingData.newContactTimestamp) >= MatureContactTime_ms)
            {
                ContactTrackingData.state = ContactPalmState_MatureContact;
            }
            break;

        case ContactPalmState_MatureContact:
            break;
        }

        if(ContactTrackingData.state == ContactPalmState_MatureContact)
        {
            reportTruePalmState = true;
        }
        else
        {
            reportTruePalmState = false;
        }
    }

    // Check if Olympus is sending contact reports to PTP, is Windows touchpad setting on / off
    if (HidPTP_GetEnableContactReport())
    {
        uint8_t touchAreaContactsMask = Lenovo_3HBDynamicPalm_GetTouchAreaContacts();
        uint8_t palmMask = contacts->largeContactMask & contacts->contactValidMask;
        uint8_t fingerMask = ~contacts->largeContactMask & contacts->contactValidMask;

        if(reportTruePalmState == false)
        {
            palmMask |= fingerMask;
            fingerMask = 0;
        }

        if (currentHapticRegionCase != HapticEnableRegion_case_four)
        {    // The first two bits are set to the configuration
            contactinfo.configureMode = currentHapticRegionCase;
        }
        else
        { // When the case 4 happens, it's still case 2, but don't send anything to the haptic ic
            contactinfo.configureMode = HapticEnableRegion_case_two;
        }

        if (palmMask != 0)
        {
            contactinfo.palmClick = 1;
        }
        else
        {
            contactinfo.palmClick = 0;
        }

        if (fingerMask != 0)
        {
            contactinfo.fingerClick = 1;
        }
        else
        {
            contactinfo.fingerClick = 0;
        }

        //Count number of contacts and record their info. Set most significant bit of touch identifier to 1 if palm.
        for (i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
        {

            if ((contacts->contactValidMask & (1 << i)) > 0)
            {

                static int16_t sendpacket[6];

                sendpacket[0] = contacts->contacts[i].x;
                sendpacket[1] = 100;
                //    sendpacket[2]= contacts->contactValidMask;

                if (QMV_IS_ENABLED(QMV_contacts))
                {
                    QuickMeasView_SendMeasPacket( QMV_contacts, 0xC123, 6, 1,
                            sendpacket);
                }

#ifdef TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE

                uint32_t CheckFinger = fingerMask & (1 << i);
                uint32_t CheckPalm = palmMask & (1 << i);

                /*   sendpacket[0]= CheckFinger;
                 sendpacket[1]= contacts->largeContactMask;
                 sendpacket[2]= contacts->contactValidMask;


                 if ( QMV_IS_ENABLED( QMV_contacts ) )
                 {
                 QuickMeasView_SendMeasPacket( QMV_contacts, 0xC123, 6, 1,  sendpacket );
                 }*/

                if (CheckFinger != 0)
                {

                    if (contacts->contacts[i].x < MIDDLE_X)
                    {
                        fingerPalmSideinfo[0].middleButton = 1;
                    }
                    else
                    {
                        fingerPalmSideinfo[0].rightButton = 1;
                    }

                }

                if (CheckPalm != 0)
                {
                    if (contacts->contacts[i].x < MIDDLE_X)
                    {
                        fingerPalmSideinfo[1].middleButton = 1;
                    }
                    else
                    {
                        fingerPalmSideinfo[1].rightButton = 1;
                    }

                }

#endif

                if (currentHapticRegionCase == HapticEnableRegion_case_two)
                {
                    contactinfo.padArea = 1;  // only report pad area
                }
                else
                {
                    //touchpad area
                    // Contact centroid and height extent must leave the button area
                    //if ((int32_t)((int32_t)contacts->contacts[i].y - (int32_t)(contacts->dimensions[i].height / 2u)) >= HAPTIC_ZONE_TOUCH_PAD_AREA)
                    //&& HapticConfig.zoneToggle.padArea == 1)
                    if ((touchAreaContactsMask & (1 << i)) != 0)
                    {
                        contactinfo.padArea = 1;
                    }

                }

// This code implies that only when case 1 and case 3 should come up here.
// When case 2 happens, only the pad area should be reported
                if ( ((touchAreaContactsMask & (1 << i)) == 0)
                    &&
                    (
                        currentHapticRegionCase == HapticEnableRegion_case_one
                        ||
                        currentHapticRegionCase == HapticEnableRegion_case_three
                    )
                )
                {
                    uint32_t buttonMask = ZoneHelper_Quad_BitmaskOfAllContainingZones(
                                HapticButtonZones,
                                sizeof(HapticButtonZones)/sizeof(HapticButtonZones[0]),
                                &contacts->contacts[i]);

                    if(buttonMask == 0)
                    {
                        // Try extending the contact's Y coordinate up if the height allows
                        ContactData_t extendedContact = contacts->contacts[i];
                        uint16_t upperHalfOfHeight = contacts->dimensions[i].height / 2u;

                        // Check to make sure we don't set y to less than 0
                        if(extendedContact.y >= upperHalfOfHeight)
                        {
                            extendedContact.y -= upperHalfOfHeight;
                        }
                        else
                        {
                            extendedContact.y = 0;
                        }

                        if(extendedContact.y < HAPTIC_ZONE_TOUCH_PAD_AREA)
                        {
                            buttonMask = ZoneHelper_Quad_BitmaskOfAllContainingZones(
                                            HapticButtonZones,
                                            sizeof(HapticButtonZones)/sizeof(HapticButtonZones[0]),
                                            &extendedContact);
                        }
                    }

                    uint32_t MainButtonAreaMask = (1 << HBLeft) | (1 << HBMiddle) | (1 << HBRight);

                    // If previous frame had middle button set and this contact is also in
                    // the Extended Middle button area, keep reporting it as middle.
                    if(PreviousFrameHBMiddleZoneState && (buttonMask & (1 << HBMiddleExtended)))
                    {
                        contactinfo.middleButton = 1;
                    }
                    else
                    {
                        switch(buttonMask & MainButtonAreaMask)
                        {
                        case 1 << HBLeft:    contactinfo.leftButton = 1;     break;
                        case 1 << HBMiddle:  contactinfo.middleButton = 1;   break;
                        case 1 << HBRight:   contactinfo.rightButton = 1;    break;
                        default: break;
                        }
                    }
                }
            }
        }

        // If this is the 4th case, makes everything to be 0.
        // This won't trigger vibration nor the haptic button response
        if (currentHapticRegionCase == HapticEnableRegion_case_four)
        {
            contactinfo.palmClick = 0;
            contactinfo.fingerClick = 0;
            contactinfo.padArea = 0;
            contactinfo.rightButton = 0;
            contactinfo.middleButton = 0;
            contactinfo.leftButton = 0;
        }

        PreviousFrameHBMiddleZoneState = contactinfo.middleButton ? true : false;

#ifdef   TEST_ADD_TWO_EXTRA_BYTES_SAVING_FINGER_PALM_SIDE
        SendZoneContactsEvent(&contactinfo, fingerPalmSideinfo);
#else
        SendZoneContactsEvent(&contactinfo);
#endif

    }

}

#if (HAPTIC_REPORT_X_Y_TOUCH == 1)
static void SendContactData(Contacts_t* contacts)
{
    ContactInfo contactinfo[NUM_OF_TRACKABLE_CONTACTS];
    uint8_t i;
    static bool prevMouseMode = false;
    // Check if Olympus is sending contact reports to PTP, is Windows touchpad setting on / off
    if (HidPTP_GetEnableContactReport())
    {
//		//I2cMaster_SendDebugPacket(0x45);
//		if(g_status.hapticDisabled)
//		{
//			g_status.hapticDisabled = 0;
//		}
        //Count number of contacts and record their info. Set most significant bit of touch identifier to 1 if palm.
        for (i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
        {

            contactinfo[i].contactId.contactIdBits = i;
            contactinfo[i].contactId.tip = contacts->contactValidMask >> i;
            contactinfo[i].contactId.palm = contacts->largeContactMask >> i;
            BE_set_u16(contactinfo[i].x_BE, contacts->contacts[i].x);
            BE_set_u16(contactinfo[i].y_BE, contacts->contacts[i].y);

            computeContactSize(contacts->contactArea[i], &contactinfo[i].x_Size,
                    &contactinfo[i].y_Size);

        }

        //If touchpad in mouse mode, enable haptic test mode to remove delay for belt calibration
        bool ismouseMode = FeedControl__IsFeedTypeRelative_ActiveInterface(); //relative == mouse, absolute == PTP

        if (ismouseMode != prevMouseMode)
        {
            g_status.test_mode_pending = 1;
            prevMouseMode = ismouseMode;
        }

        SendContactsEvent(contactinfo, NUM_OF_TRACKABLE_CONTACTS);

    }

}
#endif //(HAPTIC_REPORT_X_Y_TOUCH == 1)

static uint8_t stateMachineCurrentState = HapticEvent_Idle;
static uint32_t initTimestampUs = 0;
bool CountInitTimeflag = true;

void HapticService_NDT_Init(void)
{
    HapticCommunication_I2C_Init();

    windowsConfig.feedback = DEFAULT_FEEDBACK;
    windowsHapticEnable = true;

    memset(&HapticConfig, 0, sizeof(HapticConfig));
    HapticConfig.clickConfig.pressForce = DETAULT_PRESS_RELEASE_FORCE;
    HapticConfig.clickConfig.pressIntensity = windowsConfig.feedback
            / FEEDBACK_DIVIDER;
    HapticConfig.clickConfig.pressWaveform = DEFAULT_WAVEFORM;
    HapticConfig.clickConfig.releaseForce = DETAULT_PRESS_RELEASE_FORCE;
    HapticConfig.clickConfig.releaseIntensity =
            HapticConfig.clickConfig.pressIntensity;
    HapticConfig.clickConfig.releaseWaveform = DEFAULT_WAVEFORM;

    newResponseReady = false;

    previousGUIForceChangingValue = GUIForceChangingValue;

    SetActiveButtonPressCondition(false);

    HapticConfig.zoneToggle.padArea = 1;
    HapticConfig.zoneToggle.rightButton = 1;
    HapticConfig.zoneToggle.middleButton = 1;
    HapticConfig.zoneToggle.leftButton = 1;

    //init haptic buttons.

    uint32_t interruptStatus = Platform_DisableInterrupts();

    _GPIO.OE |= 1 << HAPTIC_ZONE_LEFT_BUTTON_GPIO;
    _GPIO.OE |= 1 << HAPTIC_ZONE_MIDDLE_BUTTON_GPIO;
    _GPIO.OE |= 1 << HAPTIC_ZONE_RIGHT_BUTTON_GPIO;

    Platform_EnableInterrupts(interruptStatus);

    WindowsHaptic_RegisterCallbacks(HapticService_NDT_ProcessWindowsHIDGetFeature,
            HapticService_NDT_ProcessWindowsHIDSetFeature);

    FeedBackLevelForHaptic = 0x04;

    setComingDataFlagFromApp(haptic_api_command_no_command);

    //HapticTouch_RegionEnable_case InitCase =HapticEnableRegion_case_one;
    SetHapticButtonAreaCase(0x0F); // This command set the configuration as the default one:
    //SetHapticButtonAreaCase(0x0E); // This command set the configuration as the default one:

    stateMachineCurrentState = HapticEvent_Init;
    initTimestampUs = Cirque_GetTimestampUs();

    Lenovo_3HBDynamicPalm_Init(&LenovoDynamicPalmZones, logicalCounts_MaxTapMove);
}

static uint8_t getForceCounter = 0;

static uint8_t PrevValidMask = 0;
static ContactData_t PrevContacts[NUM_OF_TRACKABLE_CONTACTS] = {0};
static bool SendDragEngage = false;
static bool SendDragDisengage = false;
static enum DragDetectState_t {
    DragState_Inactive,
    DragState_ButtonActive_CheckForMovement,
    DragState_Active,
} CurrentDragState = DragState_Inactive;

static void ProcessDragDetection(Contacts_t *contact)
{
    // Advance state
    switch(CurrentDragState)
    {
    case DragState_Inactive:
        if((contact->buttons != 0) && (contact->contactValidMask != 0))
        {
            // Record snapshot of contact locations when button was clicked
            PrevValidMask = contact->contactValidMask;

            for(int i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
            {
                if(PrevValidMask & (1 << i))
                {
                    // record starting locations
                    PrevContacts[i] = contact->contacts[i];
                }
            }

            CurrentDragState = DragState_ButtonActive_CheckForMovement;
        }
        break;

    case DragState_ButtonActive_CheckForMovement:
        if((contact->buttons == 0) || (contact->contactValidMask == 0))
        {
            CurrentDragState = DragState_Inactive;
        }
        else
        {
            uint8_t newContacts = (PrevValidMask ^ contact->contactValidMask) & contact->contactValidMask;

            // Look for a contact that has moved far enough away from the time
            // the button was first activated.
            for(int i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
            {
                if(newContacts & (1 << i))
                {
                    // record starting locations
                    PrevContacts[i] = contact->contacts[i];
                }
                else if(contact->contactValidMask & (1 << i))
                {
                    // Check if contact has moved enough to be dragging
                    int16_t deltaX = contact->contacts[i].x - PrevContacts[i].x;
                    int16_t deltaY = contact->contacts[i].y - PrevContacts[i].y;
                    if(BaptistaApproxDistance(deltaX, deltaY) >= logicalCounts_MaxTapMove)
                    {
                        CurrentDragState = DragState_Active;
                        SendDragEngage = true;
                        break; // exit for-loop
                    }
                }
            }

            PrevValidMask = contact->contactValidMask;
        }
        break;

    case DragState_Active:
        if((contact->buttons == 0) || (contact->contactValidMask == 0))
        {
            CurrentDragState = DragState_Inactive;
            SendDragDisengage = true;
        }
        break;
    }
}

void HapticService_NDT_Run(Contacts_t *contact)
{
    static uint32_t last_time = 0;

    uint32_t now;
    now = Cirque_GetTimestampUs();

    g_status.isAwake = true;

    if (last_time == 0)
    {
        last_time = now;

    }
    // state machine version:
    if (g_status.isAwake)
    {

        switch (stateMachineCurrentState)
        {

        case HapticEvent_Init:
        {
            // This section is to make sure the after boot on about 1 second, the MCU will then run this init code
            // This line takes around 900 ms
            if (CountInitTimeflag)
            {
                if ((now - initTimestampUs) >= 1000000)
                {
                    CountInitTimeflag = false;
                }
            }
            else
            {
                SendReadClickConfiguration();
                //ReadPayloadLenth = ReadPayloadLenth + sizeof(command_payload_read_click_configuration_t);
                ReadPayloadLenth = RESPONSE_BUFFER_LEN_NO_PAYLOAD
                        + sizeof(command_payload_read_click_configuration_t);
                stateMachineCurrentState = HapticEvent_RestartReadCmd;
                timeInitStarted = now;

                readFirmwareVersionRequired = true;
                sendDefaultIntensity = true;
            }

            break;
        }
        case HapticEvent_ParseResponse:
        {

            if ((now - timeCommandSent) > DURATION_FOR_PARSING_PACKET
                    && GetRxBufferStatus())
            {
                ParseResponse(HapticApiPayload, HapticService_NDT_ApiResponse,
                        sizeof(HapticService_NDT_ApiResponse));
                // This section of code is to detect if the user really press something to trigger the button
                if (getComingDataFalgFromApp() != haptic_api_command_no_command)
                {

                    // These are the following cases:
                    // case 1: goes to the send out the adjustment of the haptic response
                    // case 2: goes to the send out the play command
                    // case 3:...

                    switch (getComingDataFalgFromApp())
                    {

                    case haptic_api_command_configure_press_feedback_intensity:
                        stateMachineCurrentState = HapticEvent_SendOutIntensity;
                        setComingDataFlagFromApp(haptic_api_command_no_command);
                        break;

                    case haptic_api_command_play:
                        stateMachineCurrentState = HapticEvent_SendOutPlayCmd;
                        setComingDataFlagFromApp(haptic_api_command_no_command);
                        break;

                    case haptic_api_command_configure_press_force:
                        stateMachineCurrentState =
                                HapticEvent_SendOutConfigureHapticPressForce;
                        setComingDataFlagFromApp(haptic_api_command_no_command);
                        break;

                    case haptic_api_command_configure_release_force:
                        stateMachineCurrentState = HapticEvent_SendOutConfigureHapticReleaseForce;
                        setComingDataFlagFromApp(haptic_api_command_no_command);
                        break;

                    case haptic_api_command_configure_button_force:
                        stateMachineCurrentState =
                                HapticEvent_SendOutConfigureHapticButtonPressForce;
                        setComingDataFlagFromApp(haptic_api_command_no_command);
                        break;

                    case haptic_api_command_configure_button_release_force:
                        stateMachineCurrentState =
                                HapticEvent_SendOutConfigureHapticButtonReleaseForce;
                        setComingDataFlagFromApp(haptic_api_command_no_command);
                        break;

                    default:
                        break;
                    }
                }
                else if (getComputedHapticForce)
                {

                    timeClickEventSent = now;
                    getComputedHapticForce = false;
                    stateMachineCurrentState = HapticEvent_GetComputedForce;

                }
                else if (clickPadEvent == 1)
                {
                    stateMachineCurrentState = HapticEvent_GetClickEventCmd;
                    clickPadEvent = 0;
                }
                else if ((SendDragEngage) || (SendDragDisengage))
                {
                    stateMachineCurrentState = HapticEvent_SendOutMovingContact;
                }
                else
                {

                    stateMachineCurrentState = HapticEvent_SendZoneContactCmd;
                }

            }

            if ((now - timeCommandSent) > DURATION_TIMEOUT)
            {
                stateMachineCurrentState = HapticEvent_SendZoneContactCmd;
            }

            break;
        }

        case HapticEvent_SendGetEventCmd:
        {

            if ((now - timeCommandSent) > DURATION_FOR_PARSING_PACKET)
            {
                HapticDr_Clear();

                SendGetEventCmd();

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)
                stateMachineCurrentState = HapticEvent_RestartReadCmd;
#else
                stateMachineCurrentState = HapticEvent_ParseResponse;
#endif

            }

            break;
        }

        case HapticEvent_SendZoneContactCmd:
        {
            if (HapticDr_IsSet())
            {
                clickPadEvent = 1;

                stateMachineCurrentState = HapticEvent_SendGetEventCmd; // ready to query what's going when Haptic DR pullLow

                //turnOffButtonCounter = 0; // button can be triggered
            }
            else
            {

                if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
                {
#if (HAPTIC_REPORT_ZONE_TOUCH == 1) && (HAPTIC_REPORT_X_Y_TOUCH == 1)
                    static uint8_t alternatePacketType = 0;
                    if(((alternatePacketType++) & 0x01) == 0)
                    {
                        SendZoneContactData(contact);
                    }
                    else
                    {
                        SendContactData(contact);
                    }
#elif (HAPTIC_REPORT_ZONE_TOUCH == 1) && (HAPTIC_REPORT_X_Y_TOUCH == 0)
                    SendZoneContactData(contact);
#elif (HAPTIC_REPORT_ZONE_TOUCH == 0) && (HAPTIC_REPORT_X_Y_TOUCH == 1)
                    SendContactData(contact);
#else
#error "At least one of either HAPTIC_REPORT_ZONE_TOUCH or HAPTIC_REPORT_X_Y_TOUCH must be set to 1"
#endif

#if (HAPTIC_REPORT_ZONE_TOUCH == 1)
                    // send contact 5 times, get force once
                    getForceCounter++;

                    if (getForceCounter >= 5)
                    {
                        getForceCounter = 0;
                        getComputedHapticForce = true;
                    }
#endif

                    last_time = now;

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)
                    stateMachineCurrentState = HapticEvent_RestartReadCmd;
#else
                    stateMachineCurrentState = HapticEvent_ParseResponse;

#endif

                }

            }

            if (sendDefaultIntensity)
            {
                sendDefaultIntensity = false;
                //SendReadFirmwareVerion();
                stateMachineCurrentState = HapticEvent_SendOutIntensity;
                //ReadPayloadLenth = RESPONSE_BUFFER_LEN_NO_PAYLOAD+ 3;
            }
            else if (readFirmwareVersionRequired
                    && ((now - timeInitStarted) > DURATION_FOR_INIT)
                    && ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA))
            {
                readFirmwareVersionRequired = false;
                SendReadFirmwareVerion();
                stateMachineCurrentState = HapticEvent_RestartReadCmd;
                ReadPayloadLenth = RESPONSE_BUFFER_LEN_NO_PAYLOAD
                        + sizeof(command_payload_read_fw_version_t)
                        + 1; //+1 for NDT because their fw version is 4 bytes
            }

            break;
        }

        case HapticEvent_GetClickEventCmd:
        {
            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {

                SendGetClickEventCmd();

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)
                stateMachineCurrentState = HapticEvent_RestartReadCmd;
#else
                stateMachineCurrentState = HapticEvent_ParseResponse;

#endif

            }

            break;

        }

        case HapticEvent_SendOutIntensity:
        {
            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {
                SendConfigurePressIntensity();
                setComingDataFlagFromApp(haptic_api_command_no_command);
                stateMachineCurrentState = HapticEvent_RestartReadCmd;

                ReadPayloadLenth = RESPONSE_BUFFER_LEN_NO_PAYLOAD;
            }
            break;
        }
        case HapticEvent_SendOutConfigureHapticPressForce:
        {

            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {

                SendConfigurePressForce(HapticConfig.clickConfig.pressForce);
                stateMachineCurrentState = HapticEvent_ParseResponse;
                timeCommandSent = now;
            }

            break;
        }
        case HapticEvent_SendOutConfigureHapticReleaseForce:
        {

            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {

                SendConfigureReleaseForce(HapticConfig.clickConfig.releaseForce);
                stateMachineCurrentState = HapticEvent_ParseResponse;
                timeCommandSent = now;
            }

            break;
        }
        case HapticEvent_SendOutConfigureHapticButtonPressForce:
        {

            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {
                SendConfigureButtonForce(HapticConfig.clickConfig.buttonForce);
                stateMachineCurrentState = HapticEvent_ParseResponse;
                timeCommandSent = now;
            }
            break;
        }
        case HapticEvent_SendOutConfigureHapticButtonReleaseForce:
        {

            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {

                SendConfigureButtonReleaseForce(HapticConfig.clickConfig.buttonReleaseForce);
                stateMachineCurrentState = HapticEvent_ParseResponse;
                timeCommandSent = now;
            }

            break;
        }

        case HapticEvent_SendOutMovingContact:
        {
            if ((now - timeCommandSent) > DURATION_FOR_PARSING_PACKET)
            {
                if (SendDragEngage)
                {
                    SendDragEngage = false;
                    SendDragEvent(true);
                }
                else if (SendDragDisengage)
                {
                    SendDragDisengage = false;
                    SendDragEvent(false);
                }

                stateMachineCurrentState = HapticEvent_ParseResponse;
            }

            break;
        }

        case HapticEvent_SendOutPlayCmd:
        {
            if ((now - timeCommandSent) > DURATION_FOR_ZONE_CONTACT_DATA)
            {

                // start sending out this play command
                ProcessSetFeature_Play(playCommandParameter);

                // to make sure it will go back to it's original state
                stateMachineCurrentState = HapticEvent_SendZoneContactCmd;

                // to remove the flag
                setComingDataFlagFromApp(haptic_api_command_no_command);

            }

            break;

        }

        case HapticEvent_GetComputedForce:
        {

            if ((now - timeClickEventSent) > DURATION_FOR_GET_FORCE)
            {
                SendGetComputedForceCmd();
                stateMachineCurrentState = HapticEvent_RestartReadCmd;

                ReadPayloadLenth = RESPONSE_BUFFER_LEN_NO_PAYLOAD + 2;
            }

            break;

        }

        case HapticEvent_RestartReadCmd:
        {

            if ((now - timeCommandSent) > HAPTIC_CLIENT_COMM_WRITE_AND_READ_INTERVAL_US)
            {

                uint8_t requiredPayloadLength = ReturnReadPayloadLength();

                SendReadContactResponse(requiredPayloadLength);

                stateMachineCurrentState = HapticEvent_ParseResponse;

            }

            break;

        }

        }

    }

}
static void SetReadPayloadLenth(uint8_t localPayloadLength)
{
    ReadPayloadLenth = localPayloadLength;
}

static uint8_t ReturnReadPayloadLength()
{
    return ReadPayloadLenth;
}

void HapticService_NDT_BeginFWUpdate(void)
{
//    g_status.fw_update = 1;
//    g_status.fwu_init_done = 0;
}

void HapticService_NDT_EndFWUpdate(void)
{
//    g_status.fw_update = 0;
//    g_status.fwu_init_done = 0;
}

void GetNextWaveform_DelayCallback(void *context, void *data)
{
    g_status.get_next_waveform = 1;
}

static const uint8_t hapticPassthroughReportHeader[] = { sizeof(uint8_t) + 4, 0,
        HID_Rep_ID_HapticPassThrough };
static const uint8_t HapticReportHeader[] = { sizeof(HapticConfigType) + 3, 0,
        HID_Rep_ID_HapticInterface };
static const uint8_t HapticDynamicPalmRejectionReportHeader[] = {sizeof(HapticDynamicPalmRejectionMode)+3, 0, HID_Rep_ID_HapticDynamicPalmRejction};
static const uint8_t windowsReportHeader[] = { sizeof(uint8_t) + 3, 0,
        HID_Rep_ID_WindowsHaptic };

void HapticService_ProcessHIDSetDynamicPalmRejectionFeature(uint8_t *data, uint16_t length)
{
    Lenovo_PalmRejectModes_t newState = PalmReject_Minimal_DynamicMode; // Default

    switch(data[3])
    {
    default:
    case Haptic_Dynamic_Palm_Rejection_Mode_Default:
        newState = PalmReject_Minimal_DynamicMode;
        break;
    case Haptic_Dynamic_Palm_Rejection_Mode_Low:
        newState = PalmReject_Low;
        break;
    case Haptic_Dynamic_Palm_Rejection_Mode_Medium:
        newState = PalmReject_Med;
        break;
    case Haptic_Dynamic_Palm_Rejection_Mode_High:
        newState = PalmReject_High;
        break;
    case Haptic_Dynamic_Palm_Rejection_Mode_TrackPad_Medium:
        break;
    }

    Lenovo_3HBDynamicPalm_SetPalmRejectState(newState);
}
void HapticService_ProcessHIDGetDynamicPalmRejectionFeature (CRQ_HidData_t *hidData)
{
    // Translate enums
    uint8_t collectionData = Haptic_Dynamic_Palm_Rejection_Mode_Default;
    Lenovo_PalmRejectModes_t palmState = Lenovo_3HBDynamicPalm_GetPalmRejectState();

    switch(palmState)
    {
    case PalmReject_Minimal_DynamicMode:
        collectionData = Haptic_Dynamic_Palm_Rejection_Mode_Default; break;
    case PalmReject_Low:
        collectionData = Haptic_Dynamic_Palm_Rejection_Mode_Low; break;
    case PalmReject_Med:
        collectionData = Haptic_Dynamic_Palm_Rejection_Mode_Medium; break;
    case PalmReject_High:
        collectionData = Haptic_Dynamic_Palm_Rejection_Mode_High; break;
    }

    uint8_t *buffer = hidData->data[0];
    buffer[0] = collectionData;

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *)HapticDynamicPalmRejectionReportHeader;
    hidData->lengths[0] = sizeof(HapticDynamicPalmRejectionReportHeader);
    hidData->data[1] = buffer;
    hidData->lengths[1] = sizeof(HapticDynamicPalmRejectionMode);

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;
}
void HapticService_NDT_ProcessHIDGetFeature(CRQ_HidData_t *hidData)
{

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *) HapticReportHeader;
    hidData->lengths[0] = sizeof(HapticReportHeader);

    hidData->data[1] = (uint8_t*) &HapticConfig;
    hidData->lengths[1] = sizeof(HapticConfig);

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;


}

void HapticService_NDT_ProcessHIDSetFeature(uint8_t *data, uint16_t length)
{


    switch (data[3])
    {

    case haptic_api_command_play:
        setComingDataFlagFromApp(haptic_api_command_play); // This setting is to notify the state machine ready to change to the play cmd state

        break;

    case haptic_api_command_configure_press_force:
        setComingDataFlagFromApp(haptic_api_command_configure_press_force);

        HapticConfig.clickConfig.pressForce = data[4] | (data[5] << 8);
/*
        if (HapticConfig.clickConfig.pressForce == 190)
        {
            HapticConfig.clickConfig.releaseForce = 152;

        }
        else if (HapticConfig.clickConfig.pressForce == 165)
        {
            HapticConfig.clickConfig.releaseForce = 132;

        }
        else if (HapticConfig.clickConfig.pressForce == 120)
        {
            HapticConfig.clickConfig.releaseForce = 96;

        }
        else
        {
            HapticConfig.clickConfig.releaseForce = data[4] - 0x20;

        }*/

        break;

    case haptic_api_command_configure_release_force:
        setComingDataFlagFromApp(haptic_api_command_configure_release_force);

        HapticConfig.clickConfig.releaseForce = data[4] | (data[5] << 8);

        break;


    case haptic_api_command_set_zone_reporting:
        //setComingDataFlagFromApp(haptic_api_command_set_zone_reporting);
        SetHapticButtonAreaCase(data[4]);

        break;

    case haptic_api_command_configure_button_force:
        setComingDataFlagFromApp(haptic_api_command_configure_button_force);
        HapticConfig.clickConfig.buttonForce = data[4] | (data[5] << 8);

        /*// This is based on the table given by NDT
        if (HapticConfig.clickConfig.buttonForce == 120)
        {
            HapticConfig.clickConfig.buttonReleaseForce = 72;

        }
        else if (HapticConfig.clickConfig.buttonForce == 75)
        {
            HapticConfig.clickConfig.buttonReleaseForce = 52;

        }
        else if (HapticConfig.clickConfig.buttonForce == 55)
        {
            HapticConfig.clickConfig.buttonReleaseForce = 33;

        }
        else
        {
            HapticConfig.clickConfig.buttonReleaseForce = data[4] - 0x20;
        }*/

        break;

    case haptic_api_command_configure_button_release_force:
        setComingDataFlagFromApp(haptic_api_command_configure_button_release_force);
        HapticConfig.clickConfig.buttonReleaseForce = data[4] | (data[5] << 8);

        break;

    default:
        break;

    }
}

static void ProcessSetFeature_Sleep(uint8_t mask)
{

}

static void ProcessSetFeature_Play(uint8_t* data)
{

    command_payload_play_t playCmd;
    playCmd.intensity = data[0];
    playCmd.waveform = data[1];
    playCmd.repeatCount = data[2];

    SendPlayCmd(playCmd);
}

static void SendReadContactResponse(uint8_t PayloadLength)
{
    // rxDone = 0;
    I2cMasterHw_Transact(HAPTIC_CLIENT_I2C_ADDR, 0, 0, HapticService_NDT_ApiResponse,
            PayloadLength);

    SetRxBufferStatus(0);

    timeCommandSent = Cirque_GetTimestampUs();
    //last_time = timeCommandSent;
}

static void SendGetClickEventCmd(void)
{

//	SendingNextCommand = 0;

    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_event_click;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)
    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
    SetReadPayloadLenth(cmd_length + 1);
#else
    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
#endif

}

void HapticService_NDT_ProcessHIDGetReport(CRQ_HidData_t *hidData)
{

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *) hapticPassthroughReportHeader;
    hidData->lengths[0] = sizeof(hapticPassthroughReportHeader);

    hidData->data[1] = (uint8_t*) &HapticApiPassthruResponse[0];
    hidData->lengths[1] = HapticApiPassthruResponseLen;

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;

}

void HapticService_NDT_ProcessHIDSetReport(uint8_t *data, uint16_t length)
{
    SendPassthroughData(data, length);
}

void HapticService_NDT_UpsetRecovery(void)
{
    ResetBitField mask;
    mask.composite = 0;
    mask.stm32 = 1;

    SendResetCommand(mask.composite);
    //  HapticConfig.bootState = 0;
    g_status.isAwake = false;
}

static void SendFrame(uint8_t *payload, uint16_t payloadLength,
        uint8_t* responseBuffer, uint8_t payloadLen)
{
    PayloadLength = RESPONSE_BUFFER_LEN_NO_PAYLOAD + payloadLen;

    uint32_t prev_state = Platform_DisableInterrupts();

    I2cMasterHw_Transact(HAPTIC_CLIENT_I2C_ADDR, payload, payloadLength,
            responseBuffer, PayloadLength);

    Platform_EnableInterrupts(prev_state);

    newResponseReady = true;
    timeCommandSent = Cirque_GetTimestampUs();

}

static void SendResetCommand(uint8_t mask)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = 0;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
    g_status.isAwake = false;
}

static void SendGetComputedForceCmd()
{

    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_get_computed_force;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);
    DEBUG_SEND_BYTE(0xCD);
    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
    stateMachineCurrentState = HapticEvent_ParseResponse;
}
//#define Haptic_VERSION_ 0x10
static void SendGetEventCmd()
{

    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = 0x0E;	//haptic_api_command_get_events;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)

    SetReadPayloadLenth(7);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);

#else

    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 1);
#endif
}
static void SendPlayCmd(command_payload_play_t playPayload)
{

    uint16_t cmd_length;

    cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_play_t);

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_play;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
}
static void SendConfigurePressForce(uint16_t pressForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_configure_press_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload, &pressForce, 2);

    cmd_length = sizeof(HapticPayloadHeader) + sizeof(uint16_t);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
}

static uint8_t tempBeginingForConfigureItensityCounter = 0;
static void SendConfigurePressIntensity()
{

    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_configure_press_feedback_intensity;
    HapticApiPayload.header.payloadLength_BE[0] = 1;
    HapticApiPayload.header.payloadLength_BE[1] = 0;

    tempBeginingForConfigureItensityCounter++;

    if (tempBeginingForConfigureItensityCounter <= 3)
    {
        tempBeginingForConfigureItensityCounter++;
        HapticApiPayload.payload[0] = 0x03;

    }
    else
    {
        HapticApiPayload.payload[0] = HapticConfig.clickConfig.pressIntensity;

        tempBeginingForConfigureItensityCounter = 10;
    }

    //   HapticApiPayload.payload[0] = HapticConfig.clickConfig.pressIntensity;

    cmd_length = sizeof(HapticPayloadHeader) + sizeof(uint8_t);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
}
static void SendConfigureReleaseForce(uint16_t releaseForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_configure_release_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload, &releaseForce, sizeof(releaseForce));

    cmd_length = sizeof(HapticPayloadHeader) + 2;

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
}
static void SendReadClickConfiguration()
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_read_click_configuration;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;

    cmd_length = sizeof(HapticPayloadHeader);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
}

static void SendReadFirmwareVerion()
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_read_firmware_version;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;

    cmd_length = sizeof(HapticPayloadHeader);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
}
static void SendConfigureButtonForce(uint16_t buttonForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_configure_button_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload, &buttonForce, 2);

    cmd_length =
            sizeof(HapticPayloadHeader)
                    + sizeof(command_payload_configure_release_feedback_waveform_t);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
}

static void SendConfigureButtonReleaseForce(uint16_t buttonForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId =
            haptic_api_command_configure_button_release_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload, &buttonForce, 2);

    cmd_length =
            sizeof(HapticPayloadHeader)
                    + sizeof(command_payload_configure_release_feedback_waveform_t);

    SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse, 0);
}
static void SendPassthroughData(uint8_t *data, uint16_t length)
{

    uint16_t cmd_length;
    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_pass_data_to_haptic;
    HapticApiPayload.header.payloadLength_BE[0] = length
            - NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    if (length <= MAX_PAYLOAD_LEN)
    {

        cmd_length = sizeof(HapticPayloadHeader)
                + length- NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT;
        memcpy(HapticApiPayload.payload,
                &data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT],
                length - NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT);
        SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_NDT_ApiResponse,
                0);

    }

}

#if (HAPTIC_REPORT_X_Y_TOUCH == 1)
static void SendContactsEvent(ContactInfo *contacts, uint8_t count)
{

    uint16_t i;
    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_event_touch;
    uint16_t temp = count * sizeof(ContactInfo);
    HapticApiPayload.header.payloadLength_BE[0] =
            (uint8_t) ((temp >> 0) & 0xFF);
    HapticApiPayload.header.payloadLength_BE[1] =
            (uint8_t) ((temp >> 8) & 0xFF);

    ContactInfo tempContacts[count];
    for (i = 0; i < count; i++)
    {
        tempContacts[i] = contacts[i];

    }
    memcpy(HapticApiPayload.payload, &tempContacts,
            count * sizeof(ContactInfo));

#if (HAPTIC_CLIENT_COMM_RESTART_READ == 0)
    SendFrame((uint8_t*) &HapticApiPayload,
            sizeof(HapticPayloadHeader) + (count * sizeof(ContactInfo)),
            0, 0);
    SetReadPayloadLenth(6);
#else
    SendFrame((uint8_t*) &HapticApiPayload,
            sizeof(HapticPayloadHeader) + (count * sizeof(ContactInfo)),
            HapticService_NDT_ApiResponse, 0);
#endif

}
#endif //(HAPTIC_REPORT_X_Y_TOUCH == 1)

void HapticService_NDT_ProcessWindowsHIDGetFeature(CRQ_HidData_t *hidData)
{

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *) windowsReportHeader;
    hidData->lengths[0] = sizeof(windowsReportHeader);

    hidData->data[1] = (uint8_t*) &windowsConfig.feedback;
    hidData->lengths[1] = sizeof(windowsConfig.feedback);

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;

}

static uint8_t comingDataFromAppFlag = 0;

static void setComingDataFlagFromApp(uint8_t value)
{
    comingDataFromAppFlag = value;

}
static uint8_t getComingDataFalgFromApp()
{
    return comingDataFromAppFlag;

}

void HapticService_NDT_ProcessWindowsHIDSetFeature(uint8_t *data, uint16_t length)
{
    if (length == 0)
    {
        return;
    }

    windowsConfig.feedback = data[3];

    HapticConfig.clickConfig.pressIntensity = windowsConfig.feedback
            / FEEDBACK_DIVIDER;
    HapticConfig.clickConfig.releaseIntensity =
            HapticConfig.clickConfig.pressIntensity;

    setComingDataFlagFromApp(
            haptic_api_command_configure_press_feedback_intensity);

}

void HapticService_NDT_NotifyOfPowerChange(HapticService_Transition transition)
{
    switch (transition)
    {

    case HapticService_Transition_HIDReset:
    {

        break;
    }
    case HapticService_Transition_HIDON:
    {

        //send wake command, haptic MCU wakes on any UART communication, but disregards first command.
        ProcessSetFeature_Sleep(0);
        break;
    }
    case HapticService_Transition_HIDSleep_0:
    case HapticService_Transition_HIDSleep_1:
    {
        //	if(g_status.isAwake && !g_status.fw_update)
        //{
        ProcessSetFeature_Sleep(3); //Sleep bos1901 and STM
        //}
        break;
    }
    case HapticService_Transition_TPEnable:
    {

        break;
    }
    case HapticService_Transition_TPDisable:

        break;
    case HapticService_Transition_HIDSoftShutdown:
        break;
    default:
        break;
    }
}

static bool verifyResponseHeader(HapticPayloadFormat *outgoingPayload,
        HapticPayloadFormat* responseHeader)
{
    bool ret = false;

    if (responseHeader->header.version == outgoingPayload->header.version
            && responseHeader->header.sequenceNumber
                    == outgoingPayload->header.sequenceNumber
            && responseHeader->header.commandId
                    == outgoingPayload->header.commandId)
    {
        ret = true;

    }

    return ret;
}

uint16_t HapticService_NDT_GetReportButtonDown()
{
    return GetActiveButtonPressCondition() ? CRQ_ButtonX : 0;
}

static bool verifyResponsePayload(char * responseBuffer)
{
    uint8_t hapticButton_return = 0;

    bool ret = false;

    HapticPayloadFormat responseHeader;

    memcpy(&responseHeader, responseBuffer, RESPONSE_BUFFER_LEN_NO_PAYLOAD);
    uint16_t payloadLen = (uint16_t) ((responseHeader.header.payloadLength_BE[0]
            << 8) | responseHeader.header.payloadLength_BE[1]);

    HapticTouch_RegionEnable_case currentHapticBuottonRegion =
            GetHapticButtonAreaCase();

    switch (responseHeader.header.commandId)
    {

    //for these commands the paylods are 0
    case 0: //0x00
    case haptic_api_command_sleep: //0x01
    case haptic_api_command_play: //0x02
    case haptic_api_command_enable_haptic: //0x03
    case haptic_api_command_configure_press_force: //0x04
    case haptic_api_command_configure_press_feedback_intensity: //0x05
    case haptic_api_command_configure_press_feedback_waveform: //0x06
    case haptic_api_command_configure_release_force: //0x07
    case haptic_api_command_configure_release_feedback_intensity: //0x08
    case haptic_api_command_configure_release_feedback_waveform: //0x09
        if (payloadLen == 0)
            ret = true;

        break;
        //the following commands have payloads
    case haptic_api_command_read_click_configuration: //0x0A
        //	if(payloadLen == sizeof(command_payload_read_click_configuration_t))
        //	{

        //responseClickConfig = (HapticPayloadFormat*)&responseHeader.payload[0];

        memcpy(&HapticConfig.clickConfig,
                &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD],
                sizeof(command_payload_read_click_configuration_t));

        ret = true;
        //}

        break;
    case haptic_api_command_read_firmware_version:		//0x0B

        //if(payloadLen == sizeof(command_payload_read_fw_version_t))
        //{
        memcpy(&HapticConfig.firmwareVersion,
                &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD + 1],
                sizeof(command_payload_read_fw_version_t));	//+1 because NDT fw version is 4 bytes but we want the last 3

        //	ret = true;
        //	}

        break;
    case haptic_api_command_set_zone_reporting:		//0x0C

        break;
    case haptic_api_command_get_waveform_count:		//0x0D

        if (payloadLen == sizeof(command_payload_get_waveform_count_t))
        {

            responseWaveformCount =
                    (command_payload_get_waveform_count_t*) &responseHeader.payload[0];

            ret = true;
        }

        break;
    case haptic_api_command_get_events:		//0x0E

        memcpy(&responseEvents, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD],
                sizeof(event_field_t));

        ret = true;

#ifdef CORRECT_HAPTIC_RESPONSE_PAYLOAD_FLAG

        // This part will rewrite as switch-case
        if ((responseEvents.click) ==1)
        clickPadEvent =1;

#else

        clickPadEvent = 1;

#endif

        if (payloadLen == sizeof(event_field_t))
        {

        }

        break;
    case haptic_api_command_get_computed_force:		//0x10
        DEBUG_SEND_BYTE(0xCE);
        //if(payloadLen == 2)
        //{
        DEBUG_SEND_BYTE(0xCD);
        DEBUG_SEND_BYTE(responseHeader.payload[1]);
        DEBUG_SEND_BYTE(responseHeader.payload[0]);

        memcpy(&HapticConfig.computedHapticForce,
                &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD], 2);

        //HapticConfig.computedHapticForce =  responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD ];

        //}

        break;
    case haptic_api_pass_data_to_haptic:				//0x4

        ret = true;

        break;
    case haptic_api_get_passthru_response_from_haptic:				//0x41
        DEBUG_SEND_BYTE(responseHeader.header.payloadLength_BE[1]);
        DEBUG_SEND_BYTE(responseHeader.header.payloadLength_BE[0]);
        DEBUG_SEND_BYTE_BUF((uint8_t*) &HapticApiPayload, RESPONSE_BUFFER_LEN_NO_PAYLOAD);
        DEBUG_SEND_BYTE(HapticService_NDT_ApiResponse[0]);
        DEBUG_SEND_BYTE(HapticService_NDT_ApiResponse[1]);
        DEBUG_SEND_BYTE(HapticService_NDT_ApiResponse[2]);
        DEBUG_SEND_BYTE(HapticService_NDT_ApiResponse[3]);
        DEBUG_SEND_BYTE(HapticService_NDT_ApiResponse[4]);
        DEBUG_SEND_BYTE(HapticService_NDT_ApiResponse[5]);
        DEBUG_SEND_BYTE_BUF((uint8_t*) &HapticService_NDT_ApiResponse[0], PayloadLength);

        memset(HapticApiPassthruResponse, 0, sizeof(HapticApiPassthruResponse));
        memcpy(HapticApiPassthruResponse,
                &HapticService_NDT_ApiResponse[RESPONSE_BUFFER_LEN_NO_PAYLOAD],
                responseHeader.header.payloadLength_BE[0]);
        HapticApiPassthruResponseLen =
                responseHeader.header.payloadLength_BE[0];
        ret = true;

        break;
    case haptic_api_event_boot:				//0x80
    {
        uint8_t bootState;
        memcpy(&bootState, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD],
                sizeof(uint8_t));

        ret = true;
    }

        break;
    case haptic_api_event_haptic_ic_error:				//0x81

        if (payloadLen == sizeof(event_payload_haptic_ic_err_t))
        {

            event_payload_haptic_ic_err_t responseHapticIcError;
            memcpy(&responseHapticIcError,
                    &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD],
                    sizeof(event_payload_haptic_ic_err_t));

            ret = true;
        }

        break;
    case haptic_api_event_click:				//0x82

        // This setting is only for testing

        hapticButton_return = responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD];

        const uint32_t hapticButtonMask =
                (1 << HAPTIC_ZONE_LEFT_BUTTON_GPIO) |
                (1 << HAPTIC_ZONE_MIDDLE_BUTTON_GPIO) |
                (1 << HAPTIC_ZONE_RIGHT_BUTTON_GPIO);
        uint32_t hapticButtonUpdateMask = 0; // Default to not-pressed state

        if ((hapticButton_return & haptic_button_central_zone) != 0)
        {
            SetActiveButtonPressCondition(true);
        }
        else
        {
            SetActiveButtonPressCondition(false);
        }

        // case 2 doesn't report haptic button GPIO
        if (currentHapticBuottonRegion == HapticEnableRegion_case_one
                || currentHapticBuottonRegion == HapticEnableRegion_case_three)

        {
            if ((hapticButton_return & haptic_button_left_button) != 0)
            {
                hapticButtonUpdateMask |= 1 << HAPTIC_ZONE_LEFT_BUTTON_GPIO;
            }

            if ((hapticButton_return & haptic_button_middle_button) != 0)
            {
                hapticButtonUpdateMask |= 1 << HAPTIC_ZONE_MIDDLE_BUTTON_GPIO;
            }

            if ((hapticButton_return & haptic_button_right_button) != 0)
            {
                hapticButtonUpdateMask |= 1 << HAPTIC_ZONE_RIGHT_BUTTON_GPIO;
            }
        }

        // Update Haptic button outputs
        uint32_t intStatus = Platform_DisableInterrupts();
        _GPIO.DATA_OUT = (_GPIO.DATA_OUT & ~hapticButtonMask) | hapticButtonUpdateMask;
        Platform_EnableInterrupts(intStatus);

        //getComputedHapticForce = true;

        break;
    case haptic_api_event_touch:				//0x83
    {

        ret = true;
    }
        break;
    case haptic_api_event_zone_touch:				//0x84

        ret = true;
        break;
    case haptic_api_event_contact_drag:         //0x85
        ret = true;
        break;

    default:
        break;
    }

    return ret;
}
bool ParseResponse()
{

    bool ret = false;

    HapticPayloadFormat responseHeader;
    memcpy(&responseHeader, HapticService_NDT_ApiResponse, RESPONSE_BUFFER_LEN_NO_PAYLOAD);

    ret = verifyResponseHeader((HapticPayloadFormat *) &HapticApiPayload,
            &responseHeader);

    // This part is really tricky...don't know why it can't come down to the verifyPayload function
//	if(ret)
    //{

    ret = verifyResponsePayload((char *) HapticService_NDT_ApiResponse);

    //}

    // to make sure the next 0x84 won't be sent out too quickly.
    //  timeCommandSent= Cirque_GetTimestampUs();

    return ret;
}


bool HapticService_NDT_GetPassthroughFlag()
{
    return false;//passthroughResponseReady;
}
void HapticService_NDT_ResetPassthroughFlag()
{
//    passthroughResponseReady = false;
}
//static void SetPassthroughFlag()
//{
//    passthroughResponseReady = true;
//}

// This only alerts the report sending out to the host
// It won't change internal performance of the PTP report
void ChangePTPBehaviorBasedOnHapticButton(Contacts_t *Inputcontact,
        Contacts_t *Outputcontact)
{
    Lenovo_3HBDynamicPalm_Process(Outputcontact);

    ProcessDragDetection(Outputcontact);
}

#endif //HAPTICS_ENABLED
