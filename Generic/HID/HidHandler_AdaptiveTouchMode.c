/*
 * HidHandler_AdaptiveTouchMode.c
 *
 * Copyright (c) 2025 Cirque Corp. Restrictions apply.
 * See: www.cirque.com/sw-license
 */

#include <string.h>
#include <stdint.h>

#include "HapticService.h"
#include "Hid.h"
#include "HidHandler_AdaptiveTouchMode.h"
#include "LegacyXYF.h"
#include "Config_Plugin_XYFTrack.h"
#include "ProjectConfig.h"

//uint8_t adaptiveTouchMode = 0;

//bit mask for the number of supported fingers.
#define NUM_F_MASK (((uint8_t) 1 << NUM_SUPPORTED_FINGERS) - 1)

void ApplyAdaptiveTouchMode(Contacts_t *contactData) {
	static uint8_t lastContact = 0;	//Mask of the last contact allowed through.
	uint8_t I;
    
	const ConfigDataHeader_t* XYFTrackROCfg = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_XYFTrack, 0));
	Config_Plugin_XYFTrack_RW_t* XYFTrackRWCfg = (Config_Plugin_XYFTrack_RW_t*)XYFTrackROCfg->rwData;

	if ((XYFTrackRWCfg->palmControl3 & PalmControl3_AdaptiveTouchMode) == 0) {
	//if((GlobalConfig_RW.fingerFinder.palmControl3 & PalmControl3_AdaptiveTouchMode) == 0) {
        return;
    }

	//Is the lastContact still a valid contact?
	if (lastContact & contactData->contactValidMask){
		//use it
		contactData->contactValidMask = lastContact;
	} else {
		//if not, find a new contact, oldest is probably best.
		//left shift I through each position till a contact is found.
		for(I = 0x01; I <= NUM_F_MASK; (I <<= 1))
		{
			if (contactData->contactValidMask & I){
				//found a contact, mask out the others, save it for next time.
				contactData->contactValidMask = I;
				lastContact = I;
			}
		}//for(I)
	}//else(lastContact)

	//contactData->contactValidMask &= 0x01;

	//ignore palming of our chosen contact
	contactData->largeContactMask &= ~contactData->contactValidMask;


}

//Read HID report for Adaptive Touch Mode flag
osStatus FeatureReportHandler_AdaptiveTouchMode(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData)
{
    osStatus status = osErrorParameter;
    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        status = osOK;
    }

	const ConfigDataHeader_t* XYFTrackROCfg = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_XYFTrack, 0));
	Config_Plugin_XYFTrack_RW_t* XYFTrackRWCfg = (Config_Plugin_XYFTrack_RW_t*)XYFTrackROCfg->rwData;


    if ((requestType == HID_Req_SetReport) &&
        (hidData != NULL))
    {
        if(hidData->validCount == 1
        		&& hidData->lengths[0] == 4
				&& hidData->data[0][3] == 1) {
        	//Set Adaptive Touch Mode
			XYFTrackRWCfg->palmControl3 |=  PalmControl3_AdaptiveTouchMode;
        }else if(hidData->validCount == 1
        		&& hidData->lengths[0] == 4
				&& hidData->data[0][3] == 0) {
        	//Clear Adaptive Touch Mode
			XYFTrackRWCfg->palmControl3 &=  ~PalmControl3_AdaptiveTouchMode;
        }

        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;

        status = osOK;
    }
    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_AdaptiveTouchMode_FeatureReport =
{
    .id = HID_Rep_ID_AdaptiveTouchMode,
    .Handler = FeatureReportHandler_AdaptiveTouchMode,
};
