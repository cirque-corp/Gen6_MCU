
#include "Hid.h"
#include "HidHandler_ExtendedAccess.h"
#include "HidHandler_FwUpdate.h"
#include "HidHandler_ExtendedAccess.h"
#include "HidHandler_ExtendedAccessRaw.h"

#include "HidHandler_Serial.h"
#include "CRQ_DebugOutApi_HIDSerial.h"

#include "CustomMeas_Olympus.h"

#include "Config.h"
#include "ExtAccess_DebugData.h"
#include "ExtAccess_MeasInterfaces.h"
#include "ExtAccess_PeripheralInterfaces.h"

#include "HidInfo.h"

#include "ProjectConfig.h"

static const uint8_t ReportDescriptors[] = CONCATENATE_HID_REPORTS(\
		HID_REPORTS_FW_UPDATE,\
		HID_REPORTS_CUSTOMMEAS,\
		);


ExtAccess_Handler_t CONST_API ExtAccessTopLevelHandlers[ExtAccess_Max] = {
	[ExtAccess_Configuration] = Config_ExtAccessTopLevelHandler,
	[ExtAccess_Debug] = ExtAccess_DebugData,
	[ExtAccess_Measurement] = ExtAccess_MeasInterfaces,
	[ExtAccess_Peripheral] = ExtAccess_PeripheralInterfaces,
};


static const HidHandler_IdHandlerPair_t *const output_report_handler_pair[] = {
    //&HidHandler_Serial_OutputReport,
};

static const HidHandler_IdHandlerPair_t *const feature_report_handler_pair[] = {
    &HidHandler_ExtendedAccess,
    &HidHandler_ExtendedAccessRaw,
    &HidHandler_FwUpdate,
};

static const Hid_ReportHandlers_t  hid_report_handlers = {
    .outputHandlerCount = sizeof(output_report_handler_pair) / sizeof(output_report_handler_pair[0]),
    .OutputReportHandlers = output_report_handler_pair,
    .featureHandlerCount = sizeof(feature_report_handler_pair) / sizeof(feature_report_handler_pair[0]),
    .FeatureReportHandlers = feature_report_handler_pair,
};

static const Hid_InitData_t       HidInitInfo = {
    .vendorId = PROJECT_VID,
    .productId =  PROJECT_PID,
    .revisionId = PROJECT_ID,
    .manufacturer = "Cirque",
    .product = "CustomMeas",
    .serialNumber = "0123AB",
    .maxInputReportLength = 30,
    .maxOutputReportLength = 0,
    .maxResponseLength = 122,
    .reportCount = 0,
    .reportDescriptorLength = sizeof(ReportDescriptors),
    .reportDescriptor = ReportDescriptors,
    .inputReportFormatters = NULL,
    .reportHandlers = &hid_report_handlers,
};

//void HidSerial_ByteReceivedCallback ( uint8_t data )
//{
//	HIDSerial_RxCallback(&data, 1);
//}

//uint8_t HidSerialOutboundBuffer[1000];
//uint8_t HidSerialInboundBuffer[1000];

CRQ_HID_t InitHidAndReportHandlers(Sensor_t *sensor)
{
    CRQ_HID_t hHID;

    hHID = Cirque_Hid.Init(sensor, &HidInitInfo);

	//HidSerial_Init( HidSerial_ByteReceivedCallback, hHID, &Cirque_Hid,
	//		HidSerialOutboundBuffer, sizeof(HidSerialOutboundBuffer),
	//		HidSerialInboundBuffer, sizeof(HidSerialInboundBuffer));

    return hHID;
}
