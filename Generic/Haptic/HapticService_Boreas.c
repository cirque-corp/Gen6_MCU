/* 
 * HapticService.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#include "ProjectConfig.h"
#if (HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == HAPTIC_VENDOR_BOREAS)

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

#include "HapticService.h"

#include "HapticAPI.h"
#include "HidHandler_HapticInterface.h"
#include "HidHandler_WindowsHaptic.h"
#include "Utils.h"
#include "PlatformFunctions.h"
#include "HidHandler_PTP.h"


#include "SnowbirdAPI.h"

#include "I2cMasterHw.h"
#include "PowerManager.h"
#include "GpioIsrManager.h"
#include "HapticCommunication.h"

#include "FeedControl.h"

#include "CRQ_DebugOutApi_UART.h"

#include "STMUpdater.h"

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
#define DURATION_FOR_SEND_NEW_EVENT_CMD 100000
#define DURATION_FOR_SEND_NEW_EVENT_CMD_TIMEOUT DURATION_FOR_SEND_NEW_EVENT_CMD+5000

#define GET_FORCE_COUNTER_MAX_TRIES 10
#define WATCHDOG_POLLING_INTERVAL_US 1000000
#define WATCHDOG_FAIL_MAX  10

static const uint8_t hapticPassthroughReportHeader[] = {sizeof(uint8_t)+4, 0, HID_Rep_ID_HapticPassThrough};
static const uint8_t HapticReportHeader[] = {sizeof(HapticConfigType)+3, 0, HID_Rep_ID_BoreasHaptic};
static const uint8_t windowsReportHeader[] = {sizeof(uint8_t)+3, 0, HID_Rep_ID_WindowsHaptic};

static uint32_t timePassThruCommandSent = 0;
static bool forceSendGetForce = 0;
//static uint8_t clickPadEvent = 0;
static bool isHapticResponding = false;

static const uint8_t boreasReportHeader[] = {sizeof(BoreasConfigType)+3, 0, HID_Rep_ID_BoreasHaptic};
SnowbirdStatus g_status;
STMUpdaterStatus status;

static bool prevMouseMode = false;
static bool isMouseMode = true;
static command_payload_set_mode_t mode;
uint32_t last_watchdog_poll_timestamp;
static uint8_t watchdog_failCount;
bool isContactOnTouchpad;

static uint32_t cmdVerifyTimeOffset;
static uint8_t stateMachineCmdVerifyRetryState;
static uint8_t stateMachineCmdVerifyNextState;


extern HapticConfigType HapticConfig;
extern BoreasConfigType boreasConfig;
static WindowsConfigType windowsConfig;

void HapticService_Boreas_ProcessHIDGetFeature(CRQ_HidData_t *hidData)
{
    const uint32_t waitTimeUs = 10000;

    if(!isHapticResponding) return;

	boreasConfig.press_force = HapticConfig.clickConfig.pressForce | (HapticConfig.clickConfig.pressIntensity << 4);

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *)boreasReportHeader;
    hidData->lengths[0] = sizeof(boreasReportHeader);

    hidData->data[1] = (uint8_t*)&boreasConfig;
    hidData->lengths[1] = sizeof(boreasConfig);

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
        g_status.get_next_waveform = 1;
    }

    return;
}

void HapticService_ProcessHIDGetFeature2 (CRQ_HidData_t *hidData)
{
    const uint32_t waitTimeUs = 10000;
   // Cirque_DebugOutApi_UART_Functions.SendByte( sizeof(HapticConfig));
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
void HapticService_ProcessHIDSetFeature2(uint8_t *data, uint16_t length)
{
    if (length == 0)
    {
        return;
    }


  //  Cirque_DebugOutApi_UART_Functions.SendByte( 0x0e);
  //  Cirque_DebugOutApi_UART_Functions.SendByte( data[3]);
    uint16_t tempForce;
    switch (data[3])
    {
        case haptic_api_command_reset:
            ProcessSetFeature_Reset(data[4]);
            break;
        case haptic_api_command_power_state:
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
        case haptic_api_command_write_click_configuration:
        	ProcessSetFeature_Write_Click_Conifguration(&data[4]);
        	break;
        case haptic_api_command_read_firmware_version: //read info command
            ProcessSetFeature_Read_Firmware_Version(&data[4]);
            break;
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
        case haptic_api_command_set_mode:
        	ProcessSetFeature_Set_Mode(data[4]);
        	break;
        case haptic_api_command_get_mode:
        	ProcessSetFeature_Get_Mode(data[4]);
            break;

        default:
            break;
    }
}


void HapticService_ProcessHIDSetReport(uint8_t *data, uint16_t length)
{

	//memcpy(HapticApiPassthruResponse, data, length);
	//PassThroughOutputDataLength = length;
	//HapticAPI_SetPassThroughOutputDataReady();
}

void HapticService_ProcessHIDGetReport(CRQ_HidData_t *hidData)
{

    hidData->validCount = 2;
    hidData->data[0] = (uint8_t *)hapticPassthroughReportHeader;
    hidData->lengths[0] = sizeof(hapticPassthroughReportHeader);

    hidData->data[1] = (uint8_t*)&HapticApiPassthruResponse[0];
    hidData->lengths[1] = HapticApiPassthruResponseLen;

    hidData->data[2] = NULL;
    hidData->lengths[2] = 0;

}



void HapticService_ProcessWindowsHIDGetFeature(CRQ_HidData_t *hidData)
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

void HapticService_ProcessWindowsHIDSetFeature(uint8_t *data, uint16_t length)
{
	uint8_t feedback;


    if (length == 0)
    {
        return;
    }

    windowsConfig.feedback = data[3];

	windowsHapticEnable = true;
	feedback = data[3] / 25;
    HapticConfig.clickConfig.pressIntensity = feedback;
    HapticConfig.clickConfig.releaseIntensity = feedback;

    SendWriteClickConfiguration();

//	struct command_payload_configure_release_feedback_intensity_t release = {0};
//	struct command_payload_configure_press_intensity_t press = {0};
//	release.release_feedback_intensity = feedback;
//	press.press_intensity = feedback;
//
//	SendConfigureReleaseFeedbackIntensity(&release);
//	SendConfigurePressIntensity(&press);
}

bool IsI2cMasterBusy()
{
    I2cMasterStatus_t status = I2cMasterHw_GetStatus();

    return ((status & I2cMStatus_Busy) != 0) ? true : false;
}

void HapticService_Init(void)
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
    windowsHapticEnable = true;

    boreasConfig.status.deep_click_enabled = 1;

    newResponseReady = false;
    stateMachineCurrentState = HapticEvent_Idle;

#if (HAPTIC_CONTACT_REPORT_LENGTH_VARIABLE)
    variableLengthContactReport = true;
#endif

#if (HAPTIC_ALTERNATIVE_EVENT_PROCESS == 1)
	writeRead = false;
#endif

	isContactOnTouchpad = false;

	WindowsHaptic_RegisterCallbacks(
				HapticService_ProcessWindowsHIDGetFeature,
				HapticService_ProcessWindowsHIDSetFeature);
}

Contacts_t previousContacts;
//bool sendReadFlag = 0;
void HapticService_Run()
{
	//static uint32_t last_time = 0;
	uint32_t now;
	uint8_t previousState = stateMachineCurrentState;


	now = Cirque_GetTimestampUs();
	//Cirque_DebugOutApi_UART_Functions.SendByte(stateMachineCurrentState);
		switch(stateMachineCurrentState)
		{
		//Cirque_DebugOutApi_UART_Functions.SendByte(stateMachineCurrentState);


		case HapticEvent_Idle:
		{
//		sendReadFlag = 1;

			 if( (_GPIO.DATA_IN & (1 << HAPTIC_CLIENT_DR_ICIO)) == 0 )
			 {

			    boreasConfig.status.boot_state = 1;
			    stateMachineCurrentState = HapticEvent_SendGetEventCmd; // ready to query what's going when Haptic DR pullLow


			 }
			 else
			 {
				 if(eventID > 0)
				 {
					 eventID = 0;
				 }
//				 modifyTimeCommandSent = true;
				 // Check if Olympus is sending contact reports to PTP, is Windows touchpad setting on / off
				 if(HidPTP_GetEnableContactReport())
				 {
					 if(contactsReady == ready && !startUpMode)
					 {
						 contactsReady = in_use;
						 SendHapticContactsEvent(contactsBuffer, true, contactsPacketSize, true);
						 if(ErrorFlags.sendTouchEvent_error)
						 {
							 contactsReady = ready;
						 }
						 else
						 {
							 contactsReady = not_in_use;
						 }
					 }
				 }
				 else
				 {
					 if(HapticConfig.status.hapticEnabled)
					 {
						 contactsReady = not_in_use;
						 SendHapticContactLiftOff(true);
						 HapticConfig.status.hapticEnabled = 0;
					 }
				 }
			 }

			 if(startUpMode)
			 {
				 stateMachineCurrentState = HapticEvent_ReadInfoRequest;
			 }

//			//If touchpad in mouse mode, enable haptic test mode to remove delay for belt calibration
			isMouseMode = FeedControl__IsFeedTypeRelative_ActiveInterface(); //relative == mouse, absolute == PTP
			if(isMouseMode != prevMouseMode)
			{
				stateMachineCurrentState = HapticEvent_SendSetModeCmd;
			}

			if(powerStateChangeRequest)
			{
				stateMachineCurrentState = HapticEvent_SendPowerStateCmd;
			}

			 //If the transaction returned an error, send again
			 if(ErrorFlags.sendReset_error)
			 {
				 SendResetCommand(reset_mask_copy);
			 }
			 else if(ErrorFlags.sendPowerState_error)
			 {
				 SendPowerStateCmd(nextPowerState);
			 }
			 else if(ErrorFlags.sendReadClickConfig_error)
			 {
				 SendReadClickConfiguration();
			 }
			 else if(ErrorFlags.sendWriteClickConfig_error)
			 {
				 SendWriteClickConfiguration();
			 }
			 else if(ErrorFlags.sendReadInfo_error)
			 {
				 SendReadFirmwareVerion();
			 }
			 else if(ErrorFlags.sendGetNumProfile_error)
			 {
				 SendGetWaveformCount();
			 }
			 else if(ErrorFlags.sendGetProfileInfo_error)
			 {
				 SendGetHapticProfileInfo(hapticProfileIndexCopy);
			 }
			 else if(ErrorFlags.sendGetEvent_error)
			 {
				 SendGetEventCmd();
			 }
			 else if(ErrorFlags.sendTouchEvent_error)
			 {
				 contactsReady = in_use;
				 SendHapticContactsEvent(touchEvent_outBufferCopy, touchEvent_writeReadCopy, touchEvent_lenCopy, true);
				 contactsReady = not_in_use;
			 }
			 else if(ErrorFlags.sendLiftOff_error)
			 {
				 SendHapticContactLiftOff(true);
			 }

			 //haptic MCU polling
			 bool hasPollTimeExpired = (now - last_watchdog_poll_timestamp) > WATCHDOG_POLLING_INTERVAL_US? true : false;

			 if((stateMachineCurrentState == HapticEvent_Idle) && (hasPollTimeExpired) && (I2cMasterHw_GetStatus() == I2cMStatus_Idle)
					 && (currPowerState == RunningMode) && (!isContactOnTouchpad) && (!inhibitSendContacts))
			 {
				 watchdog_failCount = 0;
				 stateMachineCurrentState = HapticEvent_SendGetModeCmd;
			 }
			break;
		}
//		case HapticEvent_SendGetForce:
//		{
//			if (((now - timeCommandSent)> DURATION_FOR_GET_FORCE) || forceSendGetForce)
//			{
//				forceSendGetForce= 0 ;
//				SendGetComputedForceCmd();
//				stateMachineCurrentState = HapticEvent_ParseResponse;
//			}
//			else if((now - timeCommandSent) > DURATION_FOR_GET_FORCE_TIMEOUT)
//			{
//				reportButtonDown = 0;
//				stateMachineCurrentState = HapticEvent_Idle;
//			}
//
//			break;
//		}
		case HapticEvent_SendGetEventCmd:
		{
			if ((now - timeCommandSent)> DURATION_FOR_READ) // && (/*getDrAsserted() ||*/ sendReadFlag))//(_GPIO.DATA_IN & (1 << HAPTIC_CLIENT_DR_ICIO)) == 0 )
			{
//				sendReadFlag = 0;
			//	Cirque_DebugOutApi_UART_Functions.SendByte(0xCA);
			//	Cirque_DebugOutApi_UART_Functions.SendByte(RESPONSE_BUFFER_LEN_NO_PAYLOAD + numberOfBytesToRead);
				//SendReadContactResponse(RESPONSE_BUFFER_LEN_NO_PAYLOAD + numberOfBytesToRead);

				SendGetEventCmd();
				if(!ErrorFlags.sendGetEvent_error)
				{
					inhibitSendContacts = true;
					stateMachineCmdVerifyRetryState = HapticEvent_SendGetEventCmd;
					stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					cmdVerifyTimeOffset = DURATION_FOR_READ;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}
			}
			else if((now - timeCommandSent) > DURATION_FOR_READ_TIMEOUT)
			{
				stateMachineCurrentState = HapticEvent_Idle;
			}
			break;

		}
		case HapticEvent_SendRead:
		{
			I2cMasterStatus_t i2cStatus = I2cMasterHw_GetStatus();

			if ((now - timeCommandSent)> DURATION_FOR_READ )//&& (/*getDrAsserted() ||*/ sendReadFlag))//(_GPIO.DATA_IN & (1 << HAPTIC_CLIENT_DR_ICIO)) == 0 )
			{
				if((i2cStatus & I2cMStatus_Busy) != 0)
				{
				   // Keep trying until I2C is done
					stateMachineCurrentState = HapticEvent_SendRead;
			    }
				else if(i2cStatus == I2cMStatus_Idle)
				{
//					sendReadFlag = 0;
					Cirque_Status_t I2cMasterHw_Transact_Status = SendRead();
					if(I2cMasterHw_Transact_Status == Cirque_OK)
					{
						inhibitSendContacts = false;
						stateMachineCurrentState = HapticEvent_ParseResponse;
					}
					else if(I2cMasterHw_Transact_Status == Cirque_ErrorParameter)
					{
						stateMachineCurrentState = HapticEvent_SendRead;
					}
					else if(I2cMasterHw_Transact_Status == Cirque_ErrorResource)
					{
						stateMachineCurrentState = HapticEvent_SendRead;
					}
				}
				else
				{
					stateMachineCurrentState = HapticEvent_Idle;
				}
			}
			else if((now - timeCommandSent) > DURATION_FOR_READ_TIMEOUT)
			{
				stateMachineCurrentState = HapticEvent_Idle;
			}
			break;

		}
		case HapticEvent_ParseResponse:
		{
			// Cirque_DebugOutApi_UART_Functions.SendByte(0xCF);
			 //stateMachineCurrentState = HapticEvent_Idle;responseParserTimeCompensaion

            I2cMasterStatus_t i2cStatus = I2cMasterHw_GetStatus();
            //Cirque_DebugOutApi_UART_Functions.SendByte(i2cStatus);

		   if ((now - timeCommandSent) > DURATION_FOR_PARSING_PACKET)
		   {
		       if((i2cStatus & I2cMStatus_Busy) != 0)
		       {
		           // Keep trying until I2C is done
		       }
		       else if(i2cStatus == I2cMStatus_Idle)
		       {
		           // Cirque_DebugOutApi_UART_Functions.SendByte(0xCB);
                    responseParserTimeCompensaion = DURATION_FOR_PARSER_COMPENSATION;
                    stateMachineCurrentState = ParseResponse();
                    isHapticResponding = true;

//                    if (clickPadEvent==1)
//                    {
//                        stateMachineCurrentState = HapticEvent_GetClickEventCmd;
//                        clickPadEvent=0;
//
//                    }
               }
		       else
		       {
                   stateMachineCurrentState = HapticEvent_Idle;
		       }

			}
//			if((now - timeCommandSent) > DURATION_FOR_PARSE_TIMEOUT)
//			{
//				stateMachineCurrentState = HapticEvent_Idle;
//			}

			  break;
		}
//		  case HapticEvent_GetClickEventCmd:
//		  {
//			  if ((now - timeCommandSent)> DURATION_FOR_PARSING_PACKET)
//			  {
//				  SendGetClickEventCmd();
//
//				  stateMachineCurrentState = HapticEvent_ParseResponse;
//			  }
//
//			  break;
//
//		  }
		  case HapticEvent_SendReadPassthruResponse:
		  {
			 // Cirque_DebugOutApi_UART_Functions.SendByte(0xCC);
			  //Cirque_DebugOutApi_UART_Functions.SendByte(getTxDone());

				if ((now - timeCommandSent)> DURATION_FOR_READ_PASSTHRU_RESPONSE  && !IsI2cMasterBusy())//&& (/*getDrAsserted() ||*/ sendReadFlag))//(_GPIO.DATA_IN & (1 << HAPTIC_CLIENT_DR_ICIO)) == 0 )
				{
					timePassThruCommandSent = now;
//					sendReadFlag = 0;
					numberOfBytesToRead = 64;
					if(SendRead() == Cirque_OK)//if success
					{
						stateMachineCurrentState = HapticEvent_SetPassthroughFlag;
						//SetPassthroughFlag();//delete
						HapticDr_Clear();

					}
					else
					{
						stateMachineCmdVerifyRetryState = HapticEvent_SendReadPassthruResponse;
						stateMachineCmdVerifyNextState = HapticEvent_SetPassthroughFlag;
						cmdVerifyTimeOffset = DURATION_FOR_READ_PASSTHRU_RESPONSE;
						stateMachineCurrentState = HapticEvent_Cmd_Verify;
					}

				}
				else if((now - timeCommandSent) > DURATION_FOR_READ_PASSTHRU_RESPONSE_TIMEOUT)
				{
					stateMachineCurrentState = HapticEvent_Idle;
					//Cirque_DebugOutApi_UART_Functions.SendByte(0xDE);
				}
				break;
		  }
		  case HapticEvent_SetPassthroughFlag:
		  {
			  if ((now - timePassThruCommandSent)> DURATION_FOR_SETTING_PASSTHRU_FLAG)
			  {

			      HapticService_Boreas_SetPassthroughFlag();
				  stateMachineCurrentState = HapticEvent_Idle;

			  }

			  break;

		  }
		  case  HapticEvent_ReadInfoRequest:
		  {

			//	if ((now - timeCommandSent)> DURATION_FOR_READ )
		//		{

				SendReadFirmwareVerion();
				if(!ErrorFlags.sendReadInfo_error)
				{
					stateMachineCmdVerifyRetryState = HapticEvent_ReadInfoRequest;
					stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					cmdVerifyTimeOffset = 0;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}

			//	}
			//	else if((now - timeCommandSent) > DURATION_FOR_READ_TIMEOUT)
			//	{
				//	stateMachineCurrentState = HapticEvent_Idle;
				//}
			  break;
		  }
		  case HapticEvent_Cmd_Verify:
			{
				I2cMasterStatus_t i2cStatus = I2cMasterHw_GetStatus();
				if((i2cStatus & I2cMStatus_Error) != 0)
				{
					timeCommandSent = now - cmdVerifyTimeOffset;
					stateMachineCurrentState = stateMachineCmdVerifyRetryState;
				}
				else if(i2cStatus == I2cMStatus_Idle)
				{
					if(stateMachineCmdVerifyRetryState == HapticEvent_SendGetEventCmd)
					{
						eventID++;
					}
					stateMachineCurrentState = stateMachineCmdVerifyNextState;
				}
				break;
			}
		  case HapticEvent_ReadHapticClickConfig:
		  {
			  if(startUpMode)
			  {
			  		startUpMode = false;
			  }
			//  stateMachineCurrentState = HapticEvent_Idle;
			 if ((now - timeCommandSent)> DURATION_FOR_SEND_NEW_EVENT_CMD )
			 {

			 	SendReadClickConfiguration();
				if(!ErrorFlags.sendReadClickConfig_error)
				{
					stateMachineCmdVerifyRetryState = HapticEvent_ReadHapticClickConfig;
					stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					cmdVerifyTimeOffset = DURATION_FOR_SEND_NEW_EVENT_CMD;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}


			 }
			  break;
		  }
		  case HapticEvent_WriteHapticClickConfig:
		  {
			    SendWriteClickConfiguration();
				if(!ErrorFlags.sendWriteClickConfig_error)
				{
					stateMachineCmdVerifyRetryState = HapticEvent_WriteHapticClickConfig;
					stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					cmdVerifyTimeOffset = 0;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}
			    break;
		  }
		  case HapticEvent_FirmwareUpdate:
		  {
			    if (g_status.fw_update)
			    {
					PowerManager_CantSuspend();
					//-------------------------------
					// In STM32 firmware update mode.
					//-------------------------------
					if(!g_status.fwu_init_done)
					{
						//---------------------------------------------------
						// turn STM32 to bootloader mode and sync serial baud
						//---------------------------------------------------
						status = STMUpdater_RunInitStateMachine(false);

						if (status == STMUpdaterStatus_InitComplete)
						{
							g_status.fwu_init_done = 1;
						}
					}
					else
					{
						//----------------------------------------------
						// relay serial data (from HID) to STM32
						// The reply from STM32 is handled by Uart0Isr()
						//----------------------------------------------
						STMUpdater_SendBuff();
					}
			    }
			    else
			    {
			    	stateMachineCurrentState = HapticEvent_Idle;
			    	last_watchdog_poll_timestamp = Cirque_GetTimestampUs();
			    }
			  break;
		  }

		  case HapticEvent_SendSetModeCmd:
		  {
			  //relative == mouse, absolute == PTP
			    mode.normal_test = (FeedControl__IsFeedTypeRelative_ActiveInterface()) ? HAPTIC_TEST_MODE : HAPTIC_NORMAL_MODE;
			    mode.send_PTP_data = 1;
			    SendSetMode(mode);
				if(!ErrorFlags.sendSetMode_error)
				{
					stateMachineCmdVerifyRetryState = HapticEvent_SendSetModeCmd;
					stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					cmdVerifyTimeOffset = 0;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}
				prevMouseMode = isMouseMode;
			    break;
		  }
			case HapticEvent_SendPowerStateCmd:
			{
			    SendPowerStateCmd(nextPowerState);
				powerStateChangeRequest = false;
				currPowerState = nextPowerState;
				if(!ErrorFlags.sendPowerState_error)
				{
					stateMachineCmdVerifyRetryState = HapticEvent_SendPowerStateCmd;
					if(nextPowerState == RunningMode)
					{
						stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					}
					else
					{
						stateMachineCmdVerifyNextState = HapticEvent_Idle;
					}
					cmdVerifyTimeOffset = 0;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}

			  break;
		  }
			case HapticEvent_SendGetModeCmd:
			{
				SendGetMode();
				if(!ErrorFlags.sendGetMode_error)
				{
					stateMachineCmdVerifyRetryState = HapticEvent_SendGetModeCmd_retry;
					stateMachineCmdVerifyNextState = HapticEvent_SendRead;
					cmdVerifyTimeOffset = 0;
					stateMachineCurrentState = HapticEvent_Cmd_Verify;
				}
				break;
			}
			case HapticEvent_SendGetModeCmd_retry:
			{
				watchdog_failCount++;
				if(watchdog_failCount > WATCHDOG_FAIL_MAX)
				{
					stateMachineCurrentState = HapticEvent_ResetSTM;
				}
				else
				{
					stateMachineCurrentState = HapticEvent_SendGetModeCmd;
				}
				break;
			}
			case HapticEvent_ResetSTM:
			{
				PowerManager_CantSuspend();
				//---------------------------------------------------
				// Reset STM32
				//---------------------------------------------------
				status = STMUpdater_RunInitStateMachine(true);

				if (status == STMUpdaterStatus_InitComplete)
				{
					stateMachineCurrentState = HapticEvent_Idle;
				}
				break;
			}

//		  case HapticEvent_InterimIdle:
//		  {
//			 // Check if Olympus is sending contact reports to PTP, is Windows touchpad setting on / off
//			 if(HidPTP_GetEnableContactReport())
//			 {
//				 if(contactsReady == true && !startUpMode)
//				 {
//					 SendHapticContactsEvent(contactsBuffer, true, contactsPacketSize, false);
//					 contactsReady = false;
//				 }
//			 }
//			 else
//			 {
//				 if(HapticConfig.status.hapticEnabled)
//				 {
//					 contactsReady = false;
//					 SendHapticContactLiftOff(false);
//					 HapticConfig.status.hapticEnabled = 0;
//				 }
//			 }



//			  if ((now - timeCommandSent) > interimWaitTime )
//			  {
//				  stateMachineCurrentState = stateMachinePostInterimState;
//			  }
//			  else if(ErrorFlags.sendTouchEvent_error)
//			  {
//				  SendHapticContactsEvent(touchEvent_outBufferCopy, touchEvent_writeReadCopy, touchEvent_lenCopy);
//			  }
//			  break;
//		  }

		  default:

			  break;


	}
	if(stateMachineCurrentState != HapticEvent_Idle)
	{
		PowerManager_CantSuspendLowPower();
	}
	if(previousState != stateMachineCurrentState)
	{
		PowerManager_CantSuspend();
	}


//		if( HapticAPI_GetPassThroughOutputDataReady() )
//		{
//			//Cirque_DebugOutApi_UART_Functions.SendByte(0xD0);
//			SendPassthroughData(HapticApiPassthruResponse, PassThroughOutputDataLength);
//			HapticAPI_ResetPassThroughOutputDataReady();
//			verifyRead = true;
//		}
}


//Boreas Section

///HID FeatureReport SetFeatures///////////////////////////////////////////////
void BoreasProcessSetFeature_Reset(uint8_t mask);
void BoreasProcessSetFeature_Sleep(uint8_t mask);
//static void ProcessSetFeature_Play(uint8_t *data);
void BoreasProcessSetFeature_ConfigService(uint8_t data);
void BoreasProcessSetFeature_ConfigDeepClick(uint8_t *data);
void BoreasProcessSetFeature_FirmwareUpgrade(void);
void BoreasProcessSetFeature_SetMode(uint8_t mode);
//void BoreasService_BeginFWUpdate(void);
//void BoreasService_EndFWUpdate(void);

void HapticService_Boreas_ProcessHIDSetFeature(uint8_t *data, uint16_t length)
{
    if (length == 0)
    {
        return;
    }

    switch (data[3])
    {
        case SnowbirdCmd_Reset:
        	BoreasProcessSetFeature_Reset(data[4]);
            break;
        case SnowbirdCmd_Sleep:
        	BoreasProcessSetFeature_Sleep(data[4]);
            break;
        case SnowbirdCmd_Play:
            //ProcessSetFeature_Play(&data[4]);
            break;
        case SnowbirdCmd_ConfigService:
        	BoreasProcessSetFeature_ConfigService(data[4]);
            break;
        case SnowbirdCmd_ConfigDeepClick:
        	BoreasProcessSetFeature_ConfigDeepClick(&data[4]);
            break;
        case SnowbirdCmd_FirmwareUpgrade:
        	BoreasProcessSetFeature_FirmwareUpgrade();
            break;
        case SnowbirdCmd_SetMode:
        	BoreasProcessSetFeature_SetMode(data[4]);
            break;
        default:
            break;
    }
}


void BoreasProcessSetFeature_Reset(uint8_t mask)
{
    SendResetCommand(mask);
    if (((ResetBitField)mask).stm32)
    {
        //boreasConfig.status.boot_state = 0;
        g_status.isAwake = false;
    }

}


void BoreasProcessSetFeature_Sleep(uint8_t mask) //call haptic service notify of power change
{
    SendPowerStateCmd(mask);
    if (((SleepBitField)mask).stm32)
    {
    	g_status.isAwake = false;
        boreasConfig.status.stm32_sleep = 1;
        //boreasConfig.status.boot_state = 0; //Only set boot state to 0 on sleep command, set to 1 upon any response
    }
    else
    {
    	g_status.isAwake = true;
        boreasConfig.status.stm32_sleep = 0;
    }
    if (((SleepBitField)mask).bos1901)
    {
        boreasConfig.status.bos1901_sleep = 1;
    }
    else
    {
        boreasConfig.status.bos1901_sleep = 0;
    }
}


//static void ProcessSetFeature_Play(uint8_t *data)
//{
//    uint8_t strength; //FeedbackStrength
//    uint8_t waveform; //WaveformTypes
//    uint8_t cycles;
//
//    strength = data[0];
//    waveform = data[1];
//    cycles = data[2];
//
//    SendPlayCmd(strength, waveform, cycles);
//}


void BoreasProcessSetFeature_ConfigService(uint8_t data)
{
//    ConfigServiceBitfield mask;
//    mask.composite = data;
//    SendConfigServiceCmd(mask);
//    boreasConfig.status.deep_click_enabled = mask.deepclick;
}


void BoreasProcessSetFeature_ConfigDeepClick(uint8_t *data)
{

    windowsConfig.feedback = data[1] * 25;

    if (g_status.hapticDisabled == 1)
    {
        windowsConfig.feedback = 0;
    }


//    SendConfigDeepClickCmd(
//    		data[0],
//            data[1],
//            data[2],
//            data[3],
//            data[4],
//            data[5]);

    HapticConfig.clickConfig.pressForce = data[0];
    HapticConfig.clickConfig.pressIntensity = data[1];
    HapticConfig.clickConfig.pressWaveform = data[2];
	HapticConfig.clickConfig.releaseForce = data[3];
	HapticConfig.clickConfig.releaseIntensity = data[4];
	HapticConfig.clickConfig.releaseWaveform = data[5];
	SendWriteClickConfiguration();
}


uint8_t HapticService_Boreas_GetUpdaterStatus(void)
{
    return g_status.fwu_init_done << 1 |  g_status.fw_update;
}


#if (STMUPDATER_SW_ENTRY == 1)
////4 bytes are for framing bytes and checksum
//#define MAX_PACKET_SIZE (SNOWBIRD_CMD_MAX_SIZE + sizeof(BCS_Frame) + 4)
//uint8_t g_sequenceNumber = 0;

void BoreasService_SendFirmwareUpgradeCmd() //this is used as the software upgrade, we are going to set the STM boot state by toggling the GPIO
{
	// ? maybe use SendPassthroughData(uint8_t *data, uint16_t length)

//    BCS_Frame *frame;
//    SnowbirdPayloadFormatV1 *cmd;
//    uint16_t frame_length;
//    uint16_t cmd_length;
//
//    uint8_t snowbird_data[MAX_PACKET_SIZE];
//    frame = (BCS_Frame *)snowbird_data;
//    cmd = (SnowbirdPayloadFormatV1 *)frame->payload;
//
//    BuildSnowbirdFirmwareUpgradeCmd(cmd, g_sequenceNumber++);
//    BE_get_u16(cmd->payloadLength_BE, &cmd_length);
//    frame_length = cmd_length + sizeof(SnowbirdPayloadFormatV1);
//
//    BE_set_u16(frame->length_BE, frame_length);
//    SendFrame(frame);
}
#endif

void BoreasProcessSetFeature_FirmwareUpgrade(void)
{
#if (STMUPDATER_SW_ENTRY == 1)
    BoreasService_SendFirmwareUpgradeCmd();
#endif
    boreasConfig.status.boot_state = 0;
    boreasConfig.status.fw_upgrade_mode = 1;
    HapticService_Boreas_BeginFWUpdate();
}


void BoreasProcessSetFeature_SetMode(uint8_t test_mode)
{

	mode.normal_test = test_mode;
	mode.send_PTP_data = 0;
	SendSetMode(mode);

}

void HapticService_Boreas_BeginFWUpdate(void)
{
	inhibitSendContacts = true;
    g_status.fw_update = 1;
    g_status.fwu_init_done = 0;
    stateMachineCurrentState = HapticEvent_FirmwareUpdate;
}

extern bool firstTimeGetEvents;
void HapticService_Boreas_EndFWUpdate(void)
{
    STMResetLow();
    g_status.fw_update = 0;
    g_status.fwu_init_done = 0;
    stateMachineCurrentState = HapticEvent_Idle;
    firstTimeGetEvents = true;
    STMResetHigh();
    inhibitSendContacts = false;
}


#endif //ENABLE_HAPTICS
