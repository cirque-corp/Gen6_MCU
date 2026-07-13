

#include "ProjectConfig.h"
#if (COLLAB_TOUCHPAD == 1)
#include <stdbool.h>
#include <string.h>
#include "LedControl_PCA9532.h"
#include "ProjectConfig.h"
#include "HidHandler_Collab.h"
#include "HidHandler_Keypad.h"
#include "HidHandler_SimpleGestures.h"
#include "Utils.h"
#include "CRQ_DelayCallbackApi.h"
#include "CRQ_TimestampApi.h"
#include "FeedControl.h"
#include "QuickMeasView.h"

#include "TPDisable.h"

#include "I2cMasterHw.h"
#include "PowerManager.h"

#include "CTP.h"

#define ONE_MINUTE_US 60000000
#define THIRTY_SECONDS_US 30000000
#define TWENTY_SECONDS_US 20000000
#define TWO_SECONDS_US 2000000
#define ONE_SECOND_US 1000000
#define HALF_SECOND_US 500000
#define QUARTER_SECOND_US 250000

#if !defined(CTP_PWM_DUTY_CYCLES)
#define CTP_PWM_DUTY_CYCLES CTP_PWM_DUTY_CYCLE_OFF, CTP_PWM_DUTY_CYCLE_INDOOR_LOW, CTP_PWM_DUTY_CYCLE_INDOOR_MED, CTP_PWM_DUTY_CYCLE_INDOOR_HIGH, CTP_PWM_DUTY_CYCLE_OUTDOOR_HIGH
#endif

#if (0)
#include "CRQ_DebugOutApi.h"
 #define DEBUG_CTP_SEND_BYTE(x) Cirque_DebugOutApiList[0]->SendByte(x)
#else
 #define DEBUG_CTP_SEND_BYTE(x)
#endif

static CTP_t CTP_Context;

static void ClearState(void);
static void RestoreState(void);
static void SendManualOverride(void);
static void SendSync(void);
static void UpdateLeds(void);
static void EnableButtons(uint8_t buttonEnableState);
static void SendStatus(void);
static void SendTPEnable(void);
static void SendTPDisable(void);

static void HeartbeatReceived(void);
static void StopWaitingForHeartbeat(void);
static void TurnOffLeds(void);
static void SetManualOverride(void);
static void SetLeds(uint16_t onMask, uint16_t offMask, uint32_t transitionTime);
static void EnableSwipe(bool on);

void CTP_Init(CRQ_HID_t hHID, const Config_HidHandler_Keypad_RO_t *keypadConfigRO, const Config_HidHandler_SimpleGestures_RO_t *simpleGestureConfigRO)
{
    memset(&CTP_Context, 0, sizeof(CTP_Context));
    DEBUG_CTP_SEND_BYTE('!');
    CTP_Context.HIDHandle = hHID;
    CTP_Context.KeypadConfigRO = keypadConfigRO;
    CTP_Context.SimpleGestureConfigRO = simpleGestureConfigRO;

    CTP_Context.CollabVirtualKeyMask = 0x1E | 0x20; // 4 virtual keys plus 5th background PTP tap suppression zone

    CTP_Context.featureData.LedBreatheDownDurationUs = ONE_SECOND_US;
    CTP_Context.featureData.LedBreatheUpDurationUs = ONE_SECOND_US;
    //CTP_Context.featureData.DoubleTapWindowUs = 0;
    CTP_Context.featureData.LedBreatheMinDutyCycle = 0x10;
    CTP_Context.featureData.LedBreatheMaxDutyCycle = 0xFF;
    uint8_t tempPWM[] = { CTP_PWM_DUTY_CYCLES };
    memcpy(CTP_Context.featureData.PWMDutyCycle, tempPWM, sizeof(CTP_Context.featureData.PWMDutyCycle));

    ((Config_HidHandler_Keypad_NonPersist_t*)(CTP_Context.KeypadConfigRO->configDataHeader.nonPersistData))->enableKeypad = true;
    
    ClearState();

#if defined DO_WORKAROUND
    CTP_Context.polling_DO.last_time = UINT32_MAX;
#endif

}


bool CTP_IsActive(void)
{
    if (CTP_Context.ctp_state.on && !CTP_Context.ctp_state.blanking && !CTP_Context.ctp_state.tablet)
    {
        return true;
    }

    return false;
}


typedef union LedBreatheData_t
{
    uint32_t u32;
    struct LedBreathe_t{
        uint8_t ledIndex;
        uint8_t finalDutyCycle;
    } data;
}LedBreatheData_t;

static void CollabLedBreathe_DelayCallback(uint32_t breatheData_u32, void *unused)
{
    LedBreatheData_t breatheData;
    breatheData.u32 = breatheData_u32;
    uint8_t ledIndex = breatheData.data.ledIndex;
    bool isDownStage = (CTP_Context.LedBreatheCount_x2 & 0x01) ? false : true;

    uint32_t timeToNextStage;
    uint8_t dutyCycle;

    if(isDownStage)
    {
        timeToNextStage = CTP_Context.featureData.LedBreatheDownDurationUs;
        dutyCycle = CTP_Context.featureData.LedBreatheMinDutyCycle;
    }
    else
    {
        timeToNextStage = CTP_Context.featureData.LedBreatheUpDurationUs;
        dutyCycle = (CTP_Context.ManualPwmDutyCycle > (CTP_Context.featureData.LedBreatheMaxDutyCycle /2u))
                ? (uint8_t)CTP_Context.ManualPwmDutyCycle : (uint8_t)(CTP_Context.featureData.LedBreatheMaxDutyCycle /2u);
    }

    --CTP_Context.LedBreatheCount_x2;
    if(CTP_Context.LedBreatheCount_x2 < 0)
    {
        // CTP_Context.LedBreatheCount_x2 was set to zero outside of this function,
        // so we'll just return without modifying anything and stop
        // registering for more DelayCallbacks.
        CTP_Context.LedBreatheCount_x2 = 0;
        return;
    }
    else if(CTP_Context.LedBreatheCount_x2 > 0)
    {
        bool rc = Cirque_DelayCallback( (CRQ_DelayCallbackFunc_t)CollabLedBreathe_DelayCallback, (void*)breatheData.u32, NULL, timeToNextStage );
        if(!rc)
        {
            CTP_Context.LedBreatheCount_x2 = 0;
            if (CTP_Context.SavedLEDState & (1 << LedIdx_Chat_White))
            {
                LED_PCA9532_SetTransition(ledIndex, (uint8_t)CTP_Context.ManualPwmDutyCycle, 0);
            }
            else
            {
                LED_PCA9532_SetTransition(ledIndex, 0, 0);
            }
        }
        else
        {
            LED_PCA9532_SetTransition(ledIndex, dutyCycle, timeToNextStage - 40000);
        }
    }
    else
    {
        CTP_Context.LedBreatheCount_x2 = 0;
        if ( (CTP_Context.ctp_state.on) &&
             (!CTP_Context.ctp_state.blanking) &&
             (CTP_Context.SavedLEDState & (1 << LedIdx_Chat_White)) )
        {
            LED_PCA9532_SetTransition(ledIndex, (uint8_t)CTP_Context.ManualPwmDutyCycle, timeToNextStage);
        }
        else
        {
            LED_PCA9532_SetTransition(ledIndex, 0, timeToNextStage);
        }
    }
}


static void DetermineLedMasks(
        uint32_t ledState,
        uint16_t *LedMask,
        uint8_t *pwmSetting)
{

    size_t i = 0;
    uint8_t tempPwm = 0;

    static const uint8_t LedReportOrder[] =
    {
        LedIdx_Camera_White,
        LedIdx_Camera_Red,
        LedIdx_ShareScreen_White,
        LedIdx_Chat_White,
        LedIdx_Mic_White,
        LedIdx_Mic_Red,
    };

    *pwmSetting = 0;

    for(uint32_t tmpLedState = ledState; i < sizeof(LedReportOrder); ++i, tmpLedState >>= LedLevel_BitCount)
    {
        CollabLEDLevel_t currentPwmSetting = (CollabLEDLevel_t)(tmpLedState & LedLevel_Mask);

        switch(currentPwmSetting)
        {
            case LedLevel_Off:
                tempPwm = CTP_Context.featureData.PWMDutyCycle[currentPwmSetting];
                break;
            case LedLevel_IndoorLow:
            case LedLevel_IndoorMed:
            case LedLevel_IndoorHigh:
            case LedLevel_OutdoorHigh:
                *LedMask |= 1 << LedReportOrder[i];
                tempPwm = CTP_Context.featureData.PWMDutyCycle[currentPwmSetting];
                break;
            default:
                break;
        }
        if (tempPwm > *pwmSetting)
        {
            *pwmSetting = tempPwm;
        }
    }
}


static void EnableButtons(uint8_t buttonEnableState)
{
    uint32_t newKeyDisableMask = 0;

    newKeyDisableMask |= (buttonEnableState & 0x01) ? 0 : 0x02;
    newKeyDisableMask |= (buttonEnableState & 0x02) ? 0 : 0x04;
    newKeyDisableMask |= (buttonEnableState & 0x04) ? 0 : 0x08;
    newKeyDisableMask |= (buttonEnableState & 0x08) ? 0 : 0x10;
    if(newKeyDisableMask == 0x1E)
    {
        newKeyDisableMask |= 0x20; // Disable PTP tap suppression zone if all other buttons are disabled.
    }
    ((Config_HidHandler_Keypad_NonPersist_t*)(CTP_Context.KeypadConfigRO->configDataHeader.nonPersistData))->keyDisableMask = (((Config_HidHandler_Keypad_NonPersist_t*)(CTP_Context.KeypadConfigRO->configDataHeader.nonPersistData))->keyDisableMask & ~CTP_Context.CollabVirtualKeyMask ) | newKeyDisableMask;

    if (newKeyDisableMask == CTP_Context.CollabVirtualKeyMask)
    {
        ((Config_HidHandler_Keypad_NonPersist_t*)(CTP_Context.KeypadConfigRO->configDataHeader.nonPersistData))->enableKeypad = false;
    }
    else
    {
        ((Config_HidHandler_Keypad_NonPersist_t*)(CTP_Context.KeypadConfigRO->configDataHeader.nonPersistData))->enableKeypad = true;
    }
}


static void ProcessLedControlBitmask(uint32_t ledControlBitmask)
{
    uint16_t LedMask = 0;
    uint8_t pwmSetting = 0;

    DetermineLedMasks(
            ledControlBitmask,
            &LedMask,
            &pwmSetting);

    CTP_Context.SavedLEDState = LedMask;

    CTP_Context.ManualPwmDutyCycle = pwmSetting;

}


static void EnableCTP(void)
{
    CTP_Context.ctp_state.on = 1;
    EnableSwipe(1);
}


static void DisableCTP(void)
{
    CTP_Context.ctp_state.on = 0;
    EnableSwipe(0);
}


void CTP_OutputReportCallback(
        uint32_t ledControlBitmask,
        uint8_t buttonEnableBitmask,
        uint8_t breatheCycleCount)
{
    uint8_t prevBreathCount_x2 = (uint8_t)CTP_Context.LedBreatheCount_x2;

    DEBUG_CTP_SEND_BYTE('1');

    if (ledControlBitmask & HEARTBEAT_BIT)
    {
        DEBUG_CTP_SEND_BYTE('H');
        HeartbeatReceived();
        return;
    }

    if (ledControlBitmask & STATUS_REQUEST_BIT)
    {
        DEBUG_CTP_SEND_BYTE('S');
        SendStatus();
        return;
    }

    if (ledControlBitmask & MANUAL_OVERRIDE_BIT)
    {
        DEBUG_CTP_SEND_BYTE('M');
        if (!CTP_Context.ctp_state.blanking)
        {
            DEBUG_CTP_SEND_BYTE('7');
            CTP_Context.ctp_state.blanking = 1;
            SetManualOverride();
        }
        return;
    }
    else
    {
        if ( (ledControlBitmask & LED_MASK) != 0 )
        {
            DEBUG_CTP_SEND_BYTE('~');
            CTP_Context.ctp_state.blanking = 0;
        }
    }

    if (buttonEnableBitmask == 0)
    {
        DisableCTP();
    }
    else
    {
        EnableCTP();
    }
    CTP_Context.SavedButtonEnableBitmask = buttonEnableBitmask;

    ProcessLedControlBitmask(ledControlBitmask);

    if ((ledControlBitmask != CTP_Context.old_ledControlBitmask) ||
            (buttonEnableBitmask != CTP_Context.old_buttonEnableBitmask))
    {
        if ((CTP_Context.ctp_state.on) &&
            (!CTP_Context.ctp_state.sleep) &&
            (!CTP_Context.ctp_state.tablet) &&
            (!CTP_Context.ctp_state.blanking))
        {
            CTP_Context.LEDState = CTP_Context.SavedLEDState;

            EnableButtons(CTP_Context.SavedButtonEnableBitmask);
            UpdateLeds();
        }
        else
        {
            ClearState();
        }
        DEBUG_CTP_SEND_BYTE('2');
    }



    if (breatheCycleCount != BREATHE_COUNT_DO_NOT_MODIFY)
    {
        CTP_Context.LedBreatheCount_x2 = (int16_t)breatheCycleCount * 2;
    }

    if ((CTP_Context.LEDState & (1 << LedIdx_Chat_White)) != (1 << LedIdx_Chat_White) )
    {
        CTP_Context.LedBreatheCount_x2 = 0;
    }
    // Only call the Delay callback if it isn't already running
    else if( (prevBreathCount_x2 == 0) &&
            (CTP_Context.LedBreatheCount_x2 > 0) &&
            (breatheCycleCount > 0) && (breatheCycleCount != BREATHE_COUNT_DO_NOT_MODIFY))
    {
        LedBreatheData_t breatheData;

        breatheData.data.ledIndex = LedIdx_Chat_White;
        breatheData.data.finalDutyCycle = (uint8_t)CTP_Context.ManualPwmDutyCycle;
        CollabLedBreathe_DelayCallback(breatheData.u32, NULL);
    }
    else if((prevBreathCount_x2 > 0) && (CTP_Context.LedBreatheCount_x2 == 0))
    {
    	// If we are canceling breathing (but not turn it off), leave it at 1 to end up at the right brightness.
    	CTP_Context.LedBreatheCount_x2 = 1;
    }

    CTP_Context.old_ledControlBitmask = ledControlBitmask;
    CTP_Context.old_buttonEnableBitmask = buttonEnableBitmask;
}


void CTP_GetFeatureReportValues(CTP_Feature_Type *ctp_data)
{
    *ctp_data = CTP_Context.featureData;
}


void CTP_SetFeatureReportValues(CTP_Feature_Type *ctp_data)
{
    CTP_Context.featureData.LedBreatheDownDurationUs = ctp_data->LedBreatheDownDurationUs;
    CTP_Context.featureData.LedBreatheUpDurationUs   = ctp_data->LedBreatheUpDurationUs;
    CTP_Context.featureData.DoubleTapWindowUs        = ctp_data->DoubleTapWindowUs;
    CTP_Context.featureData.LedBreatheMinDutyCycle   = ctp_data->LedBreatheMinDutyCycle;
    CTP_Context.featureData.LedBreatheMaxDutyCycle   = ctp_data->LedBreatheMaxDutyCycle;
    CTP_Context.featureData.PWMDutyCycle[1] = ctp_data->PWMDutyCycle[1];
    CTP_Context.featureData.PWMDutyCycle[2] = ctp_data->PWMDutyCycle[2];
}


static void Collab_SendKeyPress(
        CRQ_HidHw_t hidHwContext,
        uint8_t *outputBuffer,
        uint16_t *bufferLength,
        CollabKey_t collabKey )
{

    uint8_t statusMask;

    statusMask = 0;
    if (CTP_Context.ctp_state.blanking)
    {
        statusMask |= 1 << CollabKey_ManualOverride;
    }

#if (TP_DISABLE_FEATURE == 1)
    if (TPDisable_IsAsserted())
    {
        statusMask |= (1 << CollabKey_TPDisabled);
    }
    else
#endif
    {
        statusMask |= (1 << CollabKey_TPEnabled);
    }

    if ( Cirque_HidHw->GetPendSize( hidHwContext ) >= ( size_t ) ( COLLAB_INPUT_REPORT_SIZE ) )
    {
        memset( outputBuffer, 0, COLLAB_INPUT_REPORT_SIZE );
        outputBuffer[0] = COLLAB_INPUT_REPORT_SIZE;
        outputBuffer[2] = HID_Rep_ID_CTP2;
        outputBuffer[3] = (collabKey == Collabkey_None) ? 0 : (1 << ((size_t)collabKey));
        outputBuffer[4] = statusMask;
        // Key press
        Cirque_HidHw->PendData( hidHwContext, COLLAB_INPUT_REPORT_SIZE, outputBuffer );        //HidOverI2c_PendReport

        /*// Key release key and modifier
        outputBuffer[3] = 0;
        outputBuffer[5] = 0;
        Cirque_HidHw->PendData( hidHwContext, COLLAB_INPUT_REPORT_SIZE, outputBuffer );
        */
    }
}

void VirtualKeys_SendKeyPress(
        CRQ_HidHw_t hidHwContext,
        uint8_t *outputBuffer,
        uint16_t *bufferLength,
        uint8_t keyCode,
        uint8_t keyModifier )
{
    CollabKey_t collabKey = 0xff;


    switch(keyCode)
    {
    case CollabKeyCode_MicMute:
        collabKey = CollabKey_Microphone;
        break;
    case CollabKeyCode_Chat:
    {
        collabKey = CollabKey_Chat;
        break;
    }
    case CollabKeyCode_ShareScreen:
        collabKey = CollabKey_Share;
        break;
    case CollabKeyCode_Camera:
        collabKey = CollabKey_Camera;
        break;
    default:
        break;
    }


    uint32_t timestamp = Cirque_GetTimestampUs();

    if((collabKey != 0xff)                                                  // Only send a collabkey keypress if it isn't 0xFF
        &&                                                                  // AND
        (
            (CTP_Context.featureData.DoubleTapWindowUs == 0)                                        // Either double-tap is disabled
            ||                                                              // OR
            (
                (CTP_Context.LastKeyCode == collabKey)                                  // It is the same keypress as last time
                &&                                                          // AND
                ((timestamp - CTP_Context.LastKeyEventTimestamp) <= CTP_Context.featureData.DoubleTapWindowUs)  // The double-tap time is within bounds
            )
        )
       )
    {
        Collab_SendKeyPress(hidHwContext, outputBuffer, bufferLength, collabKey);
        CTP_Context.LastKeyCode = 0;
        CTP_Context.LastKeyEventTimestamp = 0;
    }
    else
    {
        CTP_Context.LastKeyCode = collabKey;
        CTP_Context.LastKeyEventTimestamp = timestamp;
    }

}


void SimpleGestures_HandleGestureComplete( SimpleGestures_t gesture, uint32_t data )
{
    if(gesture == SimpleGestures_HorizontalSwipe)
    {
        SimpleGesture_HorzSwipe_t horzSwipeData;
        horzSwipeData.u32 = data;

#if (CTP_BIDIRECTIONAL_SWIPING == 0)
        bool isLeftToRight = (horzSwipeData.data.isLeftToRight != 0) ? true : false;
#endif

        if( horzSwipeData.data.maxOtherContacts == 0 )
        {
            if (
#if (CTP_BIDIRECTIONAL_SWIPING == 0)
                    isLeftToRight &&
#endif
                    !CTP_Context.ctp_state.blanking)
            {
                SetManualOverride();
                SendManualOverride();
            }
            else if (
#if (CTP_BIDIRECTIONAL_SWIPING == 0)
                    !isLeftToRight &&
#endif
                    CTP_Context.ctp_state.blanking)
            {
                CTP_Context.ctp_state.blanking = 0;
                DEBUG_CTP_SEND_BYTE('@');
                SendSync();
            }
        }

    }
}


static void ClearState(void)
{
    CTP_Context.SavedLEDState = 0;
    CTP_Context.LEDState = 0;
    CTP_Context.SavedButtonEnableBitmask = 0;
    CTP_Context.ManualPwmDutyCycle = 0;

    EnableButtons(CTP_Context.SavedButtonEnableBitmask);
    CTP_Context.LedBreatheCount_x2 = 0;
    UpdateLeds();

    CTP_Context.old_ledControlBitmask = 0;
    CTP_Context.old_buttonEnableBitmask = 0;
    StopWaitingForHeartbeat();

}


static void TurnOffLeds(void)
{
    LED_PCA9532_SetTransitionWithMask(LedIdx_All_Mask, 0, 0);
}


static void SetManualOverride(void)
{
    CTP_Context.ctp_state.blanking = 1;


    CTP_Context.SavedLEDState = 0;
    CTP_Context.LEDState = 0;
    CTP_Context.SavedButtonEnableBitmask = 0;
    CTP_Context.ManualPwmDutyCycle = 0;

    EnableButtons(CTP_Context.SavedButtonEnableBitmask);
    CTP_Context.LedBreatheCount_x2 = 0;
    TurnOffLeds();

    CTP_Context.old_ledControlBitmask = 0;
    CTP_Context.old_buttonEnableBitmask = 0;
}


static void SendManualOverride(void)
{
    uint8_t buffer[COLLAB_INPUT_REPORT_SIZE];
    uint16_t bufSize = sizeof(buffer);
    Collab_SendKeyPress(GetHidHwContext(CTP_Context.HIDHandle), buffer, &bufSize, CollabKey_ManualOverride);
}


static void SendSync(void)
{
    uint8_t buffer[COLLAB_INPUT_REPORT_SIZE];
    uint16_t bufSize = sizeof(buffer);
    Collab_SendKeyPress(GetHidHwContext(CTP_Context.HIDHandle), buffer, &bufSize, CollabKey_SYNC);
}


static void SendStatus(void)
{
    uint8_t buffer[COLLAB_INPUT_REPORT_SIZE];
    uint16_t bufSize = sizeof(buffer);
    Collab_SendKeyPress(GetHidHwContext(CTP_Context.HIDHandle), buffer, &bufSize, Collabkey_None);
}


static void SendTPEnable(void)
{
    uint8_t buffer[COLLAB_INPUT_REPORT_SIZE];
    uint16_t bufSize = sizeof(buffer);
    Collab_SendKeyPress(GetHidHwContext(CTP_Context.HIDHandle), buffer, &bufSize, CollabKey_TPEnabled);
}


static void SendTPDisable(void)
{
    uint8_t buffer[COLLAB_INPUT_REPORT_SIZE];
    uint16_t bufSize = sizeof(buffer);
    Collab_SendKeyPress(GetHidHwContext(CTP_Context.HIDHandle), buffer, &bufSize, CollabKey_TPDisabled);
}


static uint16_t DetermineLedOnMask(void);
static uint16_t DetermineLedOffMask(uint16_t onMask);
static void SetLeds(uint16_t onMask, uint16_t offMask, uint32_t transitionTime);
static void SetOldValues(uint16_t onMask);


//CTP_Context.LEDState
//CTP_Context.ctp_state.blanking
//CTP_Context.LedBreatheCount_x2
//CTP_Context.ManualPwmDutyCycle
//should be set to desired state before calling
static void UpdateLeds(void)
{
    uint16_t onMask;
    uint16_t offMask;

    onMask = DetermineLedOnMask();
    offMask = DetermineLedOffMask(onMask);
    SetLeds(onMask, offMask, 0);
    SetOldValues(onMask);
}


static uint16_t DetermineLedOnMask(void)
{
    uint16_t result = 0;

    if ((CTP_Context.ctp_state.on) &&
                (!CTP_Context.ctp_state.sleep) &&
                (!CTP_Context.ctp_state.tablet) &&
                (!CTP_Context.ctp_state.blanking))
    {
        result = CTP_Context.LEDState;

        //exclude breathing LED
        if (CTP_Context.LedBreatheCount_x2 > 0)
        {
            result &= ~(1 << LedIdx_Chat_White);
        }
    }
    else
    {
        result = 0;
    }


    return result;
}


static uint16_t DetermineLedOffMask(uint16_t onMask)
{
    uint16_t result = 0;

    if (CTP_Context.ctp_state.blanking == 1)
    {
        result = CTP_Context.oldMask;
    }
    else
    {
        result = CTP_Context.oldMask & ~(CTP_Context.LEDState);

        //remove breathing LED from mask
        if (CTP_Context.LedBreatheCount_x2 > 0)
        {
            result &= ~(1 << LedIdx_Chat_White);
        }
    }
    return result;
}


static void SetLeds(uint16_t onMask, uint16_t offMask, uint32_t transitionTime)
{
    LED_PCA9532_QueueStates();

    if (offMask != 0)
    {
        DEBUG_CTP_SEND_BYTE('3');

        LED_PCA9532_SetTransitionWithMask(offMask, 0, transitionTime);
    }

    if (onMask != 0)
    {
        DEBUG_CTP_SEND_BYTE('4');

        LED_PCA9532_SetTransitionWithMask(onMask, (uint8_t)CTP_Context.ManualPwmDutyCycle, transitionTime);
    }
        DEBUG_CTP_SEND_BYTE('5');

    LED_PCA9532_FlushStates();
}


static void SetOldValues(uint16_t onMask)
{
    CTP_Context.oldMask = CTP_Context.LEDState;
    CTP_Context.oldPwm = (uint8_t)CTP_Context.ManualPwmDutyCycle;
}


#if (TP_DISABLE_FEATURE == 1)
void Collab_ProcessTPEnableDisableNotification(void)
{
    if(TPDisable_HasChanged())
    {
        if (TPDisable_IsAsserted())
        {
            SendTPDisable();

#if (CTP_RESET_ON_TPDISABLE == 1)
            DEBUG_CTP_SEND_BYTE('t');

            ClearState();
            EnableSwipe(0);

#endif
        }
        else
        {
            SendTPEnable();
            if (CTP_Context.ctp_state.on)
            {
                EnableSwipe(1);
                DEBUG_CTP_SEND_BYTE('s');

            }
        }
    }
}
#endif // TP_DISABLE_FEATURE


/* Yellowstone power mode change behaviors
 power cycle touchpad:HID_Reset:HID_ON:HID_Sleep
 restart                 n:y:y:y

 lid close to shutdown   y:?:y:y
 lid open from shutdown  n:y:y:n

 lid close to hibernate  y:?:y:y
 lid open from hibernate n:y:y:n

 lid close to sleep      n:n:n:y
 lid open from sleep     n:n:n:y
 */
void CTP_NotifyOfPowerChange(CTP_Transition transition)
{
#if (TP_DISABLE_FEATURE == 1)
    if ( (transition == CTP_Transition_TPEnable) ||
         (transition == CTP_Transition_TPDisable) )
    {
        Collab_ProcessTPEnableDisableNotification();
    }
#endif

    switch (transition)
    {
        case CTP_Transition_HIDReset:
        {
            DEBUG_CTP_SEND_BYTE('z');
            if ((CTP_Context.ctp_state.on) && (!CTP_Context.ctp_state.sleep) &&
                    (!CTP_Context.ctp_state.tablet) && (!CTP_Context.ctp_state.blanking))
            {
                ClearState();
                EnableSwipe(0);
            }
            CTP_Context.ctp_state.u8 = 0;
            break;
        }
        case CTP_Transition_HIDON:
        {
            DEBUG_CTP_SEND_BYTE('y');
            if (( CTP_Context.ctp_state.on    ) &&
//                ( CTP_Context.ctp_state.sleep ) &&
                (!CTP_Context.ctp_state.tablet))
            {
                EnableSwipe(1);
            }
            CTP_Context.ctp_state.sleep = 0;
            break;
        }
        case CTP_Transition_HIDSleep:
        {
            DEBUG_CTP_SEND_BYTE('x');

            ClearState();
            EnableSwipe(0);
            break;
        }
        case CTP_Transition_TPEnable:
        {
            DEBUG_CTP_SEND_BYTE('v');
            if (( CTP_Context.ctp_state.on) &&
                (!CTP_Context.ctp_state.sleep) &&
                ( CTP_Context.ctp_state.tablet))
            {
                EnableSwipe(1);
                if (!CTP_Context.ctp_state.blanking)
                {
                    EnableButtons(CTP_Context.SavedButtonEnableBitmask);
                }
            }
            CTP_Context.ctp_state.tablet = 0;
            break;
        }
        case CTP_Transition_TPDisable:
        {
            DEBUG_CTP_SEND_BYTE('u');
            ClearState();
            EnableSwipe(0);
            break;
        }
        default:
        break;
    }
}

void CTP_KeepAlive(void)
{
	I2cMasterStatus_t i2c_status = I2cMasterHw_GetStatus();

	PowerState_t powerState = PowerManager_GetState();

	if ((powerState == PowerState_ToSuspend) || (powerState == PowerState_ToSuspendLowPower))
	{
        if ((i2c_status & I2cMStatus_Busy) == I2cMStatus_Busy)
        {

            PowerManager_CantSuspend();
        }
	}

}

void CTP_Check_Status(void)
{
	CTP_KeepAlive();
}

const Config_HidHandler_Keypad_RO_t * CTP_GetKeypadConfig(void)
{
    return CTP_Context.KeypadConfigRO;
}


static void CTP_TurnOffCTP_DelayCallback(void *unused1, void *unused2)
{
    ClearState();
//    CTP_Context.ctp_state.blanking = 0;
}


static void HeartbeatReceived(void)
{
#if (CTP_KEEP_USB_FROM_SUSPEND_WHILE_ACTIVE == 1)
    Cirque_DelayCallback(
           (CRQ_DelayCallbackFunc_t)CTP_TurnOffCTP_DelayCallback,
           NULL,
           NULL,
           THIRTY_SECONDS_US );
#endif
}

static void StopWaitingForHeartbeat(void)
{
#if (CTP_KEEP_USB_FROM_SUSPEND_WHILE_ACTIVE == 1)
    Cirque_DelayCallback_Cancel(
           (CRQ_DelayCallbackFunc_t)CTP_TurnOffCTP_DelayCallback, NULL);
#endif //if (CTP_KEEP_USB_FROM_SUSPEND_WHILE_ACTIVE == 1)
}

static void EnableSwipe(bool on)
{
    if (on)
    {
        HidSimpleGestures_EnableByMask(CTP_Context.SimpleGestureConfigRO, 1 << SimpleGestures_HorizontalSwipe );
        DEBUG_CTP_SEND_BYTE('K');

    }
    else
    {
        HidSimpleGestures_DisableByMask(CTP_Context.SimpleGestureConfigRO, 1 << SimpleGestures_HorizontalSwipe );
        DEBUG_CTP_SEND_BYTE('L');
    }
}
#endif //(COLLAB_TOUCHPAD == 1)
