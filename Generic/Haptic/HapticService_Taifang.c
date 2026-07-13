/* 
 * HapticService.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#include "ProjectConfig.h"
#if ((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == HAPTIC_VENDOR_TAIFANG))

#include <string.h>
#include <stdint.h>
#include "CRQ_DebugOutApi_UART.h"

#include "HidHandler_PTP.h"
#include "DebugGPIO.h"

#if (AFE_OLYMPUS_VER >= 102)
#include "olympus_1p2.h"
#elif (AFE_OLYMPUS_VER >= 100)
#include "olympus_1p0.h"					// ASIC IO MAP
#endif

#include "CRQ_ButtonApi.h"

#include "CRQ_TimestampApi.h"
#include "CRQ_DelayCallbackApi.h"

#include "HapticAPI.h"
#include "HidHandler_HapticInterface.h"
#include "HidHandler_WindowsHaptic.h"
#include "Utils.h"
#include "PlatformFunctions.h"
#include "HidHandler_PTP.h"

#if (HAPTIC_TF_SLEEP_FEATURE == 1)
#include "TF_WKUP.h"
#endif

#include "HapticService.h"

#include "I2cMasterHw.h"
#include "PowerManager.h"
#include "GpioIsrManager.h"
#include <HapticCommunication.h>
#include "QuickMeasView.h"
#include "FeedControl.h"


#if 0
#include "CRQ_DebugOutApi_UART.h"
#define DEBUG_SEND_BYTE(x) Cirque_DebugOutApi_UART_Functions.SendByte(x)
#define DEBUG_SEND_BYTE_BUF(ptr,len) Cirque_DebugOutApi_UART_Functions.SendByteBuffer(ptr,len)
#else
#define DEBUG_SEND_BYTE(x)
#define DEBUG_SEND_BYTE_BUF(ptr,len)
#endif

#define DURATION_OF_CONTACT_TRANSMISSION	1000
#define DURATION_FOR_CONTACT_DATA  DURATION_OF_CONTACT_TRANSMISSION
#define DURATION_FOR_PARSER_COMPENSATION 4000

#define TIMEOUT_WINDOW 500
#define READ_TIMEOUT_WINDOW 3000
#define DURATION_FOR_READ 5000
#define DURATION_FOR_READ_TIMEOUT DURATION_FOR_READ + READ_TIMEOUT_WINDOW
#define DURATION_FOR_GET_FORCE			100
#define DURATION_FOR_GET_FORCE_TIMEOUT	DURATION_FOR_GET_FORCE + 400
#define DURATION_FOR_READ_PASSTHRU_RESPONSE 1000
#define DURATION_FOR_READ_PASSTHRU_RESPONSE_TIMEOUT DURATION_FOR_READ_PASSTHRU_RESPONSE + 60000
#define COMPUTED_FORCE_VALUE_BUTTON_CLICK_HIGH_THRESHOLD 125
#define COMPUTED_FORCE_VALUE_BUTTON_CLICK_LOW_THRESHOLD 85

#define DURATION_FOR_SETTING_PASSTHRU_FLAG 6000
#define DURATION_FOR_PARSING_PACKET 2500
#define DURATION_FOR_PARSE_TIMEOUT DURATION_FOR_PARSING_PACKET + TIMEOUT_WINDOW
//4 bytes are  for framing bytes and checksum
#define MAX_PACKET_SIZE (HAPTIC_CMD_MAX_SIZE + 4)
#define NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT 3

#define GET_FORCE_COUNTER_MAX_TRIES 10
#define HAPTIC_MAX_TX_I2C_SIZE 60
#define HAPTIC_I2C_WRITE_ONLY_CMD 0
#define HAPTIC_I2C_WRITE_READ_CMD 1
#define HAPTIC_I2C_CMD_DIR_MASK 0x02
#define HAPTIC_I2C_PASSTHROUGH_FUN_CODE_INDX 2
#define HAPTIC_I2C_PASSTHROUGH_DATA_INDEX 7
#define HAPTIC_I2C_PASSTHROUGH_LEN_INDEX 5
#define HAPTIC_I2C_SEND_LEN_PAD 9
#define HAPTIC_I2C_READ_LEN_ADD 4
#define HAPTIC_I2C_READ_LEN_PAD 5
#define HAPTIC_I2C_A0_FORCE_REG_1_VALUE 0x03
#define HAPTIC_I2C_A0_FORCE_REG_2_VALUE 0x06
#define HAPTIC_I2C_A0_FORCE_REG_1_INDEX 2
#define HAPTIC_I2C_A0_FORCE_REG_2_INDEX 3
#define HAPTIC_SLEEP_PULL_TIME_MUL_SEC 1000000
#define HAPTIC_WAKE_PILL_TIME_MUL_MSEC 1000

#define CRIT_SECTION(...) \
    uint32_t intStatus = Platform_DisableInterrupts(); \
    __VA_ARGS__ \
    Platform_EnableInterrupts(intStatus);


//uint16_t hapticClickReleaseThreshold = 80;
//uint16_t hapticClickTriggerThreshold = 125;
//uint32_t hapticToSleepTimer = 0;
uint32_t hapticSleepPullTime = 100 * HAPTIC_SLEEP_PULL_TIME_MUL_SEC;     //100 seconds
//uint32_t hapticASleepTimer = 0;
uint32_t hapticWakePullTime = 125 * HAPTIC_WAKE_PILL_TIME_MUL_MSEC;      //125 msec
//bool hapticFirstWakeCall = true;
uint8_t hapticPTPReportBuffer[35];
uint16_t hapticPTPReportSize = 0;
uint32_t hapticPassThroughOutTimer = 0;
uint32_t hapticPassThroughInTimer = 0;
bool hapicPassThroughWaitResponse = false;
bool hapticPTPWaitForForceData = false;

static uint16_t hapticCurrentLen = 0;
//static uint8_t getForceCounter = 0;
HapticPayloadFormat HapticApiPayload;
uint8_t PayloadLength;
uint8_t HapticService_Taifang_ApiResponse[100];
uint8_t HapticApiPassthruResponse[80];
uint8_t PassThroughOutputDataLength;
uint8_t HapticApiPassthruResponseLen;
//bool newResponseReady;
//static uint32_t timeCommandSent = 0;
uint8_t g_sequenceNumber = 0;
event_field_t responseEvents;
//union zoneTouch_u zoneTouchPayload;
static uint8_t stateMachineCurrentState =HapticEvent_SendContactCmd;
//static bool newResponse = false;
//uint32_t previousContactTimeStamp = 0;
//bool variableLengthContactReport = false;
//static uint8_t numberOfBytesToRead = 0;
//uint8_t currentCommand = 0xFF;


static uint8_t reportDelayBuffer[NUM_OF_TRACKABLE_CONTACTS];
uint16_t reportButtonDown = 0;
//bool nullContactSent=true;
static const uint8_t hapticPassthroughReportHeader[] = {sizeof(uint8_t)+4, 0, HID_Rep_ID_HapticPassThrough};
static const uint8_t HapticReportHeader[] = {sizeof(HapticConfigType)+3, 0, HID_Rep_ID_HapticInterface};
static const uint8_t windowsReportHeader[] = {sizeof(uint8_t)+3, 0, HID_Rep_ID_WindowsHaptic};

//bool drAsserted = false;
//uint8_t previousContactValidMask = 0;

HapticConfigType HapticConfig;
WindowsConfigType windowsConfig;

//bool windowsHapticEnable;
//bool writeRead = false;//true;//write read is not supported by NDT/TF

bool passthroughResponseReady = false;//used by HID interface to send input report
bool OutputPassThroughDataReady = false;
//bool hapticIsAsleep = false;
//bool verifyRead = false;
bool HapticPTPReady = false;
static bool CheckForResponse = false;

command_payload_read_click_configuration_t clickConfiguration;
command_payload_read_fw_version_t firmwareVersion;
command_payload_get_waveform_count_t waveformCount;


static uint8_t SendFrame( uint8_t *payload, uint16_t payloadLength, uint8_t* responseBuffer, uint8_t payloadLen);
static uint8_t SendRead();
static bool IsI2cMasterBusy();

static void SendResetCommand();
static void SendSleepCommand();
static void SendGetComputedForceCmd();
static void SendPlayCmd(command_payload_play_t playPayload);
static void SendEnableHaptic(command_payload_enable_haptic_t* cmd);
static void SendConfigurePressForce(command_payload_configure_press_force_t* pressForce);
static void SendConfigurePressIntensity(command_payload_configure_press_intensity_t* pressIntensity);
static void SendConfigurePressFeedbackWaveform(command_payload_configure_press_feedback_waveform_t* pressFeedbackWaveform);
static void SendConfigureReleaseForce(command_payload_configure_release_force_t* pressFeedbackWaveform);
static void SendConfigureReleaseFeedbackIntensity(command_payload_configure_release_feedback_intensity_t* pressFeedbackWaveform);
//static void SendConfigureReleaseFeedbackWaveform(command_payload_configure_release_feedback_waveform_t* payload);
static void SendReadClickConfiguration();
//static void SendReadFirmwareVerion();
static void SendGetWaveformCount();
static void SendConfigureButtonForce(uint16_t buttonForce);
static void SendConfigureButtonReleaseForce(uint16_t buttonForce);
static uint8_t SendPassthroughData(uint8_t *data, uint16_t length);
//static bool GetSleepState();
static void SetSleepState(bool sleep);
static void ResetSleepTimer();
//static void WakeUpSequence();
//static void HapticSleepHandle();

static int verifyResponsePayload(char * responseBuffer);
static bool verifyResponseHeader(HapticPayloadFormat *outgoingPayload, HapticPayloadFormat* responseHeader);

static void ProcessSetFeature_Sleep();
static void ProcessResetResponse(HapticPayloadHeader *cmd);
static void ProcessSleepResponse(HapticPayloadHeader *cmd);

static uint8_t processButtonState(uint8_t button);

///HID FeatureReport SetFeatures///////////////////////////////////////////////
static void ProcessSetFeature_Reset();
static void ProcessSetFeature_Play(uint8_t *data);
static void ProcessSetFeature_Enable_Haptic(uint8_t *data);
static void ProcessSetFeature_Configure_Press_Force(uint16_t data);
static void ProcessSetFeature_Configure_Press_Feedback_Intensity(uint8_t data);
static void ProcessSetFeature_Configure_Press_Feedback_Waveform(uint8_t data);
static void ProcessSetFeature_Configure_Release_Force(uint16_t data);
static void ProcessSetFeature_Read_Click_Conifguration();
//static void ProcessSetFeature_Read_Firmware_Version(uint8_t *data);
static void ProcessSetFeature_Zone_Reporting(struct zoneTouchToggle_t* zoneReportSetting);
static void ProcessSetFeature_Get_Waveform_Count();
static void ProcessSetFeature_Zone_Reporting(struct zoneTouchToggle_t* zoneReportSetting);
static void ProcessSetFeature_Configure_Button_Force(uint16_t buttonForce);
static void ProcessSetFeature_Configure_Button_Release_Force(uint16_t buttonForce);


bool HapticCheckMainI2CBusy()
{
	return (_I2cSlave.CTL & (A_I2C_CTL__BUSY | A_I2C_CTL__EN)) == (A_I2C_CTL__BUSY | A_I2C_CTL__EN);
}

static void SendHapticContactsForceEvent()
{
    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_event_touch;
    uint16_t temp = hapticPTPReportSize;
    HapticApiPayload.header.payloadLength_BE[0] = (uint8_t)((temp >> 0) & 0xFF);
    HapticApiPayload.header.payloadLength_BE[1] = (uint8_t)((temp >> 8) & 0xFF);

    memcpy(HapticApiPayload.payload,  hapticPTPReportBuffer, DEFAULT_HAPTIC_CONTACT_SIZE);

    SendFrame((uint8_t*)& HapticApiPayload,  sizeof(HapticPayloadHeader) + (hapticPTPReportSize), 0, 0 );

    Cirque_DelayCallback((CRQ_DelayCallbackFunc_t)SendGetComputedForceCmd, NULL, NULL, 1000);
}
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
void HapticService_Taifang_SendFormatedDataFromHID(Contacts_t* contacts)
{
    ContactInfo contactinfo[NUM_OF_TRACKABLE_CONTACTS];
    uint8_t i;

    if(!HapticConfig.status.hapticEnabled)
    {
        HapticConfig.status.hapticEnabled = 1;
    }

    // Check if Olympus is sending contact reports to PTP, is Windows touchpad setting on / off
    if (HidPTP_GetEnableContactReport())
    {
        uint8_t contactCount = 0;

        //Count number of contacts and record their info. Set most significant bit of touch identifier to 1 if palm.
        for (i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
        {
            if( (contacts->contactValidMask & (1 << i)) != 0)
            {
                contactinfo[contactCount].contactId.contactIdBits = i;
                contactinfo[contactCount].contactId.tip = contacts->contactValidMask >> i;
                contactinfo[contactCount].contactId.palm = contacts->largeContactMask >> i;
                BE_set_u16(contactinfo[contactCount].x_BE, contacts->contacts[i].x);
                BE_set_u16(contactinfo[contactCount].y_BE, contacts->contacts[i].y);

                computeContactSize(contacts->contactArea[i], &contactinfo[contactCount].x_Size,
                        &contactinfo[contactCount].y_Size);

                ++contactCount;
            }
        }

        // Lift any button state if there are no more contacts
        if(contactCount == 0)
        {
            processButtonState(0);
        }

        //SendContactsEvent(contactinfo, NUM_OF_TRACKABLE_CONTACTS);
        memcpy(hapticPTPReportBuffer, &contactinfo[0], contactCount * sizeof(contactinfo[0]));
        hapticPTPReportSize = contactCount * sizeof(contactinfo[0]);
        Cirque_DelayCallback((CRQ_DelayCallbackFunc_t)SendHapticContactsForceEvent, NULL, NULL, 2500); //1150
    }
}

static uint8_t SendPassthroughData(
		uint8_t *data,
		uint16_t length)
{
    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_pass_data_to_haptic;
    HapticApiPayload.header.payloadLength_BE[0] = length - NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT;
    HapticApiPayload.header.payloadLength_BE[1] = 0;

    uint8_t cmd_tx_rx = data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_FUN_CODE_INDX] & HAPTIC_I2C_CMD_DIR_MASK;

    uint16_t cmd_length = (data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_LEN_INDEX + 1] << 8) | data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_LEN_INDEX];

	uint16_t cmd_read_length = ((data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_DATA_INDEX + 1] << 8) | data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_DATA_INDEX]);

    I2cMasterStatus_t i2c_status = I2cMasterHw_GetStatus();

	memcpy(HapticApiPayload.payload, &data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT], cmd_length + HAPTIC_I2C_SEND_LEN_PAD);

/*    if ( QMV_IS_ENABLED(QMV_TextData) )
    		{
    			char str[100];
    			snprintf(str, sizeof(str), "First: %x len_U: %x len_L: %x r_len: %d w_len: %d cmd: %x \r\n", data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT],data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_DATA_INDEX + 1], data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + HAPTIC_I2C_PASSTHROUGH_DATA_INDEX],cmd_read_length, cmd_length, cmd_tx_rx);
    			QuickMeasView_SendTextPacket(QMV_TextData,  str);
    		}*/

	PowerManager_CantSuspend();
    PowerManager_CantSuspendLowPower();
	if ((cmd_tx_rx == HAPTIC_I2C_CMD_DIR_MASK) == HAPTIC_I2C_WRITE_READ_CMD)
	{
		if (cmd_length > 0 && cmd_read_length < 63)
		{
			if ((i2c_status & I2cMStatus_Busy) != I2cMStatus_Busy)
			{
				SendFrame( (uint8_t*) &HapticApiPayload, sizeof(HapticPayloadHeader) + cmd_length + HAPTIC_I2C_SEND_LEN_PAD, NULL, 0);
			}
			hapticCurrentLen = cmd_read_length + HAPTIC_I2C_READ_LEN_PAD;
			return HAPTIC_I2C_WRITE_READ_CMD;
		}
	}
	else if (cmd_tx_rx == HAPTIC_I2C_WRITE_ONLY_CMD)
	{
		if ((i2c_status & I2cMStatus_Busy) != I2cMStatus_Busy)
		{
			SendFrame( (uint8_t*) &HapticApiPayload, sizeof(HapticPayloadHeader) + cmd_length + HAPTIC_I2C_SEND_LEN_PAD, NULL, 0);
		}
		hapticCurrentLen = cmd_length;
		return HAPTIC_I2C_WRITE_ONLY_CMD;
	}
	return 2;//need to change to fail
}

void HapticService_Taifang_Init(void)
{
    HapticCommunication_I2C_Init();
    memset(&HapticConfig, 0, sizeof(HapticConfig));

    HapticConfig.clickConfig.pressForce = DETAULT_PRESS_RELEASE_FORCE;
    HapticConfig.clickConfig.pressIntensity = DEFAULT_PRESS_INTENSITY;
    HapticConfig.clickConfig.pressWaveform = DEFAULT_WAVEFORM;
    HapticConfig.clickConfig.releaseForce = DETAULT_PRESS_RELEASE_FORCE;
    HapticConfig.clickConfig.releaseIntensity = DEFAULT_RELEASE_INTENSITY;
    HapticConfig.clickConfig.releaseWaveform = DEFAULT_WAVEFORM;
    windowsConfig.feedback = DEFAULT_FEEDBACK * 25;
    //windowsHapticEnable = true;

    //newResponseReady = false;
    stateMachineCurrentState = HapticEvent_Idle;
    HapticConfig.status.hapticEnabled = 0;

	for(uint8_t i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
	{
		reportDelayBuffer[i] = 0;
	}

	ResetSleepTimer();
	//hapticIsAsleep = false;
	HapticPTPReady = false;
    CheckForResponse = false;

	WindowsHaptic_RegisterCallbacks(
				HapticService_Taifang_ProcessWindowsHIDGetFeature,
				HapticService_Taifang_ProcessWindowsHIDSetFeature);
}

uint16_t responseParserTimeCompensaion = 0;
Contacts_t previousContacts;
bool sendReadFlag = 0;


void hapticPrintState(HapticEvent_StateMachine currentState)
{
	static HapticEvent_StateMachine prevState;
	if (currentState != prevState)
	{
		prevState = currentState;
		char str[64];
		switch(currentState)
		{
			case HapticEvent_Idle:
				snprintf(str, sizeof(str), "Idle\r\n");
				break;
			case HapticEvent_Write:
				snprintf(str, sizeof(str), "Write\r\n");
				break;
			case HapticEvent_Read:
				snprintf(str, sizeof(str), "Read\r\n");
				break;
			case HapticEvent_PassThrough:
				snprintf(str, sizeof(str), "PassThrough\r\n");
				break;
			default:
				snprintf(str, sizeof(str), "State %d\r\n", currentState);
				break;
		}

		if ( QMV_IS_ENABLED(QMV_TextData) )
		{
			//snprintf(str, sizeof(str), "State %d\r\n", currentState);
			QuickMeasView_SendTextPacket(QMV_TextData, str);
		}
	}
}

void HapticService_Taifang_Run()
{
	uint32_t now;

	now = Cirque_GetTimestampUs();

	I2cMasterStatus_t i2c_status = I2cMasterHw_GetStatus();
	static uint8_t passthrough_state = 2; //assume failure

	if ((i2c_status & I2cMStatus_Busy) == I2cMStatus_Busy)
	{
		PowerManager_CantSuspendLowPower();
		PowerManager_CantSuspend();
	}

//	if (GetSleepState())
//	{
//		return; //in sleep mode
//	}
//	if (now > hapticToSleepTimer)
//	{
//		if (!GetSleepState())
//		{
//			SetSleepState(true);
//		}
//	}

	//transition
	switch (stateMachineCurrentState)
	{
		case HapticEvent_Idle:
			if (HapticPTPReady)
			{
				stateMachineCurrentState = HapticEvent_Write;
			}
            else if (CheckForResponse && !IsI2cMasterBusy())
            {
                CheckForResponse = false;
                stateMachineCurrentState = HapticEvent_ParseResponse;
            }
			else
			{
				if (GetPassThroughOutputDataReady())
				{
					hapticPassThroughOutTimer = now + DURATION_FOR_READ_PASSTHRU_RESPONSE;
					passthrough_state = SendPassthroughData(HapticApiPassthruResponse, PassThroughOutputDataLength);
					stateMachineCurrentState = HapticEvent_PassThrough;
				}
			}
			break;
		case HapticEvent_Read:
			if (!hapticPTPWaitForForceData)
			{
				if (!HapticDr_IsSet())
				{
					stateMachineCurrentState = HapticEvent_Idle;
				}
			}
			break;
		case HapticEvent_Write:
			if (!HapticPTPReady)
			{
				if (hapticPTPWaitForForceData)
				{
					//not yet
					stateMachineCurrentState = HapticEvent_Idle;
				}
				else
				{
					stateMachineCurrentState = HapticEvent_Idle;
				}
			}
			break;
		case HapticEvent_PassThrough:
			if (!GetPassThroughOutputDataReady() && !hapicPassThroughWaitResponse)
			{
				stateMachineCurrentState = HapticEvent_Idle;
			}
			break;
        case HapticEvent_ParseResponse:
            stateMachineCurrentState = HapticEvent_Idle;
            break;
		default:
			break;
	}

	//actions
	switch (stateMachineCurrentState)
	{
		case HapticEvent_Idle:
			break;
		case HapticEvent_Read:
				if (HapticDr_IsSet())
				{
					//read
					SendFrame(NULL, 0, HapticService_Taifang_ApiResponse, 3);
					hapticPTPWaitForForceData = false;
                    HapticDr_Clear();
				}
			break;
		case HapticEvent_Write:
			if (HapticPTPReady)
			{
				HapticPTPReady = false;
				hapticPTPWaitForForceData = true;
			}
			break;
		case HapticEvent_PassThrough:
			if (passthrough_state == HAPTIC_I2C_WRITE_READ_CMD)
			{
				if (GetPassThroughOutputDataReady())
				{
					if (now > hapticPassThroughOutTimer)
					{
						SendRead(); // what if the read was not successful?
						ResetPassThroughOutputDataReady();
						hapticPassThroughInTimer = now + DURATION_FOR_SETTING_PASSTHRU_FLAG;
						hapicPassThroughWaitResponse = true;
					}
				}
				else
				{
					if (now > hapticPassThroughInTimer)
					{
						hapicPassThroughWaitResponse = false;
						SetPassthroughFlag();
					}
				}
			}
			else
			{
				ResetPassThroughOutputDataReady();
				hapicPassThroughWaitResponse = false;
			}
			break;
        case HapticEvent_ParseResponse:
            ParseResponse();
            break;
		default:
			break;
	}

	//hapticPrintState(stateMachineCurrentState);
}

void HapticService_Taifang_HapticForceParseResponse()
{
	HapticConfig.computedHapticForce = (HapticService_Taifang_ApiResponse[5] << 8) | HapticService_Taifang_ApiResponse[4];
	processButtonState(HapticService_Taifang_ApiResponse[8]);
}

void GetNextWaveform_DelayCallback(void *context, void *data)
{
	HapticConfig.status.get_next_waveform = 1;

}

void HapticService_Taifang_ProcessHIDGetFeature (CRQ_HidData_t *hidData)
{
//    HapticSleepHandle();
//
//	if(GetSleepState())
//	{
//		stateMachineCurrentState = HapticEvent_SendContactCmd;
//		return; //wait for wake
//	}

    const uint32_t waitTimeUs = 10000;
    DEBUG_SEND_BYTE( sizeof(HapticConfig));
    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *)HapticReportHeader;
    hidData->lengths[0] = sizeof(HapticReportHeader);

    hidData->data[1] = (uint8_t*)&HapticConfig;
    hidData->lengths[1] = sizeof(HapticConfig);

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;

    //each time we Get Feature, populate a new waveform name
    bool rc = Cirque_DelayCallback(
            (CRQ_DelayCallbackFunc_t)GetNextWaveform_DelayCallback,
            NULL,
            NULL,
            waitTimeUs );
    if (!rc)
    {
    	HapticConfig.status.get_next_waveform = 1;
    }
}
void HapticService_Taifang_ProcessHIDSetFeature(uint8_t *data, uint16_t length)
{
    if (length == 0)
    {
        return;
    }

//    HapticSleepHandle();
//
//	if(GetSleepState())
//	{
//		stateMachineCurrentState = HapticEvent_SendContactCmd;
//		return; //wait for wake
//	}

    DEBUG_SEND_BYTE( 0x0e);
    DEBUG_SEND_BYTE( data[3]);
    uint16_t tempForce;
    switch (data[3])
    {
        case haptic_api_command_reset:
            ProcessSetFeature_Reset(data[4]);
            break;
        case haptic_api_command_sleep:
            ProcessSetFeature_Sleep(data[4]);
            break;
        case haptic_api_command_play:
            ProcessSetFeature_Play(&data[4]);
            break;
        case haptic_api_command_enable_haptic:
            ProcessSetFeature_Enable_Haptic(&data[4]);
            break;
        case haptic_api_command_configure_press_force:
        	tempForce = (uint16_t)((data[5] << 8) | data[4]);
            ProcessSetFeature_Configure_Press_Force(tempForce);
            break;
        case haptic_api_command_configure_press_feedback_intensity:
        	ProcessSetFeature_Configure_Press_Feedback_Intensity(data[4]);
            break;
        case haptic_api_command_configure_press_feedback_waveform:
        	ProcessSetFeature_Configure_Press_Feedback_Waveform(data[4]);
            break;
        case haptic_api_command_configure_release_force:
        	tempForce = (uint16_t)((data[5] << 8) | data[4]);
        	ProcessSetFeature_Configure_Release_Force(tempForce);
            break;
        case haptic_api_command_configure_release_feedback_intensity:
            ProcessSetFeature_Configure_Press_Feedback_Intensity(data[4]);
            break;
        case haptic_api_command_configure_release_feedback_waveform:
            ProcessSetFeature_Configure_Press_Feedback_Waveform(data[4]);
            break;
        case haptic_api_command_read_click_configuration:
            ProcessSetFeature_Read_Click_Conifguration(&data[4]);
            break;
       // case haptic_api_command_read_firmware_version:
            //ProcessSetFeature_Read_Firmware_Version(&data[4]);
            //break;
        case haptic_api_command_set_zone_reporting:
            ProcessSetFeature_Zone_Reporting((struct zoneTouchToggle_t*)&data[4]);
            break;
        case haptic_api_command_get_waveform_count:
            ProcessSetFeature_Get_Waveform_Count(&data[4]);
            break;
        case haptic_api_command_configure_button_force:
        	tempForce = (uint16_t)((data[5] << 8) | data[4]);
        	HapticConfig.clickConfig.buttonForce = tempForce;
            ProcessSetFeature_Configure_Button_Force(tempForce);
            break;
        case haptic_api_command_configure_button_release_force:
        	tempForce = (uint16_t)((data[5] << 8) | data[4]);
        	HapticConfig.clickConfig.buttonForce = tempForce;
        	ProcessSetFeature_Configure_Button_Release_Force(tempForce);
            break;

        default:
            break;
    }
}


static void ProcessSetFeature_Reset()
{
    SendResetCommand();

}


static void ProcessSetFeature_Sleep()
{
	//I2cMaster_SendDebugPacket(0x25);
    SendSleepCommand();

}


static void ProcessSetFeature_Play(uint8_t *data)
{

    command_payload_play_t playCmd;
    playCmd.intensity = data[0];
    playCmd.waveform = data[1];
    playCmd.repeatCount = data[2];

    SendPlayCmd(playCmd);
}



static void ProcessSetFeature_Enable_Haptic(uint8_t *data)
{
	struct zoneTouchToggle_t *tempZoneTouchToggle = (struct zoneTouchToggle_t*) data;
	HapticConfig.zoneToggle = *tempZoneTouchToggle;

	command_payload_enable_haptic_t *cmd;
	cmd = (command_payload_enable_haptic_t*)data;
	SendEnableHaptic(cmd);
}

static void ProcessSetFeature_Configure_Press_Force(uint16_t data)
{
	HapticConfig.clickConfig.pressForce = data;

	SendConfigurePressForce((command_payload_configure_press_force_t*)&HapticConfig.clickConfig.pressForce);

}

static void ProcessSetFeature_Configure_Press_Feedback_Intensity(uint8_t data)
{
	HapticConfig.clickConfig.pressIntensity = data;

	command_payload_configure_press_intensity_t intensity;
	intensity.press_intensity = data;
	SendConfigurePressIntensity(&intensity);
}

static void ProcessSetFeature_Configure_Press_Feedback_Waveform(uint8_t data)
{
	HapticConfig.clickConfig.pressWaveform = data;
	command_payload_configure_press_feedback_waveform_t pressFeedbackWaveform;
	pressFeedbackWaveform.press_feedback_waveform = data;
	SendConfigurePressFeedbackWaveform(&pressFeedbackWaveform);
}

static void ProcessSetFeature_Configure_Release_Force(uint16_t data)
{
	HapticConfig.clickConfig.releaseForce = data;

	SendConfigureReleaseForce((command_payload_configure_release_force_t *)&HapticConfig.clickConfig.releaseForce);
}

static void ProcessSetFeature_Read_Click_Conifguration()
{

	SendReadClickConfiguration();
}
//static void ProcessSetFeature_Read_Firmware_Version(uint8_t *data)
//{
//	memcpy(&HapticConfig.firmwareVersion, data, 3);
//
//	SendReadFirmwareVerion();
//}
static void ProcessSetFeature_Zone_Reporting(struct zoneTouchToggle_t* zoneReportSetting)
{

	HapticConfig.zoneToggle.leftButton = zoneReportSetting->leftButton;
	HapticConfig.zoneToggle.middleButton = zoneReportSetting->middleButton;
	HapticConfig.zoneToggle.rightButton = zoneReportSetting->rightButton;
	HapticConfig.zoneToggle.padArea = zoneReportSetting->padArea;

    DEBUG_SEND_BYTE_BUF((uint8_t*)zoneReportSetting, sizeof(struct zoneTouchToggle_t));
}

static void ProcessSetFeature_Get_Waveform_Count()
{

	SendGetWaveformCount();
}
static void ProcessSetFeature_Configure_Button_Force(uint16_t buttonForce)
{
	SendConfigureButtonForce(buttonForce);
}
static void ProcessSetFeature_Configure_Button_Release_Force(uint16_t buttonForce)
{
	SendConfigureButtonReleaseForce(buttonForce);
}
void HapticService_Taifang_ProcessHIDGetReport(CRQ_HidData_t *hidData)
{

//    HapticSleepHandle();
//
//	if(GetSleepState())
//	{
//		stateMachineCurrentState = HapticEvent_SendContactCmd;
//		return; //wait for wake
//	}

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *)hapticPassthroughReportHeader;
    hidData->lengths[0] = sizeof(hapticPassthroughReportHeader);

    hidData->data[1] = (uint8_t*)&HapticApiPassthruResponse[0];
    hidData->lengths[1] = HapticApiPassthruResponseLen;

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;

}

void HapticService_Taifang_ProcessHIDSetReport(uint8_t *data, uint16_t length)
{
//    HapticSleepHandle();
//
//	if(GetSleepState())
//	{
//		stateMachineCurrentState = HapticEvent_SendContactCmd;
//		return; //wait for wake
//	}

	memcpy(HapticApiPassthruResponse, data, length);
	PassThroughOutputDataLength = length;
//	if ( QMV_IS_ENABLED(QMV_TextData) )
//	{
//		char str[100];
//		snprintf(str, sizeof(str), "len: %d (0): %d %d (17): %d %d %d %d \r\n", length, data[0], data[1], data[21], data[22], data[23], data[24]);
//		QuickMeasView_SendTextPacket(QMV_TextData,  str);
//	}
	SetPassThroughOutputDataReady();

}


static void ProcessResetResponse(HapticPayloadHeader *cmd)
{

}

static void ProcessSleepResponse(HapticPayloadHeader *cmd)
{

}

void HapticService_Taifang_UpsetRecovery(void)
{


    SendResetCommand();

}
static uint8_t SendFrame( uint8_t *payload, uint16_t payloadLength, uint8_t* responseBuffer, uint8_t payloadLen)
{
	PowerManager_CantSuspend();
	PowerManager_CantSuspendLowPower();
	uint8_t ret = 0;
	//newResponse = true;
	PayloadLength = RESPONSE_BUFFER_LEN_NO_PAYLOAD + payloadLen;

   // uint32_t prev_state = Platform_DisableInterrupts();

	ret = I2cMasterHw_Transact(HAPTIC_CLIENT_I2C_ADDR, payload, payloadLength, responseBuffer, PayloadLength);
    //Platform_EnableInterrupts(prev_state);

    //newResponseReady = true;
    //timeCommandSent= Cirque_GetTimestampUs();
    return ret;
}

static bool IsI2cMasterBusy()
{
    return (I2cMasterHw_GetStatus() & I2cMStatus_Busy) != 0 ? true : false;
}

static uint8_t SendRead()
{
//    uint16_t cmd_length;
//    uint8_t ret = 0;
//
//    HapticApiPayload.header.version = Haptic_VERSION_;
//    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
//    HapticApiPayload.header.control.error_code = 0;
//    HapticApiPayload.header.control.cmd_rsp = 0;
//    HapticApiPayload.header.commandId = currentCommand;
//    HapticApiPayload.header.payloadLength_BE[0] = numberOfBytesToRead;
//    HapticApiPayload.header.payloadLength_BE[1] = 0;
//    cmd_length = sizeof(HapticPayloadHeader);
    DEBUG_SEND_BYTE(0xD1);

    return SendFrame( NULL, 0, HapticService_Taifang_ApiResponse, hapticCurrentLen - HAPTIC_I2C_READ_LEN_ADD);
}

uint8_t HapticService_Taifang_HapticForceSendRead()
{
//    uint16_t cmd_length;
//    uint8_t ret = 0;
//
//    HapticApiPayload.header.version = Haptic_VERSION_;
//    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
//    HapticApiPayload.header.control.error_code = 0;
//    HapticApiPayload.header.control.cmd_rsp = 0;
//    HapticApiPayload.header.commandId = currentCommand;
//    HapticApiPayload.header.payloadLength_BE[0] = numberOfBytesToRead;
//    HapticApiPayload.header.payloadLength_BE[1] = 0;
//    cmd_length = sizeof(HapticPayloadHeader);
    DEBUG_SEND_BYTE(0xD1);

    return SendFrame(NULL, 0, HapticService_Taifang_ApiResponse, 3);
}

static void SendResetCommand()
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_reset;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);

    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
    HapticConfig.status.isBooted = 0;
}


static void SendSleepCommand()
{

    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_sleep;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    cmd_length = sizeof(HapticPayloadHeader);

    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}

#define Haptic_VERSION_ 0x10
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
    if (0 == SendFrame((uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 3))
    {
        CheckForResponse = true;
    }
    //stateMachineCurrentState = HapticEvent_ParseResponse;
}

void SendGetComputedForceCmdFromHID()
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
    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 2);

}
static void SendPlayCmd(
		command_payload_play_t playPayload
   )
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

    SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}
static void SendEnableHaptic(command_payload_enable_haptic_t* cmd)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_enable_haptic;
    HapticApiPayload.header.payloadLength_BE[0] = 1;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    HapticApiPayload.payload[0] = cmd->enable_disable;

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_enable_haptic_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);


}
static void SendConfigurePressForce(command_payload_configure_press_force_t* pressForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_press_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload,  &pressForce->press_force, 2);

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_press_force_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}
static void SendConfigurePressIntensity(command_payload_configure_press_intensity_t* pressIntensity)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_press_feedback_intensity;
    HapticApiPayload.header.payloadLength_BE[0] = 1;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    HapticApiPayload.payload[0] = pressIntensity->press_intensity;

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_press_intensity_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}

static void SendConfigurePressFeedbackWaveform(command_payload_configure_press_feedback_waveform_t* pressFeedbackWaveform)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_press_feedback_waveform;
    HapticApiPayload.header.payloadLength_BE[0] = 1;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    HapticApiPayload.payload[0] = pressFeedbackWaveform->press_feedback_waveform;

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_press_feedback_waveform_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}
static void SendConfigureReleaseForce(command_payload_configure_release_force_t* pressFeedbackWaveform)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_release_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload,  &pressFeedbackWaveform->release_force, 2);
	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_release_force_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}
static void SendConfigureReleaseFeedbackIntensity(command_payload_configure_release_feedback_intensity_t* pressFeedbackWaveform)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_release_feedback_intensity;
    HapticApiPayload.header.payloadLength_BE[0] = 1;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    HapticApiPayload.payload[0] = pressFeedbackWaveform->release_feedback_intensity;

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_release_feedback_intensity_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}
//static void SendConfigureReleaseFeedbackWaveform(command_payload_configure_release_feedback_waveform_t* payload)
//{
//    uint16_t cmd_length;
//
//    HapticApiPayload.header.version = Haptic_VERSION_;
//    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
//    HapticApiPayload.header.control.error_code = 0;
//    HapticApiPayload.header.control.cmd_rsp = 0;
//    HapticApiPayload.header.commandId = haptic_api_command_configure_release_feedback_waveform;
//    HapticApiPayload.header.payloadLength_BE[0] = 1;
//    HapticApiPayload.header.payloadLength_BE[1] = 0;
//    HapticApiPayload.payload[0] = payload->release_feedback_waveform;
//
//	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_release_feedback_waveform_t);
//
//	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
//}
static void SendReadClickConfiguration()
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_read_click_configuration;
    HapticApiPayload.header.payloadLength_BE[0] = 0;
    HapticApiPayload.header.payloadLength_BE[1] = 0;

	cmd_length = sizeof(HapticPayloadHeader);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, (uint8_t*) &clickConfiguration, sizeof(command_payload_read_click_configuration_t));
}

//static void SendReadFirmwareVerion()
//{
//	uint16_t cmd_length;
//
//	HapticApiPayload.header.version = Haptic_VERSION_;
//	HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
//	HapticApiPayload.header.control.error_code = 0;
//	HapticApiPayload.header.control.cmd_rsp = 0;
//	HapticApiPayload.header.commandId = haptic_api_command_read_firmware_version;
//	HapticApiPayload.header.payloadLength_BE[0] = 0;
//	HapticApiPayload.header.payloadLength_BE[1] = 0;
//
//	cmd_length = sizeof(HapticPayloadHeader);
//
//
//	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, (uint8_t*) &HapticService_Taifang_ApiResponse[0], sizeof(command_payload_read_fw_version_t));
//}
static void SendGetWaveformCount()
{
	uint16_t cmd_length;

	HapticApiPayload.header.version = Haptic_VERSION_;
	HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
	HapticApiPayload.header.control.error_code = 0;
	HapticApiPayload.header.control.cmd_rsp = 0;
	HapticApiPayload.header.commandId = haptic_api_command_get_waveform_count;
	HapticApiPayload.header.payloadLength_BE[0] = 0;
	HapticApiPayload.header.payloadLength_BE[1] = 0;

	cmd_length = sizeof(HapticPayloadHeader);


	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, (uint8_t*) &waveformCount, sizeof(command_payload_get_waveform_count_t));
}
static void SendConfigureButtonForce(uint16_t buttonForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_button_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload,  &buttonForce, 2);

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_release_feedback_waveform_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}
static void SendConfigureButtonReleaseForce(uint16_t buttonForce)
{
    uint16_t cmd_length;

    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_command_configure_button_release_force;
    HapticApiPayload.header.payloadLength_BE[0] = 2;
    HapticApiPayload.header.payloadLength_BE[1] = 0;
    memcpy(HapticApiPayload.payload,  &buttonForce, 2);

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_release_feedback_waveform_t);

	SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticService_Taifang_ApiResponse, 0);
}





void HapticService_Taifang_ProcessWindowsHIDGetFeature(CRQ_HidData_t *hidData)
{
    const uint32_t waitTimeUs = 10000;

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *)windowsReportHeader;
    hidData->lengths[0] = sizeof(windowsReportHeader);

    hidData->data[1] = (uint8_t*)&windowsConfig;
    hidData->lengths[1] = sizeof(windowsConfig);

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;

    //each time we Get Feature, populate a new waveform name
    bool rc = Cirque_DelayCallback(
            (CRQ_DelayCallbackFunc_t)GetNextWaveform_DelayCallback,
            NULL,
            NULL,
            waitTimeUs );
    if (!rc)
    {
        HapticConfig.status.get_next_waveform = 1;
    }
}

void HapticService_Taifang_ProcessWindowsHIDSetFeature(uint8_t *data, uint16_t length)
{
	uint8_t feedback;


    if (length == 0)
    {
        return;
    }

    windowsConfig.feedback = data[3];

	//windowsHapticEnable = true;
	feedback = data[3] / 25;

	command_payload_configure_release_feedback_intensity_t intensity = {0};
	intensity.release_feedback_intensity = feedback;

	SendConfigureReleaseFeedbackIntensity(&intensity);

	command_payload_configure_press_intensity_t pressIntensity;
	pressIntensity.press_intensity = feedback;
	SendConfigurePressIntensity(&pressIntensity);

}

void HapticService_Taifang_NotifyOfPowerChange(HapticService_Transition transition)
{
    switch (transition)
    {

        case HapticService_Transition_HIDReset:
        {

            break;
        }
        case HapticService_Transition_HIDON:
        {
        	//HapticSleepHandle();
        	//send wake command, haptic MCU wakes on any UART communication, but disregards first command.
        	//ProcessSetFeature_Sleep(0);
            break;
        }
        case HapticService_Transition_HIDSleep_0:
        case HapticService_Transition_HIDSleep_1:
        {
//        	if(HapticConfig.status.isAwake )
//        	{
//        		ProcessSetFeature_Sleep(3);
//        	}
        	SetSleepState(true);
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

static bool verifyResponseHeader(
		HapticPayloadFormat *outgoingPayload,
		HapticPayloadFormat* responseHeader)
{
	bool ret = false;

    DEBUG_SEND_BYTE(responseHeader->header.version);
    DEBUG_SEND_BYTE(outgoingPayload->header.version);
    DEBUG_SEND_BYTE(responseHeader->header.sequenceNumber);
    DEBUG_SEND_BYTE(outgoingPayload->header.sequenceNumber);
    DEBUG_SEND_BYTE(responseHeader->header.commandId);
    DEBUG_SEND_BYTE(outgoingPayload->header.commandId);

	if(responseHeader->header.version == outgoingPayload->header.version
		/*	&& responseHeader->header.sequenceNumber == outgoingPayload->header.sequenceNumber */
			&& responseHeader->header.commandId == outgoingPayload->header.commandId
			)
	{
		ret = true;

	}

	return ret;
}
uint16_t HapticService_Taifang_GetReportButtonDown()
{
	return reportButtonDown;
}
static uint8_t processButtonState(uint8_t button)
{
	uint8_t ret = HapticEvent_SendContactCmd;

    DEBUG_SEND_BYTE(0xDC);
    DEBUG_SEND_BYTE_BUF(&HapticConfig.computedHapticForce,2);

	if(button)
	{
		reportButtonDown = CRQ_ButtonX;
	}
	else
	{
        DEBUG_SEND_BYTE(0xDE);
		reportButtonDown = 0;
		//getForceCounter = GET_FORCE_COUNTER_MAX_TRIES;//can stop getting the force if button is not latched
	}

	return ret;
}
static int verifyResponsePayload(char * responseBuffer)
{
	int ret = HapticEvent_SendContactCmd;

	HapticPayloadFormat responseHeader = {0};
	uint16_t payloadLen = responseBuffer[4] ;
	memcpy(&responseHeader, responseBuffer, RESPONSE_BUFFER_LEN_NO_PAYLOAD + payloadLen);
	//uint16_t payloadLen = (uint16_t)((responseHeader.header.payloadLength_BE[0] << 8) | responseHeader.header.payloadLength_BE[1]);

    DEBUG_SEND_BYTE( 0x0B);
    DEBUG_SEND_BYTE( responseHeader.header.commandId);
	switch(responseHeader.header.commandId)
	{

	//for these commands the paylods are 0
		case haptic_api_command_reset://0x00
		{
			ProcessResetResponse(&responseHeader.header);

			break;
		}
		case haptic_api_command_sleep://0x01
		{
			ProcessSleepResponse(&responseHeader.header);

			break;
		}
		case haptic_api_command_play://0x02
		case haptic_api_command_enable_haptic://0x03
		case haptic_api_command_configure_press_force://0x04
		case haptic_api_command_configure_press_feedback_intensity://0x05
		case haptic_api_command_configure_press_feedback_waveform://0x06
		case haptic_api_command_configure_release_force://0x07
		case haptic_api_command_configure_release_feedback_intensity://0x08
		case haptic_api_command_configure_release_feedback_waveform://0x09
			//if(payloadLen == 0)



			break;
	//the following commands have payloads
		case haptic_api_command_read_click_configuration://0x0A
			if(payloadLen == sizeof(command_payload_read_click_configuration_t))
			{
				HapticConfig.clickConfig.pressForce = responseHeader.payload[0];
				HapticConfig.clickConfig.pressIntensity = responseHeader.payload[1];
				HapticConfig.clickConfig.pressWaveform = responseHeader.payload[2];
				HapticConfig.clickConfig.releaseForce = responseHeader.payload[3];
				HapticConfig.clickConfig.releaseIntensity = responseHeader.payload[4];
				HapticConfig.clickConfig.releaseWaveform = responseHeader.payload[5];


			}

			break;
		case haptic_api_command_read_firmware_version://0x0B
            DEBUG_SEND_BYTE( 0x0B);
            DEBUG_SEND_BYTE( payloadLen);
            DEBUG_SEND_BYTE( sizeof(command_payload_read_fw_version_t));
//			if(payloadLen == sizeof(command_payload_read_fw_version_t))
//			{
                DEBUG_SEND_BYTE( responseHeader.payload[0]);
                DEBUG_SEND_BYTE( responseHeader.payload[1]);
                DEBUG_SEND_BYTE( responseHeader.payload[2]);
				//HapticConfig.firmwareVersion.fwVersionByte1 = responseHeader.payload[0];
				//HapticConfig.firmwareVersion.fwVersionByte2 = responseHeader.payload[1];
				//HapticConfig.firmwareVersion.fwVersionByte3 = responseHeader.payload[2];
				memcpy(&HapticConfig.firmwareVersion, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD], sizeof(command_payload_read_fw_version_t));
//			}


			break;
		case haptic_api_command_set_zone_reporting://0x0C



			break;
		case haptic_api_command_get_waveform_count://0x0D

			if(payloadLen == sizeof(command_payload_get_waveform_count_t))
			{

				HapticConfig.waveform_count = responseHeader.payload[0];

			}

			break;
		case haptic_api_command_get_events://0x0E

			memcpy(&responseEvents, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD ], sizeof(event_field_t) );
//			responseEvents.computedForce=0;
//			responseEvents.boot=0;
//			responseEvents.click=0;
//			responseEvents.icerror = 0;
            DEBUG_SEND_BYTE(0xCC);
			if(responseEvents.boot == 1)
			{
				HapticConfig.status.isBooted = 1;
			}
			if(responseEvents.computedForce == 0)
			{
				SendGetComputedForceCmd();
				ret = HapticEvent_ParseResponse;
			}


			//I2cMaster_SendDebugPacket(0x0e);
			if(payloadLen == sizeof(event_field_t))
			{
				//I2cMaster_SendDebugPacket(0x0f);


			}

			break;
		case haptic_api_command_get_computed_force://0x10
            DEBUG_SEND_BYTE(0xCE);

            DEBUG_SEND_BYTE(0xCD);
            DEBUG_SEND_BYTE(responseHeader.payload[1]);
            DEBUG_SEND_BYTE(responseHeader.payload[0]);
			HapticConfig.computedHapticForce = (responseHeader.payload[1] << 8) | responseHeader.payload[0];
//			uint8_t triggerButtonTemp = responseHeader.payload[2];
//
//				if ( QMV_IS_ENABLED(QMV_TextData) )
//				{
//						char str1[100];
//						snprintf(str1, sizeof(str1), "%d %d %d %d\r\n", responseHeader.payload[1], responseHeader.payload[0], responseHeader.payload[2], );
//						QuickMeasView_SendTextPacket(QMV_TextData, str1);
//				}

			ret = processButtonState(responseBuffer[8]);

			break;
		case haptic_api_pass_data_to_haptic://0x4
		case haptic_api_get_passthru_response_from_haptic://0x41
            DEBUG_SEND_BYTE( responseHeader.header.payloadLength_BE[1]);
            DEBUG_SEND_BYTE( responseHeader.header.payloadLength_BE[0]);
            DEBUG_SEND_BYTE_BUF(  (uint8_t*) &HapticApiPayload, RESPONSE_BUFFER_LEN_NO_PAYLOAD);
            DEBUG_SEND_BYTE( HapticService_Taifang_ApiResponse[0]);
            DEBUG_SEND_BYTE( HapticService_Taifang_ApiResponse[1]);
            DEBUG_SEND_BYTE( HapticService_Taifang_ApiResponse[2]);
            DEBUG_SEND_BYTE( HapticService_Taifang_ApiResponse[3]);
            DEBUG_SEND_BYTE( HapticService_Taifang_ApiResponse[4]);
            DEBUG_SEND_BYTE( HapticService_Taifang_ApiResponse[5]);
            DEBUG_SEND_BYTE_BUF(  (uint8_t*) &HapticService_Taifang_ApiResponse[0], PayloadLength);


			//ret = HapticEvent_SendRead;
            DEBUG_SEND_BYTE( 0x41);
			memset(HapticApiPassthruResponse, 0, sizeof(HapticApiPassthruResponse));
			memcpy(HapticApiPassthruResponse, &HapticService_Taifang_ApiResponse[RESPONSE_BUFFER_LEN_NO_PAYLOAD], responseHeader.header.payloadLength_BE[0]);
			HapticApiPassthruResponseLen = responseHeader.header.payloadLength_BE[0];

			ret = HapticEvent_SetPassthroughFlag;
			break;
		case haptic_api_event_boot://0x80
			{
				uint8_t bootState;
				memcpy(&bootState, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD ], sizeof(uint8_t) );

			}


			break;
		case haptic_api_event_haptic_ic_error://0x81

			if(payloadLen == sizeof(event_payload_haptic_ic_err_t))
			{

				event_payload_haptic_ic_err_t responseHapticIcError;
				memcpy(&responseHapticIcError, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD ], sizeof(event_payload_haptic_ic_err_t) );


			}

			break;
		case haptic_api_event_click://0x82

			if(payloadLen == sizeof(event_payload_click_t))
			{
				event_payload_click_t responseClick;
				memcpy(&responseClick, &responseBuffer[RESPONSE_BUFFER_LEN_NO_PAYLOAD ], sizeof(event_payload_click_t) );

			}

			break;
		case haptic_api_event_touch://0x83
		{
			ret = HapticEvent_SendGetForce;
		}
			break;
		case haptic_api_event_zone_touch://0x84

			break;

		default:
			break;
	}

	return ret;
}
uint8_t ParseResponse()
{

	uint8_t ret = HapticEvent_SendContactCmd;
	bool headerOk = false;
	//newResponse = false;
	HapticPayloadFormat responseHeader;
	memcpy(&responseHeader, HapticService_Taifang_ApiResponse, RESPONSE_BUFFER_LEN_NO_PAYLOAD);
    DEBUG_SEND_BYTE(responseHeader.header.commandId);
    DEBUG_SEND_BYTE(responseHeader.header.payloadLength_BE[0]);
    DEBUG_SEND_BYTE(HapticService_Taifang_ApiResponse[0]);
    DEBUG_SEND_BYTE(HapticService_Taifang_ApiResponse[1]);
    DEBUG_SEND_BYTE(HapticService_Taifang_ApiResponse[2]);
    DEBUG_SEND_BYTE(0xff);



	headerOk = verifyResponseHeader((HapticPayloadFormat *)&HapticApiPayload, &responseHeader);
    DEBUG_SEND_BYTE(0xfb);
    DEBUG_SEND_BYTE(headerOk);
	if(headerOk)
	{

		ret = verifyResponsePayload((char * )HapticService_Taifang_ApiResponse);

	}
	//else if(verifyRead)
	//{
	//    DEBUG_SEND_BYTE(0xfc);
	//	ret = verifyResponsePayload((char * )&HapticApiPayload);
	//	verifyRead = false;
	//}

	return ret;
}


void SetPassThroughOutputDataReady()
{
	OutputPassThroughDataReady = true;
}

void ResetPassThroughOutputDataReady()
{
	OutputPassThroughDataReady = false;
}
bool GetPassThroughOutputDataReady()
{
	return OutputPassThroughDataReady;
}
bool HapticService_Taifang_GetPassthroughFlag()
{
	return passthroughResponseReady;
}
void HapticService_Taifang_ResetPassthroughFlag()
{
	passthroughResponseReady = false;
}
void SetPassthroughFlag()
{
	passthroughResponseReady = true;
}
//bool GetSleepState()
//{
//	return hapticIsAsleep;
//}

uint16_t HapticService_Taifang_GetForce()
{
	return HapticConfig.computedHapticForce;
}

void SetSleepState(bool sleep)
{
	//hapticIsAsleep = sleep;
#if (HAPTIC_TF_SLEEP_FEATURE == 1)
	if (sleep)
	{
		//hapticFirstWakeCall = true;
		TF_WKUP_PIN_LOW();
	}
	else
	{
		TF_WKUP_PIN_HIGH();
	}
#endif //HAPTIC_TF_SLEEP_FEATURE
}

void ResetSleepTimer()
{
	//hapticToSleepTimer = Cirque_GetTimestampUs() + hapticSleepPullTime;
}
//void WakeUpSequence()
//{
//	hapticASleepTimer = Cirque_GetTimestampUs() + hapticWakePullTime;
//	TF_WKUP_PIN_HIGH();
//	hapticFirstWakeCall = false;
//}
//void HapticSleepHandle()
//{
//	ResetSleepTimer();
//	if (GetSleepState())
//	{
//		if (hapticFirstWakeCall)
//		{
//			WakeUpSequence();
//		}
//		else
//		{
//			if (Cirque_GetTimestampUs() > hapticASleepTimer)
//			{
//				hapticIsAsleep = false;
//			}
//		}
//	}
//}
#endif //((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 2))
