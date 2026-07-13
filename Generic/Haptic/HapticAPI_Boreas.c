/* 
 * HapticAPI.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */
#include "ProjectConfig.h"
#if (HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == HAPTIC_VENDOR_BOREAS)
#include <stdint.h>
#include <string.h>

#include "Utils.h"
#include "HapticAPI.h"
#include "crc16.h"


#include <string.h>
#include <stdint.h>
#include "CRQ_DebugOutApi_UART.h"

#include "HidHandler_PTP.h"
#include "DebugGPIO.h"

#if (AFE_OLYMPUS_VER < 102)
#include "olympus_1p0.h"
#elif (AFE_OLYMPUS_VER >= 102)
#include "olympus_1p2.h"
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
#include "TF_WKUP.h"

//#include "HapticService.h"

#include "I2cMasterHw.h"
#include "PowerManager.h"
#include "GpioIsrManager.h"
#include <HapticCommunication.h>

#include "FeedControl.h"

#include "CRQ_DebugOutApi_UART.h"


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
#define COMPUTED_FORCE_VALUE_BUTTON_CLICK_HIGH_THRESHOLD 140
#define COMPUTED_FORCE_VALUE_BUTTON_CLICK_LOW_THRESHOLD 100

#define DURATION_FOR_SETTING_PASSTHRU_FLAG 6000
#define DURATION_FOR_PARSING_PACKET 2500
#define DURATION_FOR_PARSE_TIMEOUT DURATION_FOR_PARSING_PACKET + TIMEOUT_WINDOW
//4 bytes are  for framing bytes and checksum
#define MAX_PACKET_SIZE (HAPTIC_CMD_MAX_SIZE + 4)
#define NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT 3

#define GET_FORCE_COUNTER_MAX_TRIES 10
#define HAPTIC_MAX_TX_I2C_SIZE 60
#define HAPTIC_I2C_WRITE_ONLY_CMD 0xA0
#define HAPTIC_I2C_WRITE_READ_CMD 0xA1
#define HAPTIC_I2C_SEND_LEN_ADD 4
#define HAPTIC_I2C_READ_LEN_ADD 4

#define NUMBER_OF_BYTES_IN_I2C_LINK_LAYER 4 //2 for frame length and 2 for crc

#define CRIT_SECTION(...) \
    uint32_t intStatus = Platform_DisableInterrupts(); \
    __VA_ARGS__ \
    Platform_EnableInterrupts(intStatus);

uint8_t contactsBuffer[40];
uint8_t	contactsPacketSize;
buffer_status contactsReady = not_in_use;

ErrorFlags_t ErrorFlags = {0};

uint8_t reset_mask_copy;
uint16_t touchEvent_lenCopy;
uint8_t hapticProfileIndexCopy;
uint8_t *touchEvent_outBufferCopy;
command_payload_set_mode_t setMode_resendCopy;
bool touchEvent_writeReadCopy;

uint8_t eventID = 0;

bool firstTimeGetEvents = true;
bool startUpMode = false;
bool inhibitSendContacts = false;
bool powerStateChangeRequest = false;
uint8_t nextPowerState = RunningMode;
uint8_t currPowerState = RunningMode;

static uint16_t hapticCurrentLen = 0;
static uint8_t getForceCounter = 0;
static uint8_t TouchDown =0;

//static uint8_t reportDelayBuffer[NUM_OF_TRACKABLE_CONTACTS] = {0};


static bool newResponse = false;

uint8_t stateMachineCurrentState =HapticEvent_Idle;

uint8_t g_sequenceNumber = 0;

uint16_t responseParserTimeCompensaion = 0;

uint8_t PayloadLength;
HapticPayloadFormat HapticApiPayload;
uint8_t FrameCheckSumPayload[50];
uint8_t HapticApiResponse[100];
uint8_t HapticApiResponseCheckSum[130];
//uint8_t HapticApiPassthruResponse[80];
uint8_t PassThroughOutputDataLength;
uint8_t HapticApiPassthruResponseLen;
bool newResponseReady;

//event_field_t responseEvents;
//union zoneTouch_u zoneTouchPayload;

//uint32_t previousContactTimeStamp = 0;
bool variableLengthContactReport = true;
uint8_t numberOfBytesToRead = 0;
uint8_t currentCommand = 0xFF;

static bool testMode_sendPTP = true;
static command_payload_set_mode_t hapticMode;

uint16_t reportButtonDown = 0;
bool nullContactSent=true;


bool drAsserted = false;
uint8_t previousContactValidMask = 0;

extern uint32_t last_watchdog_poll_timestamp;
extern bool isContactOnTouchpad;

uint32_t timeCommandSent = 0;
HapticConfigType HapticConfig;
BoreasConfigType boreasConfig;

//Contacts_t previousContacts;


bool windowsHapticEnable;
bool writeRead = false;//true;//write read is not supported by NDT/TF

bool passthroughResponseReady = false;//used by HID interface to send input report
bool OutputPassThroughDataReady = false;

bool verifyRead = false;
bool modeSet = false;



struct command_payload_read_click_configuration_t clickConfiguration;
struct command_payload_read_fw_version_t firmwareVersion;
struct command_payload_get_waveform_count_t waveformCount;
struct command_payload_get_haptic_profile_info_t hapticProfileInfo;
struct command_payload_get_mode_t currentMode;


uint8_t ParseResponse();

void GetNextWaveform_DelayCallback(void *context, void *data)
{
	HapticConfig.status.get_next_waveform = 1;

}
void computeContactSize(uint8_t electrodeCount, uint8_t *xArea, uint8_t *yArea)
{
	uint8_t computedXArea = 0;
	uint8_t computedYArea = 0;

	computedXArea = (electrodeCount * PHYSICAL_X_TENTHS_OF_MM_PER_CELL / 20) >> 3;
	computedYArea = (electrodeCount * PHYSICAL_Y_TENTHS_OF_MM_PER_CELL / 20) >> 3;

	if(computedXArea > 255)
	{
		xArea[0] = 255;

	}
	else
	{
		xArea[0] = computedXArea;
	}
	if(computedYArea > 255)
	{
		yArea[0] = 255;
	}
	{
		yArea[0] = computedYArea;
	}



}
void SendZoneContactsEvent(struct zoneTouch_t *contactinfo)
{
    uint16_t cmd_length;
    union zoneTouch_u touchInfo;
    touchInfo.bits = *contactinfo;

    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_event_zone_touch;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = touchInfo.byte;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_press_force_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}

//Function not called
void SendContactData(Contacts_t* contacts, bool writeRead )
{
    ContactInfo contactinfo[NUM_OF_TRACKABLE_CONTACTS];
    uint8_t i;
    static bool prevMouseMode = false;
    uint8_t size = 0;
    // Check if Olympus is sending contact reports to PTP, is Windows touchpad setting on / off
	if(HidPTP_GetEnableContactReport())
	{
//		//I2cMaster_SendDebugPacket(0x45);
		if(!HapticConfig.status.hapticEnabled)
		{
			HapticConfig.status.hapticEnabled = 1;
		}

//		//if contact non zero report button 0
//		if (contacts->contactValidMask == 0x01 || contacts->contactValidMask == 0x00)
//		{
//			reportButtonDown = 0;
//		}
//		Cirque_DebugOutApi_UART_Functions.SendByte(0xCC);
//		Cirque_DebugOutApi_UART_Functions.SendByte(contacts->contactValidMask);
		//Count number of contacts and record their info. Set most significant bit of touch identifier to 1 if palm.
		for (i = 0; i < NUM_OF_TRACKABLE_CONTACTS; i++)
		{
			if(variableLengthContactReport)
			{



				//if contact non zero or was non-zero previously (so that it sends a packet with 0's indicating lift-off)
	            if (((contacts->contactValidMask & (1 << i)) != 0) || ((previousContactValidMask & (1 << i)) != 0))
	            {
	            	size++;

	            	contactinfo[i].contactId.contactIdBits = i;
	            	contactinfo[i].contactId.palm = contacts->largeContactMask >> i;
	            	BE_set_u16(contactinfo[i].x_BE, contacts->contacts[i].x);
	            	BE_set_u16(contactinfo[i].y_BE, contacts->contacts[i].y);


	            }

			}
			else
			{
				contactinfo[i].contactId.contactIdBits = i;
				contactinfo[i].contactId.palm = contacts->largeContactMask >> i;
				BE_set_u16(contactinfo[i].x_BE, contacts->contacts[i].x);
				BE_set_u16(contactinfo[i].y_BE, contacts->contacts[i].y);



			}


		}
		previousContactValidMask = contacts->contactValidMask;
		//If touchpad in mouse mode, enable haptic test mode to remove delay for belt calibration
		bool ismouseMode = FeedControl__IsFeedTypeRelative_ActiveInterface(); //relative == mouse, absolute == PTP

		if(ismouseMode != prevMouseMode)
		{
			HapticConfig.status.test_mode_pending = 1;
			prevMouseMode = ismouseMode;
		}

		if(previousContactValidMask > 0 || contacts->contactValidMask > 0 || !nullContactSent)
		{
			SendContactsEvent(contactinfo, variableLengthContactReport == true ? size : NUM_OF_TRACKABLE_CONTACTS, writeRead);
			getForceCounter = 0;

			if(contacts->contactValidMask == 0)
			{
				nullContactSent = true;
			}
			else
			{
				nullContactSent = false;
			}
		}
	}

}

//void HapticDr_Isr()
//{
//	drAsserted = true;
//	Cirque_DebugOutApi_UART_Functions.SendByte(0xdd);
//	_GPIO.INT_RAW_FLGS = 1 << HAPTIC_CLIENT_DR_ICIO;
//}
//void HapticDr_Init()
//{
//	uint32_t gpioMask = 1 << HAPTIC_CLIENT_DR_ICIO;
//	GpioIsrData isrData = {
//		.Callback = HapticDr_Isr,
//		//.pCallbackData = (void*)(&HapticDr_Isr),
//	};
//
//	_GPIO.OE &= ~gpioMask;
//	_GPIO.IE |= gpioMask;
//	_GPIO.PULL_POL &= ~gpioMask;
//	_GPIO.PULL_EN |= gpioMask;
//	_GPIO.INT_TYPE |= gpioMask;
//	_GPIO.INT_POL &= ~gpioMask;
//
//	GpioIsrManager_RegisterIsrCallback(HAPTIC_CLIENT_DR_ICIO, &isrData);
//
//	_GPIO.INT_EN |= gpioMask;
//}

Cirque_Status_t SendHapticContactsEvent(uint8_t *outBuffer, bool writeRead, uint16_t len, bool modifyTimestamp)
{
	Cirque_Status_t ret = Cirque_OK;
    CRIT_SECTION(
	//    uint16_t i;
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_event_touch;
	//    uint16_t temp = DEFAULT_HAPTIC_CONTACT_SIZE;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = len;

		memcpy(HapticApiPayload.payload,  outBuffer, sizeof(HapticPayloadHeader) + (len));

		ret = SendFrame_OptionalUpdateTimeCommandSent((uint8_t*)& HapticApiPayload,  sizeof(HapticPayloadHeader) + (len), 0, 0, modifyTimestamp );
		if(ret == Cirque_OK)
		{
			ErrorFlags.sendTouchEvent_error = false;
		}
		else
		{
			touchEvent_outBufferCopy = outBuffer;
			touchEvent_writeReadCopy = writeRead;
			touchEvent_lenCopy = len;
			ErrorFlags.sendTouchEvent_error = true;
		}
    )
	return ret;
}

void SendHapticContactLiftOff(bool modifyTimestamp)
{
    CRIT_SECTION(
	    HapticApiPayload.header.version = Haptic_VERSION_;
	    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
	    HapticApiPayload.header.control.error_code = 0;
	    HapticApiPayload.header.control.cmd_rsp = 0;
	    HapticApiPayload.header.commandId = haptic_api_event_touch;
	    HapticApiPayload.header.payloadLength_BE[0] = 0;
	    HapticApiPayload.header.payloadLength_BE[1] = 2;
	    HapticApiPayload.payload[0] = 0x80;
	    HapticApiPayload.payload[1] = 0x00;

		if(Cirque_OK == (SendFrame_OptionalUpdateTimeCommandSent((uint8_t*)& HapticApiPayload, (2+6), 0, 0, modifyTimestamp ))) //2+6 = payload length + payload Header
		{
			ErrorFlags.sendLiftOff_error = false;
		}
		else
		{
			ErrorFlags.sendLiftOff_error = true;
		}
	)
}


void HapticService_SendFormatedDataFromContacts(Contacts_t *contacts)
{
	//uint16_t totalPacketSize = (HAPTIC_BYTES_PER_PACKET * contactsPerPacket) + 2;
	uint8_t bufSize = 40;
	uint8_t reportbuffer[bufSize];
	uint16_t r_index = 0;
	uint16_t contactsPerPacketIndex=0;
	uint8_t contactSum = 0;
	bool liftOff = false;

	if(contacts != NULL)
	{
        uint8_t contactsPerPacket = 0;
        uint8_t palmMask;

        for (uint8_t c = 0; c < NUM_OF_TRACKABLE_CONTACTS; ++c)
        {
            if (contacts->contactValidMask & (1 << c))
            {
                ++contactsPerPacket;
            }
        }

#if (HAPTIC_TF_WKUP_FEATURE == 1)
		if (TF_WKUP_GET_SLEEP_FLAG())
		{
			TF_WKUP_PIN_HIGH();
			TF_WKUP_SET_SLEEP_FLAG(false);
		}
#endif //HAPTIC_TF_WKUP_FEATURE

		if(!HapticConfig.status.hapticEnabled)
		{
			HapticConfig.status.hapticEnabled = 1;
		}

		//memcpy(tmp_buffer, intputBuffer, 22);
		memset(reportbuffer, 0, bufSize);

		//preamble
		reportbuffer[r_index] = haptic_api_event_touch;
		r_index++;
		reportbuffer[r_index] = contactsPerPacket;
		contactsPerPacketIndex = reportbuffer[r_index] ;
		r_index++;

		uint8_t *reportPtr = &reportbuffer[r_index];


        uint8_t contactSlotIndex = 0;
		for (uint8_t c = 0; c < NUM_OF_TRACKABLE_CONTACTS; ++c )
		{
			if ( contacts->contactValidMask & ( 1 << c ) )
			{
				// An active finger
				*reportPtr = c;
				if (contacts->matureContactMask & (1 << c))
				{
				    *reportPtr |= ( ((contacts->largeContactMask & (1 << c)) != 0) ? HAPTIC_TIP_BIT_MASK : 0 );
				}
				else
				{
				    *reportPtr |= HAPTIC_TIP_BIT_MASK;       //contact is finger, report first few packets a palm to filter false contacts
				}

				reportPtr++;
				reportPtr = BE_set_u16(reportPtr, contacts->contacts[c].x);
				reportPtr = BE_set_u16(reportPtr, contacts->contacts[c].y);

				contactSlotIndex++;
			}
			else if ( contactsPerPacket == 0 )
			{
				// No contacts to report. Just send a 'zero' to indicate liftoff
				break;
			}
		}

		if(contactsPerPacket == 0)
		{
			SendHapticContactLiftOff(true);
			isContactOnTouchpad = false;
		}
		else if((contactsReady == not_in_use) || (contactsReady == ready))
		{
			size_t reportableBytes = (size_t)reportPtr - (size_t)(&reportbuffer[0]);
			memcpy(contactsBuffer, reportbuffer, reportableBytes);
			contactsPacketSize = reportableBytes;
			contactsReady = ready;
			isContactOnTouchpad = true;

			if(!startUpMode)
			{
				if(!inhibitSendContacts)
				{
					if(SendHapticContactsEvent(contactsBuffer, true, contactsPacketSize, false) == Cirque_OK)
					{
						contactsReady = not_in_use;
					}
				}
			}
		}
	}


}

void ChangePTPBehaviorBasedOnTestMode(Contacts_t *contacts)
{
    if(!testMode_sendPTP)
    {
        contacts->buttons = 0;
        contacts->largeContactMask = contacts->contactValidMask;
    }
}

void ProcessSetFeature_Reset()
{
    SendResetCommand(RESET_BOSIC_MCU);

}


void ProcessSetFeature_Sleep(uint8_t data)
{
	SendPowerStateCmd(data);
}


void ProcessSetFeature_Play(uint8_t *data)
{

    command_payload_play_t playCmd;
    playCmd.intensity = data[0];
    playCmd.waveform = data[1];
    playCmd.repeatCount = data[2];

    SendPlayCmd(playCmd);
}



void ProcessSetFeature_Enable_Haptic(uint8_t *data)
{
	struct zoneTouchToggle_t *tempZoneTouchToggle = (struct zoneTouchToggle_t*) data;
	HapticConfig.zoneToggle = *tempZoneTouchToggle;

	struct command_payload_enable_haptic_t *cmd;
	cmd = (struct command_payload_enable_haptic_t*)data;
	SendEnableHaptic(cmd);
}

void ProcessSetFeature_Configure_Press_Force(uint16_t data)
{
	HapticConfig.clickConfig.pressForce = data;

	SendWriteClickConfiguration();
}

void ProcessSetFeature_Configure_Press_Feedback_Intensity(uint8_t data)
{
	HapticConfig.clickConfig.pressIntensity = data;

	SendWriteClickConfiguration();
}

void ProcessSetFeature_Configure_Press_Feedback_Waveform(uint8_t data)
{
	HapticConfig.clickConfig.pressWaveform = data;

	SendWriteClickConfiguration();
}

void ProcessSetFeature_Configure_Release_Force(uint16_t data)
{
	HapticConfig.clickConfig.releaseForce = data;

	SendWriteClickConfiguration();

}


void ProcessSetFeature_Configure_Release_Feedback_Intenstiy(uint8_t data)
{
	HapticConfig.clickConfig.releaseIntensity = data;

	SendWriteClickConfiguration();
}

void ProcessSetFeature_Read_Click_Conifguration()
{
	SendReadClickConfiguration();
}

void ProcessSetFeature_Write_Click_Conifguration(uint8_t *data)
{
	HapticConfig.clickConfig.pressForce = data[0];
	HapticConfig.clickConfig.pressIntensity = data[1];
	HapticConfig.clickConfig.pressWaveform = data[2];
	HapticConfig.clickConfig.releaseForce = data[3];
	HapticConfig.clickConfig.releaseIntensity = data[4];
	HapticConfig.clickConfig.releaseWaveform = data[5];
	SendWriteClickConfiguration();
}

void ProcessSetFeature_Read_Firmware_Version(uint8_t *data)
{
	memcpy(&HapticConfig.firmwareVersion, data, 3);

	SendReadFirmwareVerion();
}
void ProcessSetFeature_Zone_Reporting(struct zoneTouchToggle_t* zoneReportSetting)
{

	HapticConfig.zoneToggle.leftButton = zoneReportSetting->leftButton;
	HapticConfig.zoneToggle.middleButton = zoneReportSetting->middleButton;
	HapticConfig.zoneToggle.rightButton = zoneReportSetting->rightButton;
	HapticConfig.zoneToggle.padArea = zoneReportSetting->padArea;

	//Cirque_DebugOutApi_UART_Functions.SendByteBuffer((uint8_t*)zoneReportSetting, sizeof(struct zoneTouchToggle_t));
}

void ProcessSetFeature_Get_Waveform_Count()
{

	SendGetWaveformCount();
}
void ProcessSetFeature_Configure_Button_Force(uint16_t buttonForce)
{
	SendConfigureButtonForce(buttonForce);
}
void ProcessSetFeature_Configure_Button_Release_Force(uint16_t buttonForce)
{
	SendConfigureButtonReleaseForce(buttonForce);
}
void ProcessSetFeature_Set_Mode(uint8_t data)
{
	hapticMode.normal_test = data;
	hapticMode.send_PTP_data = 1;
	SendSetMode(hapticMode);
}
void ProcessSetFeature_Get_Mode()
{

	SendGetMode();
}




void HapticService_UpsetRecovery(void)
{


    SendResetCommand(RESET_BOSIC_MCU);

}

uint16_t getCRC(uint8_t *input, uint8_t length)
{
	 return fastCrc16(input, length);
}

void createHapticApiResponseCheckSum(uint8_t *payload, uint16_t payloadLength)
{
	FrameCheckSumPayload[0] = 0; //sizeof(HapticPayloadHeader) + tempPayloadLength->payloadLength_BE[1];
	FrameCheckSumPayload[1] = payloadLength;

	memcpy(&FrameCheckSumPayload[2], payload, FrameCheckSumPayload[1]);

	uint16_t crc = getCRC(FrameCheckSumPayload, FrameCheckSumPayload[1] + 2);
	memcpy(&FrameCheckSumPayload[FrameCheckSumPayload[1]+2], &crc, 2);
}

uint8_t SendFrame( uint8_t *payload, uint16_t payloadLength, uint8_t* responseBuffer, uint8_t payloadLen)
{
	return SendFrame_OptionalUpdateTimeCommandSent( payload, payloadLength, responseBuffer, payloadLen, true);
}

uint8_t SendFrame_OptionalUpdateTimeCommandSent( uint8_t *payload, uint16_t payloadLength, uint8_t* responseBuffer, uint8_t payloadLen, bool updateTime)
{
	PowerManager_CantSuspend();
	PowerManager_CantSuspendLowPower();
	uint8_t ret = 0;



	CRIT_SECTION(



        if(I2cMasterHw_GetStatus() & I2cMStatus_Busy)
        {
            ret = -1;
        }
        else
        {
            newResponse = true;
            PayloadLength = RESPONSE_BUFFER_LEN_NO_PAYLOAD + payloadLen;



            createHapticApiResponseCheckSum(payload, payloadLength);



           // uint32_t prev_state = Platform_DisableInterrupts();



            ret = I2cMasterHw_Transact(HAPTIC_CLIENT_I2C_ADDR, FrameCheckSumPayload, payloadLength + 4, responseBuffer, PayloadLength);
            //ret = I2cMasterHw_Transact(HAPTIC_CLIENT_I2C_ADDR, payload, payloadLength, responseBuffer, PayloadLength);
            //Platform_EnableInterrupts(prev_state);



            newResponseReady = true;
            if(updateTime && (ret == 0))
            {
            	timeCommandSent= Cirque_GetTimestampUs();
            }
        }
    )
    return ret;
}

Cirque_Status_t SendRead()
{
	return I2cMasterHw_Transact(HAPTIC_CLIENT_I2C_ADDR, 0, 0, HapticApiResponseCheckSum,
					sizeof(HapticPayloadHeader) + numberOfBytesToRead + NUMBER_OF_BYTES_IN_I2C_LINK_LAYER);
}

void SendResetCommand(uint8_t reset_mask)
{
    uint16_t cmd_length;
    //uint8_t reset_mask = RESET_BOSIC_MCU; //Bit Mask field 0:MCU  1:BOS ICs  2:BOS Error State

    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_reset;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = reset_mask;
		cmd_length = sizeof(HapticPayloadHeader) + sizeof(reset_mask);

		if(Cirque_OK == SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0))
		{
			ErrorFlags.sendReset_error = false;
		}
		else
		{
			reset_mask_copy = reset_mask;
			ErrorFlags.sendReset_error = true;
		}
    )
    HapticConfig.status.isBooted = 0;

    stateMachineCurrentState = HapticEvent_SendRead;
    numberOfBytesToRead = 0;
}
Cirque_Status_t SendDebugCommand(uint8_t input)
{
	Cirque_Status_t ret = Cirque_status_reserved;
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_debug;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = input;
		cmd_length = sizeof(HapticPayloadHeader) +1;

		ret = SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0);

		return ret;
    )



}

void SendPowerStateCmd(uint8_t power_state) //power state command (0x01)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_power_state;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = power_state;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(power_state);

		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendPowerState_error = false;
		}
		else
		{
			ErrorFlags.sendPowerState_error = true;
		}


    )

    stateMachineCurrentState = HapticEvent_SendRead;
    numberOfBytesToRead = 0;
}

#define Haptic_VERSION_ 0x10
void SendGetComputedForceCmd()
{

    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_get_computed_force;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;
		cmd_length = sizeof(HapticPayloadHeader);
	   // Cirque_DebugOutApi_UART_Functions.SendByte(0xCD);
		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 2);
    )
}

void SendGetComputedForceCmdFromHID()
{

    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_get_computed_force;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;
		cmd_length = sizeof(HapticPayloadHeader);
	   // Cirque_DebugOutApi_UART_Functions.SendByte(0xCD);
		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 2);
    )

}

void SendGetEventCmd()
{

    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_get_events;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = eventID;

		cmd_length = sizeof(HapticPayloadHeader) + 1;


		if(Cirque_OK == (SendFrame((uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendGetEvent_error = false;

		}
		else
		{
			ErrorFlags.sendGetEvent_error = true;
		}

    )

//    currentCommand = haptic_api_command_get_events;

    numberOfBytesToRead = 2; // Worst case: 2 + event payload length (max 2 bytes) NOTE: 4 give 2 extra 0xFF bytes

}
void SendPlayCmd(
		command_payload_play_t playPayload
   )
	{

	uint16_t cmd_length;

	cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_play_t);
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_play;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;
		cmd_length = sizeof(HapticPayloadHeader);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
    )
}
void SendEnableHaptic(command_payload_enable_haptic_t* cmd)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_enable_haptic;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = cmd->enable_disable;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_enable_haptic_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)


}
void SendConfigurePressForce(command_payload_configure_press_force_t* pressForce)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_press_force;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 2;
		memcpy(HapticApiPayload.payload,  &pressForce->press_force, 2);

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_press_force_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendConfigurePressIntensity(command_payload_configure_press_intensity_t* pressIntensity)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_press_feedback_intensity;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = pressIntensity->press_intensity;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_press_intensity_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}

void SendConfigurePressFeedbackWaveform(command_payload_configure_press_feedback_waveform_t* pressFeedbackWaveform)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_press_feedback_waveform;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = pressFeedbackWaveform->press_feedback_waveform;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_press_feedback_waveform_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendConfigureReleaseForce(command_payload_configure_release_force_t* pressFeedbackWaveform)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_release_force;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 2;
		memcpy(HapticApiPayload.payload,  &pressFeedbackWaveform->release_force, 2);
		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_release_force_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendConfigureReleaseFeedbackIntensity(command_payload_configure_release_feedback_intensity_t* pressFeedbackWaveform)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_release_feedback_intensity;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = pressFeedbackWaveform->release_feedback_intensity;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_release_feedback_intensity_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendConfigureReleaseFeedbackWaveform(command_payload_configure_release_feedback_waveform_t* payload)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_release_feedback_waveform;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 1;
		HapticApiPayload.payload[0] = payload->release_feedback_waveform;

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_release_feedback_waveform_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendReadClickConfiguration()
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_read_click_configuration;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;

		cmd_length = sizeof(HapticPayloadHeader);

		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendReadClickConfig_error = false;
		}
		else
		{
			ErrorFlags.sendReadClickConfig_error = true;
		}

	)
    numberOfBytesToRead = 6;
}

void SendWriteClickConfiguration()
{
	uint16_t cmd_length;
    CRIT_SECTION(
	    HapticApiPayload.header.version = Haptic_VERSION_;
	    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
	    HapticApiPayload.header.control.error_code = 0;
	    HapticApiPayload.header.control.cmd_rsp = 0;
	    HapticApiPayload.header.commandId = haptic_api_command_write_click_configuration;
	    HapticApiPayload.header.payloadLength_BE[0] = 0;
	    HapticApiPayload.header.payloadLength_BE[1] = 6;


	    HapticApiPayload.payload[0] = HapticConfig.clickConfig.pressForce;
	    HapticApiPayload.payload[1] = HapticConfig.clickConfig.pressIntensity;
	    HapticApiPayload.payload[2] = HapticConfig.clickConfig.pressWaveform;
		HapticApiPayload.payload[3] = HapticConfig.clickConfig.releaseForce;
		HapticApiPayload.payload[4] = HapticConfig.clickConfig.releaseIntensity;
		HapticApiPayload.payload[5] = HapticConfig.clickConfig.releaseWaveform;
		cmd_length = sizeof(HapticPayloadHeader) + 6;

		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendWriteClickConfig_error = false;
		}
		else
		{
			ErrorFlags.sendWriteClickConfig_error = true;
		}
	)
	    numberOfBytesToRead = 0;
}

void SendReadFirmwareVerion()
{
	uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_read_firmware_version;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;

		cmd_length = sizeof(HapticPayloadHeader);


		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendReadInfo_error = false;
		}
		else
		{
			ErrorFlags.sendReadInfo_error = true;
		}
	)
    numberOfBytesToRead = 92; //Worst case: 2 + 2 + Design name length (max 20 bytes) + Version length (max 50 bytes)
}
void SendGetWaveformCount()
{
	uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_get_waveform_count;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;

		cmd_length = sizeof(HapticPayloadHeader);


		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendGetNumProfile_error = false;
		}
		else
		{
			ErrorFlags.sendGetNumProfile_error = true;
		}
	)

    stateMachineCurrentState = HapticEvent_SendRead;
    numberOfBytesToRead = 1;
}
void SendGetHapticProfileInfo(uint8_t hapticProfileIndex)
{
	uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_get_haptic_profile_info;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;

		cmd_length = sizeof(HapticPayloadHeader);


		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendGetProfileInfo_error = false;
		}
		else
		{
			hapticProfileIndexCopy = hapticProfileIndex;
			ErrorFlags.sendGetProfileInfo_error = true;
		}
	)

	    stateMachineCurrentState = HapticEvent_SendRead;
	    numberOfBytesToRead = 27; //Worst case: 2 + Haptic profile name (max 25 bytes)
}

void SendConfigureButtonForce(uint16_t buttonForce)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_button_force;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 2;
		memcpy(HapticApiPayload.payload,  &buttonForce, 2);

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_release_feedback_waveform_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendConfigureButtonReleaseForce(uint16_t buttonForce)
{
    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_configure_button_release_force;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 2;
		memcpy(HapticApiPayload.payload,  &buttonForce, 2);

		cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_configure_release_feedback_waveform_t);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 0);
	)
}
void SendSetMode(command_payload_set_mode_t cmd)
{
		uint16_t cmd_length;
	    CRIT_SECTION(
			HapticApiPayload.header.version = Haptic_VERSION_;
			HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
			HapticApiPayload.header.control.error_code = 0;
			HapticApiPayload.header.control.cmd_rsp = 0;
			HapticApiPayload.header.commandId = haptic_api_command_set_mode;
			HapticApiPayload.header.payloadLength_BE[0] = 0;
			HapticApiPayload.header.payloadLength_BE[1] = 1;
			HapticApiPayload.payload[0] = cmd.normal_test;

			cmd_length = sizeof(HapticPayloadHeader) + sizeof(struct command_payload_set_mode_t) - 1;

			if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
			{
				ErrorFlags.sendSetMode_error = false;

				if(cmd.normal_test == 0) 		//Normal Mode = 0 , Test Mode = 1
				{
					testMode_sendPTP = true;
				}
				else
				{
					if(cmd.send_PTP_data == 1) //TP Mouse Mode case, Haptic in testMode, but continue sending contacts data to Windows.
					{
						testMode_sendPTP = true;
					}
					else 						//BELT calibration case, Haptic in testMode, but disable cursor activity in Windows.
					{
						testMode_sendPTP = false;
					}
				}
			}
			else
			{
				setMode_resendCopy = cmd;
				ErrorFlags.sendSetMode_error = true;
			}
		)
	    numberOfBytesToRead = 0;
}
void SendGetMode()
{
	uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_command_get_mode;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;

		cmd_length = sizeof(HapticPayloadHeader);


		if(Cirque_OK == (SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0)))
		{
			ErrorFlags.sendGetMode_error = false;
		}
		else
		{
			ErrorFlags.sendGetMode_error = true;
		}
	)

//    stateMachineCurrentState = HapticEvent_SendRead;
    numberOfBytesToRead = 1;
}


void SendPassthroughData(
		uint8_t *data,
		uint16_t length)
{
	CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_pass_data_to_haptic;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = length - NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT;

		uint8_t cmd_tx_rx = data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT];
		uint16_t cmd_length = data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT + 1];
		I2cMasterStatus_t i2c_status = I2cMasterHw_GetStatus();

		if (cmd_length > 0)
		{
			memcpy(HapticApiPayload.payload, &data[NUMBER_OF_BYTES_TO_STRIP_FROM_TOP_OF_REPORT], cmd_length);
			PowerManager_CantSuspend();
			PowerManager_CantSuspendLowPower();
			if (cmd_tx_rx == HAPTIC_I2C_WRITE_READ_CMD)
			{
				if ((i2c_status & I2cMStatus_Busy) != I2cMStatus_Busy)
				{
					if (SendFrame( (uint8_t*) &HapticApiPayload, sizeof(HapticPayloadHeader) + cmd_length + HAPTIC_I2C_SEND_LEN_ADD, NULL, 0) == 0)
					{
						stateMachineCurrentState = HapticEvent_SendReadPassthruResponse;
					}
				}
			}
			else if (cmd_tx_rx == HAPTIC_I2C_WRITE_ONLY_CMD)
			{
				if ((i2c_status & I2cMStatus_Busy) != I2cMStatus_Busy)
				{
					if (SendFrame( (uint8_t*) &HapticApiPayload, sizeof(HapticPayloadHeader) + cmd_length + HAPTIC_I2C_SEND_LEN_ADD, NULL, 0) == 0)
					{
						stateMachineCurrentState = HapticEvent_Idle;
					}
				}
			}
		)
		hapticCurrentLen = cmd_length;
    }
}

void SendGetPassthroughReponse()
{
    uint16_t cmd_length;
    CRIT_SECTION(
	   // BuildHapticGetEventCmd(&cmd, g_sequenceNumber++);
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_get_passthru_response_from_haptic;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;
		cmd_length = RESPONSE_BUFFER_LEN_NO_PAYLOAD;// + 2;//expecting a 2 byte crc
		memcpy(HapticApiPayload.payload, &HapticApiResponse[RESPONSE_BUFFER_LEN_NO_PAYLOAD], 2);
		//SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 2);
		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, 0, 0);
    )
	numberOfBytesToRead = 2;//get passthrough response will have this many bytes returned


}


void SendGetClickEventCmd(void)
{

//	SendingNextCommand = 0;

    uint16_t cmd_length;
    CRIT_SECTION(
		HapticApiPayload.header.version = Haptic_VERSION_;
		HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
		HapticApiPayload.header.control.error_code = 0;
		HapticApiPayload.header.control.cmd_rsp = 0;
		HapticApiPayload.header.commandId = haptic_api_event_click;
		HapticApiPayload.header.payloadLength_BE[0] = 0;
		HapticApiPayload.header.payloadLength_BE[1] = 0;
		cmd_length = sizeof(HapticPayloadHeader);

		SendFrame( (uint8_t*) &HapticApiPayload, cmd_length, HapticApiResponse, 1);
    )

}




void SendContactsEvent(ContactInfo *contacts, uint8_t count, bool writeRead)
{

    uint16_t i;
    HapticApiPayload.header.version = Haptic_VERSION_;
    HapticApiPayload.header.sequenceNumber = g_sequenceNumber++;
    HapticApiPayload.header.control.error_code = 0;
    HapticApiPayload.header.control.cmd_rsp = 0;
    HapticApiPayload.header.commandId = haptic_api_event_touch;
    uint16_t temp = count * sizeof(ContactInfo);
    HapticApiPayload.header.payloadLength_BE[0] = (uint8_t)((temp >> 8) & 0xFF);
    HapticApiPayload.header.payloadLength_BE[1] = (uint8_t)((temp >> 0) & 0xFF);

    ContactInfo tempContacts[count];
    for (i = 0; i < count; i++)
    {
    	tempContacts[i] = contacts[i];

    }
    memcpy(HapticApiPayload.payload,  &tempContacts, count *sizeof(ContactInfo));

    if(writeRead)
    {
        SendFrame((uint8_t*)& HapticApiPayload,  sizeof(HapticPayloadHeader) + (count * sizeof(ContactInfo)), HapticApiResponse, 0 );

    }
    else
    {
    	SendFrame((uint8_t*)& HapticApiPayload,  sizeof(HapticPayloadHeader) + (count * sizeof(ContactInfo)), 0, 0 );
    }

}




void HapticService_Boreas_NotifyOfPowerChange(HapticService_Transition transition)
{
    switch (transition)
    {

        case HapticService_Transition_HIDReset:
        {

            break;
        }
        case HapticService_Transition_HIDON:
        {
        	nextPowerState = RunningMode;
        	if(nextPowerState != currPowerState)
        	{
            	powerStateChangeRequest = true;
        	}

            break;
        }
        case HapticService_Transition_HIDSleep_0:
        {
        	nextPowerState = SleepMode_0;
        	if(nextPowerState != currPowerState)
        	{
            	powerStateChangeRequest = true;
        	}

            break;
        }
        case HapticService_Transition_HIDSleep_1:
        {
        	nextPowerState = SleepMode_1;
        	if(nextPowerState != currPowerState)
        	{
            	powerStateChangeRequest = true;
        	}

            break;
        }
        case HapticService_Transition_HIDSoftShutdown:
        {
        	nextPowerState = SoftShutdown;
        	if(nextPowerState != currPowerState)
        	{
            	powerStateChangeRequest = true;
        	}

            break;
        }
        case HapticService_Transition_TPEnable:
        {

            break;
        }
        case HapticService_Transition_TPDisable:

            break;
        default:
        break;
    }
}

bool verifyResponseHeader(
		HapticPayloadFormat *outgoingPayload,
		HapticPayloadFormat* responseHeader)
{
	bool ret = false;

//		Cirque_DebugOutApi_UART_Functions.SendByte(responseHeader->header.version);
//		Cirque_DebugOutApi_UART_Functions.SendByte(outgoingPayload->header.version);
//		Cirque_DebugOutApi_UART_Functions.SendByte(responseHeader->header.sequenceNumber);
//		Cirque_DebugOutApi_UART_Functions.SendByte(outgoingPayload->header.sequenceNumber);
//		Cirque_DebugOutApi_UART_Functions.SendByte(responseHeader->header.commandId);
//		Cirque_DebugOutApi_UART_Functions.SendByte(outgoingPayload->header.commandId);

	if(responseHeader->header.version == outgoingPayload->header.version
		/*	&& responseHeader->header.sequenceNumber == outgoingPayload->header.sequenceNumber */
			&& responseHeader->header.commandId == outgoingPayload->header.commandId
			)
	{
		ret = true;

	}

	return ret;
}
uint16_t HapticService_Boreas_GetReportButtonDown()
{
	return reportButtonDown;
}

void setButtonState()
{
	reportButtonDown = 0x80;
}

void resetButtonState()
{
	reportButtonDown = 0x00;
}

uint8_t processButtonState()
{
	uint8_t ret = HapticEvent_Idle;

	uint16_t highLim = COMPUTED_FORCE_VALUE_BUTTON_CLICK_HIGH_THRESHOLD;
	uint16_t lowLim = COMPUTED_FORCE_VALUE_BUTTON_CLICK_LOW_THRESHOLD;
	//Cirque_DebugOutApi_UART_Functions.SendByte(0xDC);
//	Cirque_DebugOutApi_UART_Functions.SendByteBuffer(&HapticConfig.computedHapticForce,2);

	if(HapticConfig.computedHapticForce > highLim)
	{
//		Cirque_DebugOutApi_UART_Functions.SendByte(0xDD);

		reportButtonDown = 0x80;


//		uint8_t temp = GET_FORCE_COUNTER_MAX_TRIES;
//		Cirque_DebugOutApi_UART_Functions.SendByte(0xCF);
//		Cirque_DebugOutApi_UART_Functions.SendByte(temp);
//		Cirque_DebugOutApi_UART_Functions.SendByte(getForceCounter);
//
//		if(getForceCounter < temp)//get the force a couple of times to avoid latch of button state
//		{
//
//			ret = HapticEvent_SendGetForce;
//			forceSendGetForce = true;
//			getForceCounter++;
//		}
//		else
//		{
//			getForceCounter = 0;
//		}

	}
	if(HapticConfig.computedHapticForce < lowLim)
	{
		//Cirque_DebugOutApi_UART_Functions.SendByte(0xDE);
		reportButtonDown = 0;
		getForceCounter = GET_FORCE_COUNTER_MAX_TRIES;//can stop getting the force if button is not latched
	}

	return ret;
}
int verifyResponsePayload(char * responseBuffer)
{
	int ret = HapticEvent_Idle;

	HapticPayloadFormat responseHeader = {0};
	uint16_t payloadLen = responseBuffer[5] ;
	memcpy(&responseHeader, responseBuffer, RESPONSE_BUFFER_LEN_NO_PAYLOAD + payloadLen);
	//uint16_t payloadLen = (uint16_t)((responseHeader.header.payloadLength_BE[0] << 8) | responseHeader.header.payloadLength_BE[1]);

	//Cirque_DebugOutApi_UART_Functions.SendByte( 0x0B);
	//Cirque_DebugOutApi_UART_Functions.SendByte( responseHeader.header.commandId);
	switch(responseHeader.header.commandId)
	{

	//for these commands the paylods are 0
		case haptic_api_command_reset://0x00
		{
			//ProcessResetResponse(responseBuffer);

			break;
		}
		case haptic_api_command_power_state://0x01
		{
			//ProcessSleepResponse(responseBuffer);

			break;
		}
		case haptic_api_command_play://0x02
		case haptic_api_command_enable_haptic://0x03
		case haptic_api_command_configure_press_force:
		case haptic_api_command_configure_press_feedback_intensity://0x05
		case haptic_api_command_configure_press_feedback_waveform://0x06
		case haptic_api_command_configure_release_force://0x07
		case haptic_api_command_configure_release_feedback_intensity://0x08
		case haptic_api_command_configure_release_feedback_waveform://0x09
		case haptic_api_command_set_mode:
//			if(payloadLen == 0)



			break;
	//the following commands have payloads
		case haptic_api_command_read_click_configuration://0x04
			if(payloadLen == sizeof(command_payload_read_click_configuration_t))
			{
				HapticConfig.clickConfig.pressForce = responseHeader.payload[0];
				HapticConfig.clickConfig.pressIntensity = responseHeader.payload[1];
				HapticConfig.clickConfig.pressWaveform = responseHeader.payload[2];
				HapticConfig.clickConfig.releaseForce = responseHeader.payload[3];
				HapticConfig.clickConfig.releaseIntensity = responseHeader.payload[4];
				HapticConfig.clickConfig.releaseWaveform = responseHeader.payload[5];

				stateMachineCurrentState = HapticEvent_WriteHapticClickConfig;
			}

			break;
		case haptic_api_command_read_firmware_version:

			HapticConfig.designName.designNameLength = (uint16_t)((responseBuffer[7] << 8) | responseHeader.payload[0]);
			//memcpy(&HapticConfig.designName.designNameByte[0], &responseHeader.payload[2], HapticConfig.designName.designNameLength);

			HapticConfig.firmwareVersion.fwVersionLength = (uint16_t)((responseHeader.payload[HapticConfig.designName.designNameLength + 2 + 1] << 8) | responseHeader.payload[HapticConfig.designName.designNameLength + 2]);
			//memcpy(HapticConfig.firmwareVersion.fwVersionByte, &responseHeader.payload[HapticConfig.designName.designNameLength + 4], HapticConfig.firmwareVersion.fwVersionLength);


			// Boreas-specific actions
			const uint8_t *ptr = responseHeader.payload;
            uint16_t nameLength;
			ptr = BE_get_u16(ptr, &nameLength);

			size_t copyLength = (sizeof(boreasConfig.name) < nameLength) ?
			        sizeof(boreasConfig.name) - 1 :
			        nameLength;
			memcpy(boreasConfig.name, ptr, copyLength);
			ptr += nameLength;

			uint16_t fwVerLength;
            ptr = BE_get_u16(ptr, &fwVerLength);

			copyLength = (sizeof(boreasConfig.firmware) < fwVerLength) ?
                    sizeof(boreasConfig.firmware) - 1 :
                    fwVerLength;
            memcpy(boreasConfig.firmware, ptr, copyLength);

            boreasConfig.waveform_count = 1;
            boreasConfig.curr_waveform_idx = 0;
            boreasConfig.waveform_name[0] = 'N';
            boreasConfig.waveform_name[1] = '/';
            boreasConfig.waveform_name[2] = 'A';
            boreasConfig.waveform_name[3] = '\0';

			if(startUpMode)
				ret = HapticEvent_ReadHapticClickConfig;


			break;
		case haptic_api_command_set_zone_reporting://0x0C



			break;
		case haptic_api_command_get_waveform_count://0x0D

			if(payloadLen == sizeof(command_payload_get_waveform_count_t))
			{

				HapticConfig.waveform_count = responseHeader.payload[0];

			}

			break;
		case haptic_api_command_get_haptic_profile_info:

			HapticConfig.hapticProfileInfo.hapticProfileLength = (uint16_t)((responseBuffer[7] << 8) | responseHeader.payload[0]);
			memcpy(HapticConfig.hapticProfileInfo.hapticProfile, &responseHeader.payload[2], HapticConfig.hapticProfileInfo.hapticProfileLength);

			break;
		case haptic_api_command_get_events:

			if(payloadLen == 0) //when the payload is 0, there are no more events
			{
				if(eventID > 0)
				{
					eventID = 0;
				}
				if(firstTimeGetEvents)
				{
					startUpMode = true;
					firstTimeGetEvents = false;
				}
			}
			else
			{

				ProcessEvent(responseBuffer);

			}
			break;
		case haptic_api_command_get_computed_force://0x10
			//Cirque_DebugOutApi_UART_Functions.SendByte(0xCE);
			if(payloadLen == 2)
			{
				//Cirque_DebugOutApi_UART_Functions.SendByte(0xCD);
				//Cirque_DebugOutApi_UART_Functions.SendByte(responseBuffer[7]);
				//Cirque_DebugOutApi_UART_Functions.SendByte(responseHeader.payload[0]);
				HapticConfig.computedHapticForce = (responseBuffer[7] << 8) | responseHeader.payload[0];

				ret = processButtonState();



			}

			break;
		case haptic_api_pass_data_to_haptic://0x4
		case haptic_api_get_passthru_response_from_haptic://0x41
//			Cirque_DebugOutApi_UART_Functions.SendByte( responseHeader.header.payloadLength_BE[1]);
//			Cirque_DebugOutApi_UART_Functions.SendByte( responseHeader.header.payloadLength_BE[0]);
//			Cirque_DebugOutApi_UART_Functions.SendByteBuffer(  (uint8_t*) &HapticApiPayload, RESPONSE_BUFFER_LEN_NO_PAYLOAD);
//			Cirque_DebugOutApi_UART_Functions.SendByte( HapticApiResponse[0]);
//			Cirque_DebugOutApi_UART_Functions.SendByte( HapticApiResponse[1]);
//			Cirque_DebugOutApi_UART_Functions.SendByte( HapticApiResponse[2]);
//			Cirque_DebugOutApi_UART_Functions.SendByte( HapticApiResponse[3]);
//			Cirque_DebugOutApi_UART_Functions.SendByte( HapticApiResponse[4]);
//			Cirque_DebugOutApi_UART_Functions.SendByte( HapticApiResponse[5]);
//			Cirque_DebugOutApi_UART_Functions.SendByteBuffer(  (uint8_t*) &HapticApiResponse[0], PayloadLength);
//

			//ret = HapticEvent_SendRead;
	//		Cirque_DebugOutApi_UART_Functions.SendByte( 0x41);
			//memset(HapticApiPassthruResponse, 0, sizeof(HapticApiPassthruResponse));
			//memcpy(HapticApiPassthruResponse, &HapticApiResponse[RESPONSE_BUFFER_LEN_NO_PAYLOAD], responseHeader.header.payloadLength_BE[0]);
			HapticApiPassthruResponseLen = responseHeader.header.payloadLength_BE[0];

			ret = HapticEvent_SetPassthroughFlag;
			break;
		case haptic_api_command_get_mode:
			if(payloadLen == sizeof(command_payload_get_mode_t))
			{
				HapticConfig.haptic_mode = responseHeader.payload[0];
			}
			last_watchdog_poll_timestamp = Cirque_GetTimestampUs();
			break;
		case haptic_api_command_write_click_configuration:



			break;
		default:
			break;
	}

	return ret;
}

void ProcessEvent(char * responseBuffer)
{


	switch(responseBuffer[6])
	{
			case haptic_api_event_boot:
				{
					HapticConfig.status.isBooted = 1;
					if(!modeSet)
					{
					hapticMode.normal_test = (FeedControl__IsFeedTypeRelative_ActiveInterface()) ? HAPTIC_TEST_MODE : HAPTIC_NORMAL_MODE;
					hapticMode.send_PTP_data = 1;
					SendSetMode(hapticMode);
					modeSet = true;
					}
				}


				break;
			case haptic_api_event_haptic_ic_error:


				if(responseBuffer[7] & (1 << 0))
				{
					HapticConfig.status.hapticErrShortCircuit = 1;
				}
				if(responseBuffer[7] & (1 << 1))
				{
					HapticConfig.status.hapticErrUVLO = 1;
				}
				if(responseBuffer[7] & (1 << 2))
				{
					HapticConfig.status.hapticErrIDAC = 1;
				}
				if(responseBuffer[7] & (1 << 3))
				{
					HapticConfig.status.hapticErrOVT = 1;
				}
				if(responseBuffer[7] & (1 << 4))
				{
					HapticConfig.status.hapticErrOverVoltage = 1;
				}

				SendResetCommand(RESET_BOS_ERROR);


				break;
			case haptic_api_event_click:
				if(responseBuffer[7] == 0) //released button state
				{
					resetButtonState();
				}
				if(responseBuffer[7] == 1) //pressed button state
				{
					setButtonState();
				}
				break;

			case haptic_api_event_warning:

				break;

			case haptic_api_event_change_mode:

				break;

			default:
				break;
		}
}

uint8_t ParseResponse()
{

	uint8_t ret = HapticEvent_Idle;
	bool headerOk = false;
	newResponse = false;
	HapticPayloadFormat responseHeader;
	memcpy(&responseHeader, &HapticApiResponseCheckSum[2], RESPONSE_BUFFER_LEN_NO_PAYLOAD);
//	Cirque_DebugOutApi_UART_Functions.SendByte(responseHeader.header.commandId);
//	Cirque_DebugOutApi_UART_Functions.SendByte(responseHeader.header.payloadLength_BE[0]);
//	Cirque_DebugOutApi_UART_Functions.SendByte(HapticApiResponse[0]);
//	Cirque_DebugOutApi_UART_Functions.SendByte(HapticApiResponse[1]);
//	Cirque_DebugOutApi_UART_Functions.SendByte(HapticApiResponse[2]);
//	Cirque_DebugOutApi_UART_Functions.SendByte(0xff);



	headerOk = verifyResponseHeader((HapticPayloadFormat *)&HapticApiPayload, &responseHeader);
	headerOk = true;
	//Cirque_DebugOutApi_UART_Functions.SendByte(0xfb);
//	Cirque_DebugOutApi_UART_Functions.SendByte(headerOk);

	ret = verifyResponsePayload((char * )(&HapticApiResponseCheckSum[2]));



	return ret;
}


void HapticAPI_SetPassThroughOutputDataReady()
{
	OutputPassThroughDataReady = true;
}

void HapticAPI_ResetPassThroughOutputDataReady()
{
	OutputPassThroughDataReady = false;
}
bool HapticAPI_GetPassThroughOutputDataReady()
{
	return OutputPassThroughDataReady;
}
bool HapticService_Boreas_GetPassthroughFlag()
{
	return passthroughResponseReady;
}
void HapticService_Boreas_ResetPassthroughFlag()
{
	passthroughResponseReady = false;
}
void HapticService_Boreas_SetPassthroughFlag()
{
	passthroughResponseReady = true;
}
#endif //ENABLE_HAPTICS
