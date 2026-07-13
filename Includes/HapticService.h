/* 
 * Haptic_service.h
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */
#ifndef Haptic_SERVICE_H_
#define Haptic_SERVICE_H_

#if (HAPTIC_FEATURE == 1)

#include <stdint.h>
#include "Hid.h"
#include "HapticAPI.h"


#if (HAPTIC_VENDOR_ID != HAPTIC_VENDOR_BOREAS)
/** HapticStatus */
typedef union
{
    struct
    {
        uint32_t isAwake                : 1;
        uint32_t isBooted               : 1;
        uint32_t hapticEnabled          : 1;

        uint32_t hapticErrShortCircuit  : 1;
        uint32_t hapticErrUVLO          : 1;
        uint32_t hapticErrIDAC          : 1;
        uint32_t hapticErrOverVoltage   : 1;
        uint32_t hapticErrMaxPower      : 1;

        uint32_t get_next_waveform      : 1;
        uint32_t test_mode_pending      : 1;
        uint32_t _reserved              : 22;
    };
    uint32_t composite; /**< composite  */
} HapticStatus;




/**  NOTE: any change to the size of HapticConfigType
 *   will also affect the HID report: HID_REPORTS_Haptic_HAPTIC

 */
#pragma pack(1)
typedef struct
{
    HapticStatus status;    /**< status of the haptic command*/
    command_payload_read_click_configuration_t clickConfig; /**< configuration of the haptic after payload recieved*/
    command_payload_read_fw_version_t firmwareVersion; /**< Firmware version haptic*/
    uint8_t waveform_count;                            /**< the current waveform count*/
    struct zoneTouchToggle_t zoneToggle;               /**< which zone is toggled*/
    uint16_t computedHapticForce;                      /**< haptic force*/
} HapticConfigType;
#pragma pack()
#endif //(HAPTIC_VENDOR_ID != 4)

//END NOTE
//

#if (HAPTIC_VENDOR_ID != HAPTIC_VENDOR_BOREAS)
/** Haptic power transition */
typedef enum
{
    HapticService_Transition_HIDReset = 0,
    HapticService_Transition_HIDON = 1,
    HapticService_Transition_HIDSleep_0 = 2,
    HapticService_Transition_HIDSleep_1 = 3,
    HapticService_Transition_HIDSoftShutdown = 4,
    HapticService_Transition_TPEnable = 5,
    HapticService_Transition_TPDisable = 6,
} HapticService_Transition;
#endif //(HAPTIC_VENDOR_ID != HAPTIC_VENDOR_BOREAS)

/** Haptic for windows */
#pragma pack(1)
typedef struct
{
    uint8_t feedback; /**< windows config feedback*/
} WindowsConfigType;
#pragma pack()

#if HAPTIC_VENDOR_ID == HAPTIC_VENDOR_TAIFANG
#include "HapticService_Taifang.h"

    #define HapticService_ApiResponse               HapticService_Taifang_ApiResponse

    #define HapticService_Init                      HapticService_Taifang_Init
    #define HapticService_Run                       HapticService_Taifang_Run
    #define HapticService_NotifyOfPowerChange       HapticService_Taifang_NotifyOfPowerChange
    #define HapticService_ProcessHIDGetFeature      HapticService_Taifang_ProcessHIDGetFeature
    #define HapticService_ProcessHIDSetFeature      HapticService_Taifang_ProcessHIDSetFeature
    #define HapticService_ProcessHIDSetReport       HapticService_Taifang_ProcessHIDSetReport
    #define HapticService_SendFormatedDataFromHID   HapticService_Taifang_SendFormatedDataFromHID
    #define HapticService_GetReportButtonDown       HapticService_Taifang_GetReportButtonDown
    #define HapticService_HapticForceParseResponse  HapticService_Taifang_HapticForceParseResponse
    #define HapticService_ResetPassthroughFlag      HapticService_Taifang_ResetPassthroughFlag
    #define HapticService_GetPassthroughFlag        HapticService_Taifang_GetPassthroughFlag
    #define HapticService_HapticForceSendRead       HapticService_Taifang_HapticForceSendRead
	#define HapticService_GetForce                  HapticService_Taifang_GetForce

#elif HAPTIC_VENDOR_ID == HAPTIC_VENDOR_NDT
#include "HapticService_NDT.h"

    #define HapticService_ApiResponse               HapticService_NDT_ApiResponse

    #define HapticService_Init                      HapticService_NDT_Init
    #define HapticService_Run                       HapticService_NDT_Run
    #define HapticService_NotifyOfPowerChange       HapticService_NDT_NotifyOfPowerChange
    #define HapticService_ProcessHIDGetFeature      HapticService_NDT_ProcessHIDGetFeature
    #define HapticService_ProcessHIDSetFeature      HapticService_NDT_ProcessHIDSetFeature
    #define HapticService_ProcessHIDSetReport       HapticService_NDT_ProcessHIDSetReport
    #define HapticService_SendFormatedDataFromHID   HapticService_NDT_SendFormatedDataFromHID
    #define HapticService_GetReportButtonDown       HapticService_NDT_GetReportButtonDown
    //#define HapticService_HapticForceParseResponse  HapticService_NDT_HapticForceParseResponse
    #define HapticService_ResetPassthroughFlag      HapticService_NDT_ResetPassthroughFlag
    #define HapticService_GetPassthroughFlag        HapticService_NDT_GetPassthroughFlag
    #define HapticService_HapticForceSendRead       HapticService_NDT_HapticForceSendRead

#elif HAPTIC_VENDOR_ID == 4
#include "HapticService_Boreas.h"

    #define HapticService_ApiResponse               HapticService_Boreas_ApiResponse

    #define HapticService_Init                      HapticService_Boreas_Init
    #define HapticService_Run                       HapticService_Boreas_Run
    #define HapticService_NotifyOfPowerChange       HapticService_Boreas_NotifyOfPowerChange
    #define HapticService_ProcessHIDGetFeature      HapticService_Boreas_ProcessHIDGetFeature
    #define HapticService_ProcessHIDSetFeature      HapticService_Boreas_ProcessHIDSetFeature
    #define HapticService_ProcessHIDSetReport       HapticService_Boreas_ProcessHIDSetReport
    #define HapticService_SendFormatedDataFromHID   HapticService_Boreas_SendFormatedDataFromHID
    #define HapticService_GetReportButtonDown       HapticService_Boreas_GetReportButtonDown
    //#define HapticService_HapticForceParseResponse  HapticService_Boreas_HapticForceParseResponse
    #define HapticService_ResetPassthroughFlag      HapticService_Boreas_ResetPassthroughFlag
    #define HapticService_GetPassthroughFlag        HapticService_Boreas_GetPassthroughFlag
    #define HapticService_HapticForceSendRead       HapticService_Boreas_HapticForceSendRead

#endif

#endif //(HAPTIC_FEATURE == 1)
#endif /* Haptic_SERVICE_H_ */
