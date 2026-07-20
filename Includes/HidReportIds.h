/** @file */

#ifndef __HID_REPORT_IDS_H__
#define __HID_REPORT_IDS_H__

/** Commonly used Cirque report IDs */
typedef enum {
	HID_Rep_ID_unknown = 0,
	HID_Rep_ID_ignore = 0,
	
    HID_Rep_ID_Touchpad = 1,
    HID_Rep_ID_DeviceCapabilities = 2,
    HID_Rep_ID_PTP_HQA = 3,
    HID_Rep_ID_InputMode = 4,
    HID_Rep_ID_ReportSelect = 5,
    HID_Rep_ID_Mouse = 6,
    HID_Rep_ID_FWUpdate = 7,
    HID_Rep_ID_Keyboard = 8,
    HID_Rep_ID_AbsoluteMode = 9,
    HID_Rep_ID_Consumer = 10,
    HID_Rep_ID_SHA256 = 11,
    HID_Rep_ID_Radial = 12,
    HID_Rep_ID_Serial = 13,
	HID_Rep_ID_CustomMeas = 14,
	HID_Rep_ID_SpiderMeas = 15,
    HID_Rep_ID_Collaboration = 16,  //Yellowstone F1 only see 22
    HID_Rep_ID_BoreasHaptic = 17, // Shares ID with HapticInterface
	HID_Rep_ID_HapticInterface = 17,
	HID_Rep_ID_SerialPassthrough  = 18,    /// > 14 need special treatment?
	HID_Rep_ID_WindowsHaptic = 19,

    HID_Rep_ID_Digitizer = 20,
    
    HID_Rep_ID_ReportDescriptor = 21,
    HID_Rep_ID_CTP2 = 22,

	HID_Rep_ID_HapticPassThrough = 23,

	HID_Rep_ID_HapticDynamicPalmRejction = 24,

	HID_Rep_ID_AdaptiveTouchMode = 25,

    HID_Rep_ID_DebugString = 29,
    
    HID_Rep_ID_Ext_Access_Legacy = 50,
    HID_Rep_ID_Ext_Access_Raw_Legacy = 51,

	HID_Rep_ID_GuisePipe = 240,
	
	HID_Rep_ID_reserved0 = 254,
	HID_Rep_ID_reserved_hid_reset = 255,
    
    // ALPS report IDs
    HID_Rep_ID_Alps_Feature = 14, //5,
	HID_Rep_ID_Alps_StickPointerAbs = 15, //6,
} Hid_ReportId_t;

#endif //__HID_REPORT_IDS_H__
