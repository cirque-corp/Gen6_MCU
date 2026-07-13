#ifndef __PLUGIN__FLARE_FINGER_FINDER__PRIVATE_H__
#define __PLUGIN__FLARE_FINGER_FINDER__PRIVATE_H__

#include "stdint.h"
#include "ContactAndGestureData.h"

#include "Config_Plugin_FlareFingerFinder.h"

#define FLARE_QFN_PACKAGE 76       // TODO: This should be included in a project-specific configuration file

#ifndef FLARE_FINGER_FINDER__AROUND_LF
#define FLARE_FINGER_FINDER__AROUND_LF (1)          // TODO: This should be included in a project-specific configuration file
#endif

#ifndef FLARE_FINGER_FINDER__EDGE_FILTER
#define FLARE_FINGER_FINDER__EDGE_FILTER (1)        // TODO: This should be included in a project-specific configuration file
#endif

#ifndef FLARE_FINGER_FINDER__JUST_CALC_CONTACTS
#define FLARE_FINGER_FINDER__JUST_CALC_CONTACTS (1)
#endif

#define DisableInterrupts   do {  } while (0)
#define EnableInterrupts    do {  } while (0)




/*==========================================================*/
/* Basic Defines                                            */
/*==========================================================*/
#define    cFalse           (0)
#define    cTrue            (1)

#define    cCLR             (0)
#define    cSET             (1)

#define    cOFF             (0x00)
#define    cON              (0xFF)

#define    cDisable         (0)
#define    cEnable          (1)

#define    cLow             (0)
#define    cHigh            (1)

#define    cBYTE0           (0x000000FF)
#define    cBYTE1           (0x0000FF00)
#define    cBYTE2           (0x00FF0000)
#define    cBYTE3           (0xFF000000)

#define    cBIT0            (0x01)
#define    cBIT1            (0x02)
#define    cBIT2            (0x04)
#define    cBIT3            (0x08)
#define    cBIT4            (0x10)
#define    cBIT5            (0x20)
#define    cBIT6            (0x40)
#define    cBIT7            (0x80)
#define    cBIT8            (0x0100)
#define    cBIT9            (0x0200)
#define    cBIT10           (0x0400)
#define    cBIT11           (0x0800)
#define    cBIT12           (0x1000)
#define    cBIT13           (0x2000)
#define    cBIT14           (0x4000)
#define    cBIT15           (0x8000)
#define    cBIT16           (0x010000)
#define    cBIT17           (0x020000)
#define    cBIT18           (0x040000)
#define    cBIT19           (0x080000)
#define    cBIT20           (0x100000)
#define    cBIT21           (0x200000)
#define    cBIT22           (0x400000)
#define    cBIT23           (0x800000)
#define    cBIT24           (0x01000000)
#define    cBIT25           (0x02000000)
#define    cBIT26           (0x04000000)
#define    cBIT27           (0x08000000)
#define    cBIT28           (0x10000000)
#define    cBIT29           (0x20000000)
#define    cBIT30           (0x40000000)
#define    cBIT31           (0x80000000)


/*==========================================================*/
/* Control Flags                                            */
/*==========================================================*/
#define cScan_Timer_f               (cBIT0)     // b0...Scan cycle timer generation flag
#define cSense_Reserved_f           (cBIT1)     // b1...Sensor scan reservation flag
#define cSense_Complete_f           (cBIT2)     // b2...Sensor scan interrupt flag
#define cData_Ready_f               (cBIT3)     // b3...Sensor scan data ready flag
#define cForce_Calib_f              (cBIT4)     // b4...Calibration run flag
#define cPosition_Calc_GRV_f        (cBIT5)     // b5...Flag to specify the coordinates to the center of gravity calculation method
#define cPS2_2nd_Packet_f           (cBIT6)     // b6...second packet output reservation flag of PS2 Raw Mode
#define cAA_00_Out_f                (cBIT7)     // b7..PS2 AA00 code output reservation flag    
#define cPOR_DR_Out_f               (cBIT8)     // b8..I2C POR DR output reservation flag
#define cDouble_Tap_f               (cBIT9)     // b9..Double tap bit (1 finger)
#define cLast_output_code_f         (cBIT10)    // b10..PS2 final output data type (0 = command response 1 = packet)
#define cCmd_conv_set_Addr_f        (cBIT11)    // b11..PS2 monitor command mode address set instruction flag
#define cTimer0_TimeUp_f            (cBIT12)    // b12..Timer0 interrupt occurrence flag
#define cTimer1_TimeUp_f            (cBIT13)    // b13..Timer1 interrupt occurrence flag
#define cTimer2_TimeUp_f            (cBIT14)    // b14..Timer2 flag to detect that it has changed to the interrupt generation flag RV (0 = QUD 1 = GRV)
#define cON_After_NegCalib_f        (cBIT15)    // b15..Finger discovery flag after negative capacity Calibration generation
#define cLast_Pointing_GRV          (cBIT16)    // b16..If you had the last time the center of gravity calculation 1
#define cGPIO_Input_f               (cBIT17)    // b17..GPIO interrupt flag
#define cForce_INIT_AFE_f           (cBIT18)    // b18..afe Initialization
#define cVette_Data_Ready_f         (cBIT19)    // b19..PS2 ADC data output for plug
#define cFinger_Over_f              (cBIT20)    // b20..Flag that indicates that it has detected more than the detection index finger
#define cDouble_Tap_2finger_f       (cBIT21)    // b21..Double-tap bit (2 finger)
#define cKeyScan_Reserved_f         (cBIT22)    // b22..Key scan reservation flag
#define cPS2_NAKCODE_f              (cBIT23)    // b23..PS2 NAK code selection flag
#define cMeasure_Internal_Cap_f     (cBIT24)    // b24.. Internal capacity measurement flag
#define cOSC_STOP_CANCEL_f          (cBIT25)    // b25.. OSC75M stop cancellation flag
#define cPTP_Finger_Over_f          (cBIT26)    // b26.. PTP finger overflow flag (required in order to pass the HCK of PTP-Ver.1)
#define cIdle_Touch_f               (cBIT27)    // b27.. Indicates a touch occurred during Idle


/*==========================================================*/
/* Device Control Flags                                        */
/*==========================================================*/
#define     cPS2_Monitor_Cmd                (cBIT0)         // PS2 Monitor command flag                                            0x800041
#define     cPS2_ALPS_Cmd                   (cBIT1)         // PS2 Alps command flag
#define     cMeasurement_Noise_f            (cBIT2)         // Noise measurement permission flag
#define     cReport_Protocol_f              (cBIT3)         // I2C SET / GET_PROTOCOL command set value (currently unused, but save)
#define     cLock_Report_Interface_f        (cBIT4)         // Lock Report interface   (0:UnLock, 1:Lock) 
#define     cReport_Interface_f             (cBIT5)         // Current Report interface(0:PS2  1:I2C)
#define     cSet_PowerOff_Cmd_f             (cBIT6)         // SET POWER OFF command reception flag
#define     cAFE_Init_at_Reset_Command_f    (cBIT7)         // Schedule the AFS initialization when the next reset command is received
#define     cI2C_Mouse_KB_Data_Enable_f     (cBIT8)         // I2C ID1 & ID2 Input Report permission flag                                0x800040
#define     cI2C_Vendor1_Data_Enable_f      (cBIT9)         // I2C ID3 Vendor Class 1 (XYZ)     Input Report permission flag
#define     cI2C_Vendor2_Data_Enable_f      (cBIT10)        // I2C ID4 Vendor Class 2 (PalmBit) Input Report permission flag
#define     cFrq_Hopping_Disable            (cBIT11)        // Frequency hopping disable
#define     cFix_Idle_Mode_f                (cBIT12)        // Debugging setting flags that are fixed in Idle mode
#define     cGRV_Gamma_Calc_Enable          (cBIT13)        // Gamma correction calculation setting of the center of gravity calculation(0=Disable 1=Enable)
#define     cPTP_Data_Enable_f              (cBIT14)        // I2C PTP Input Report permission flag
#define     cSP_Data_Enable_f               (cBIT15)        // I2C StickPointer Data Input Report permission flag
#define     cAnymeas_Mode_Enable_f          (cBIT31)        // AnyMeas mode. Don't run any afe functions unless explicitly requested via I2C


/*==========================================================*/
/* Image data filter settings Flags                            */
/*==========================================================*/
#define        cABS_Moving_Average_Enable   (cBIT0)             //         ADC ABS value moving average setting
#define        cCHG_Moving_Average_Enable   (cBIT1)             //         CHANGE value moving average setting
#define        cSharpness_Filter_Enable     (cBIT2)             //         ON data creation for the sharpness filter (Regardless of aspect oblique direction)
#define        cDiagonal_S_Filter_Enable    (cBIT3)             //         Diagonal sharpness filter for creating ON data (add diagonal direction)
//#define        cSmallFinger_Filter_Enable   (cBIT4)             //         ON data for creating data between the peak prediction filter
#define        cMovable_Filter_Enable       (cBIT5)             //         high-low-low-high ON data block recognition filter
#define     cADC_Noise_Reduction_Enable     (cBIT6 | cBIT7)     //         Noise Reduction ()0...OFF  1...1/2    2...1/4)


/*==========================================================*/
/* Sensor Config Flags                                        */
/*==========================================================*/
#define     cOverlay_Type       (cBIT0)                         // Overlay Type
#define     cRotation180        (cBIT1)                         // Sensor rotation arrangement
#define     cSensor_Layler      (cBIT2|cBIT3)                   // sensor layer configuration
#define     cSensor_Pattern     (cBIT4|cBIT5|cBIT6|cBIT7)       // Sensor pattern number



/*==========================================================*/
/* Finger status Flags                                        */
/*==========================================================*/
#define     cLocked_Finger          (cBIT0)         // 0=NotYet  1=Locked for function
#define     cLarge_Finger           (cBIT1)         // 0=Normal  1=Large finger
#define     cTap_Inhibit            (cBIT2)         // 0=Permit  1=Inhibit
#define     cArea_Button_Y          (cBIT3)         // 0=No      1=Yes
#define     cArea_LR                (cBIT4)         // 0=Left    1=Right
#define     cActive_Motion          (cBIT5)         // 0=No      1=Yes
#define     cDrag_Finger            (cBIT6)         // 0=No      1=Yes
#define     cTouch_Zv               (cBIT7)         // 0=No      1=Yes
#define     cGRV_Lock               (cBIT8)         // 0=No      1=Yes
#if FLARE_FINGER_FINDER__EDGE_FILTER == 1
#define     cLarge_Finger_Standard  (cBIT9)         // 0=Normal  1= Large finger (standard recognition)
#define     cLarge_Finger_EdgeEx    (cBIT10)        // 0=Normal  1= Large finger (edge specific)
#define     cIntentional_Fn_Move    (cBIT11)        // 0=No      1=Yes
#endif // end of FLARE_FINGER_FINDER__EDGE_FILTER
#define     cSmallFingerContact     (cBIT12)


/*==========================================================*/
/* Calibration Control Flags                                */
/*==========================================================*/
#define     cMinus_Calib_Enable             (cBIT0)     //         Negative capacity calibration enable bit
#define     cBackGnd_Calib_Enable           (cBIT1)     //         Background calibration enable bit
#define     cNo_Motion_Calib_Enable         (cBIT2)     //         Enable bit to be calibrated without a sensor change even by detecting the finger
#define     cADC_Range_Calib_Enable         (cBIT3)     //         Permission bits to be calibrated if ADC range is not a valid range
#define     cMisFinger_Calib_Enable         (cBIT4)     //         Permission bits to be calibrated abnormality that finger number change occurs 100 times in five seconds
#define     cFingerOver_Calib_Enable        (cBIT5)     //         Enable bit calibration at a certain time or more finger recognition number of excess generation
#define     cFloating_Metal_Calib_Enable    (cBIT6)     //         Permission bits to be calibrated at floating conductor malfunction occurred 6.25 seconds
#define     cBig_Noise_Calib_Enable         (cBIT7)     //         Permission bits to calibrate only once after BIG noise detection



/*==========================================================*/
/* Position Filter Flags                                    */
/*==========================================================*/
#define        cJitter_Filter_Enable        (cBIT0)     //         Jitter Filter
#define        cADP_Filter_Enable           (cBIT1)     //         Adaptive Filter
#define        cJitter_Trap_Enable          (cBIT2)     //         Filter at the time of Noise detection
#define        cMoving_AVG_Filter_Enable    (cBIT3)     //         Relative coordinate moving average at the time of noise detection
#define        cLeastChange_Filter_Enable   (cBIT4)     //         LeastChange Filter



/*==========================================================*/
/* Edge Swipe Flags                                            */
/*==========================================================*/
#define             cEdge_Swipe_Touch   (cBIT0)         // b0... And after determining that there is a possibility of cEdge_Swipe_Touch/Edge_Swipe, flags for preventing
#define             cGet_Gesture        (cBIT1)         //      the coordinates after ON edge swipe is output until either Edge_Swipe not equal determines Releasing
                                                        // b1...cGet_Gesture, ON when the edge swipe gesture has occurred, direction and edge swipe gesture during relative 
                                                        //      movement amount cEdge_Swipe_Minimum_Move following operations that reference g_Edge_Swipe_dir, the amount 
                                                        //      of movement * 3 less than the operation of the amount of movement of the swipe direction in the vertical 
                                                        //      direction as an error determined not to be the edge swipe gesture by the count cEdge_Swipe_Limit or more times

//<<<<<    Sensor Setting   >>>>>
#define cNum_MAX_AFE                (20)                // Max number of AFEs
#if (FLARE_QFN_PACKAGE == 76)
#define cNum_MAX_TX                 (30)                // Max number of X electrodes
#define cNum_MAX_RX                 (20)                // Max number of Y electrodes
#endif
#if (FLARE_QFN_PACKAGE == 56)
#define cNum_MAX_TX                 (24)                // Max number of X electrodes
#define cNum_MAX_RX                 (16)                // Max number of Y electrodes
#endif
#if (FLARE_QFN_PACKAGE == 40)
#define cNum_MAX_TX                 (12)                // Max number of X electrodes
#define cNum_MAX_RX                 (12)                // Max number of Y electrodes
#endif
#define    cSensor_Value_Offset     (0)//(80)                       // Offset value for 8-bit image sensing data
#define    cSensor_Value_Max        (0x7fff + cSensor_Value_Offset) // 16-bit image sensing data MAX
#define    cSensor_Value_Min        (0x8000 + cSensor_Value_Offset) // 16-bit image sensing data MIN
//#define    cON_th_H                 (400 - cSensor_Value_Offset)    // Image sensing data ON threshold High
//#define    cON_th_L                 (200 - cSensor_Value_Offset)    // Image sensing data ON threshold Low
#define cSmallFingerAppry_Th        (30)                            // Conditions for applying the SmallFinger Filter
//#define cSmallFinger_Th_H           (130)                           // Initial small finger filter value for all common electrode pitches
//#define cSmallFinger_Th_L           (100)                           // 
#define cSharpness_Th_H             (175)                           // Initial sharpness filter value for all common electrode pitches
#define cSharpness_Th_L             (150)                           // 


//<<<<<    ABS Z Mode >>>>>
#define cZs_Mode                (0)                // ABSZ shows the area that was ON
#define cZv_Mode                (1)                // ABSZ shows the volume that was ON
#define cZp_Mode                (2)                // ABSZ indicates the maximum value that was ON

// (3) Performance
#define    cMax_Report_Finger            (NUM_OF_TRACKABLE_CONTACTS+1)                        // Finger recognition number

// (4) Cursor Function
#define cNum_LeastChange_buf        (2)                        // Least Change Filter buffer number


#define cPointer_Cancel_Time        (40)                //  40 x 12.5 or 8mS = 500mS or 320mS
#define cPointer_Cancel_Time2       (5)                 //   5 x 12.5 or 8mS = 62.5mS or 40mS 
#define cTap_Cancel_Time            (30)                //  30 x 12.5 or 8mS = 500mS or 320mS
#define cTap_Cancel_Time_Extend     (200)               // 200 x 12.5 or 8mS = 2.5S or 1.6S 

#define cMovable_Th                     (-10)                   // Initial moving detection filter value for all common electrode pitches
#define cResolution_Abs                 (64)                    // Basic resolution for representation ==> measured by the coordinate resolution 1/4 64 * 4 = 256
#define    cGRV_Calc_ON_Length          (3)                     // Electrode ON length to switch to the center of gravity calculations (0-16) 
#define cPAD_Button                     (0x21)                  // Button-less's 2 button 
#define cTouch_Zv_Th                    (350>>1)                // 
#define cABS_Z_Mode_ini                 (cZv_Mode)              // 
#define cZscale                         (16)                    // 
#define cCalib_Ctrl_ini                 (0x77)                  // Excluding BIG NOISE/ADC_RANGE_OVER calibration controls
#define cAround_LFB_Rate                (65)                    // Palm decision ADC average attenuation rate in the outer circumference ADC average (%)        (0:Invalid)                                        FLARE_FINGER_FINDER__AROUND_LF
#define cAround_LFB_Time                (3)                     // Palm decision ADC average attenuation rate palm confirmed count at the outer circumference ADC average  12.5mS x 3 = 37.5ms  8mS x 3 = 24ms     FLARE_FINGER_FINDER__AROUND_LF
#define    cAround_LFB_Average          (15)                    // Palm decision ADC average count value at the outer circumference ADC average                                                                    FLARE_FINGER_FINDER__AROUND_LF
#define cAround_LFB_Zs                  (0)                     // Palm judgment Zs value at the outer circumference ADC average                                                                                FLARE_FINGER_FINDER__AROUND_LF
#define    cProx_Area_X                 (2)                     // 
#define    cProx_Area_Y                 (3)                     // 
#define    cProx_Th                     (100)                   // 
#define    cProx_Inhibit_Time           (62)                    // 62*8mS = 500mS
#define cLFB_Length                     (9)                     // LFB and recognized ON electrode length phi-35
#define cLFB_Area                       (50)                    // LFB and recognized ON electrode area phi-35
#define cSFB_Length                     (2)                     // SFB and recognized ON electrode length phi-15
#define cSFB_Area                       (3)                     // SFB and recognized ON electrode area phi-15
#define    cAcceleration_Limit          (192)                   // Cursor acceleration limit @ relative coordinate resolution 64
#define    cGRV_Match_Distance          (cResolution_Abs<<1)    // Count value where the center of gravity calculation and vector quantity of coordinate calculation result by the secondary curve approximation is almost the same (recommended 0.5 electrodes)
#define cGRV_Unlock_Count               (20)                    // initial counter value to release the center of gravity calculation lock 10mSx20 = 0.2 seconds
#define    cTouch_time                  (2)                     // Number of times a touch must be recognized (touch data less than this number are ignored)
#define    cGesture_Detect              (cResolution_Abs<<1)    // Travel distance to become effective finger gesture determination (preferably 1.5 electrodes)  cResolution_Abs * 4 / 2 = cResolution_Abs * 2 
#define    cFingerMove_Detect           (cResolution_Abs)       // Finger movement distance to release the non-operation calibration (recommended 1/4 electrodes)   (cResolution_Abs * 4) / 4 = cResolution_Abs 
#define    cBig_Noise_Continue_Time     (320>>1)                // Time to continue the detection state of large noise   8mS / 2 x 320 = 1.28 seconds
#define    cMiddle_Noise_Continue_Time  (320>>1)                // Time to continue the detection state of the medium noise   8mS / 2 x 320 = 1.28 seconds
#define cResolution_Down_REL            (2)                     // Lowering the resolution divisor when outputting relative coordinate with respect to the fundamental resolution => 1/2
#define    cPointing_Lock_count         (255)                   // Lock count number in pointing mode (about 2cm @ equivalent 5mm electrode pitch)
#define cEdge_Cursor_Disable_Count      (30)                    // Absolute coordinate count value from the pad edge that prohibits relative coordinate output
#define    cPitch_Sensor_X              (30)                    // 3mm/0.1
#define    cPitch_Sensor_Y              (27)                    // 2.7mm/0.1
#define cCusor_Acceleration             (70)                    // (%)
#define cEdgeEx_LFB_NumOn               (2)                     // The number of electrodes that detected the finger at the sensor end (2)
#define cEdgeEx_LFB_Area                (18)                    // Large fingers and recognize threshold at the sensor end (electrode area)
#define cEdgeEx_LFB_Length              (5)                     // Large fingers and recognize threshold at the sensor end (electrode length)
#define cEdgeEx_SFB_NumOn               (0)                     // Number of electrodes where a finger was detected at the sensor end (0)
#define cEdgeEx_SFB_Area                (1)                     // Threshold for releasing the large finger judgment at the sensor end (electrode area)
#define cEdgeEx_SFB_Length              (0)                     // Threshold for releasing the large finger judgment at the sensor end (electrode length)


typedef enum ePower_mode
{
    Power_mode_Active,
    Power_mode_Idle1,
    Power_mode_Idle2,
    Power_mode_Sleep
} ePower_mode;

typedef enum eFunction_State_Machine
{
    cIdle_Function,             // The initial state (also not locked in any function)
    cPointing,                  // 
    cEdge_Swipe,                // 
    c2Finger_Pan,               // Pan HE / V is the same function
    c2Finger_Zoom_Pinch         // Zoom / Pinch is the same function
} eFunction_State_Machine;



/*===========================*/
/*   XY Coordinate Data         */
/*===========================*/
typedef struct Pointer_Data
{
    uint8_t     Num_Sensor;                        // Sensor number
    //uint16_t    Abs_scroll_org;                    // Reference coordinates of the scrolling behavior
#if (FLARE_FINGER_FINDER__RELATIVE_DATA == 1)
    int16_t     Rel_data;                        // Relative coordinates (filter applied)
    int16_t     Rel_sum;                        // Relative coordinate internal accumulation counter
    int32_t     Acl_Remainder;                    // Acceleration over value
#endif
    uint8_t     Abs_Edge_Count;                 // copy of g_Edge_Inhibit
    //uint16_t    Abs_out[cMax_Report_Finger];    // Absolute coordinates g_Abs_X g_Abs_Y(Output buffer of the result of applying a filter)    
    //uint16_t    Abs_tmp[cMax_Report_Finger];    // Absolute coordinates g_Abs_X g_Abs_Y(Copy work for output, raw coordinate values)    
    uint16_t    Abs_pos[cMax_Report_Finger];    // Absolute coordinates g_Abs_X g_Abs_Y(Used in work)
    uint16_t    Abs_raw[cMax_Report_Finger];    // Absolute coordinates Before Filter
    uint16_t    Abs_grv[cMax_Report_Finger];    // Absolute coordinates (Center of gravity Coordinates), g_Abs_GRV_X g_Abs_GRV_Y
    uint16_t    Abs_last[cMax_Report_Finger];   // The last absolute coordinates, g_Last_Abs_X g_Last_Abs_Y     
    uint16_t    Abs_org[cMax_Report_Finger];    // Reference coordinates for determining the non-operation Calibration, g_Org_Abs_X g_Org_Abs_Y
    uint16_t    Abs_act[cMax_Report_Finger];    // Reference coordinates of the tap cancellation gesture valid judgement, g_Abs_Active_X g_Abs_Active_Y 
#if (FLARE_FINGER_FINDER__JUST_CALC_CONTACTS == 0)
    uint16_t    Abs_data;                           // Absolute coordinates for the cursor data (filter applied)
    uint16_t    Abs_data_last;                      // Absolute coordinates for the cursor data (previous value)
    uint16_t    Abs_data_AVG;                       // Absolute coordinates moving average
    uint16_t    Abs_dir_Change;                     // Absolute coordinate direction change the number of times
    uint8_t     Chk_Jitter_Dir;                     // Moving direction( 0 = +,  1 = - )
    uint8_t     Chk_Jitter_Err;                     // Jitter error counter
    uint16_t    Jitter_Org[cMax_Report_Finger];     // Reference coordinates for jitter filter, g_X_Jitter_Org g_Y_Jitter_Org
    uint16_t    Abs_Buttton_Down_org;               // Instantaneous coordinates turned SW = ON in buttonless, g_Buttton_Down_Abs_X_org g_Buttton_Down_Abs_Y_org
    uint16_t    Least_buf[cNum_LeastChange_buf][cMax_Report_Finger];    // Absolute coordinate buffer (two-stage)
    uint16_t    Abs_buf[2][cMax_Report_Finger];     // Absolute coordinate buffer (two-stage)
#endif
    //uint16_t    Abs_Drag_org;                   // 1st touch coordinates of drag (1.5 tap), g_Drag_Abs_X_org g_Drag_Abs_Y_org
    uint16_t    Button_Area;                    // Button emulate area (coordinate value), g_Button_Area_X g_Button_Area_Y
} Pointer_Data;



// Data structure representing previously global Flare contact finding data
typedef struct {
    //uint8_t                 g_SmallFinger_Th_H;
    //uint8_t                 g_SmallFinger_Th_L;
    uint8_t                 g_Sharpness_Th_H;
    uint8_t                 g_Sharpness_Th_L;

    uint32_t                g_gp_f;                         // Control flags
    //uint32_t                g_gp_f_out;
    uint32_t                g_Device_Ctrl_Flag;             // Device control flags
    ePower_mode             g_Power_Mode;                   // Power mode
    eFunction_State_Machine g_TouchPad_Function;            // Touch pad function
    uint8_t                 g_Num_Sens_X;                   // X-axis sensor number (30 max)
    uint8_t                 g_Num_Sens_Y;                   // Y-axis sensor number (20 max)
#ifdef FLARE_FINGER_FINDER__IDLE_SCAN
    uint16_t                g_Idle_Change_SUM;              // Time integrated amount of Idle scan amount of change
    uint32_t                g_Idle_Scan_Data_Last_BIT[2];   // indicates that the preceding value is a valid value of the effective idle scan (LSB=g_Idle_Scan_Data[0])
    uint32_t                g_Idle_Scan_Data_DIR[2];        // Flag that indicates the sign of the effective value when the previous value is valid (LSB=g_Idle_Scan_Data[0])
    uint16_t                g_Idle_Calib_Data[cNum_MAX_AFE*2];// Idle scan calibration values
    uint16_t                g_Idle_Scan_Data[cNum_MAX_AFE*2];// Idle scan RAW data
    uint8_t                 g_Idle_Valid_Level;             // The amount of change threshold to end the idle mode
    uint16_t                g_Idle_Change_Value;            // Idle scan amount of change
    uint8_t                 g_Idle_Exit_Value;              // The amount of change threshold to end the idle mode
    uint8_t                 g_Idle2_Exit_Confirm_Counter;   // Idle exit confirmation counter
#endif



    /*=================================================================*/
    /*   finger-palm determination by the outer circumference ADC average value */
    /*=================================================================*/
#if FLARE_FINGER_FINDER__AROUND_LF == 1
    int32_t                 g_Around_LF_candidate;          // Large finger decision candidate finger
    uint8_t                 g_Around_box_xmin[cMax_Report_Finger];// X direction minimum electrode position of the outer peripheral second round
    uint8_t                 g_Around_box_ymin[cMax_Report_Finger];// Y direction maximum electrode position of the outer peripheral second round
    uint8_t                 g_Around_box_xmax[cMax_Report_Finger];// X direction maximum electrode position of the outer peripheral second round
    uint8_t                 g_Around_box_ymax[cMax_Report_Finger];// Y direction maximum electrode position of the outer peripheral second round
    int8_t                  g_Around_LF_counter[cMax_Report_Finger];// Number of times that satisfies the determination conditions of the operating body
#endif

    uint8_t                 g_num_finger_last;              // Index that was previously detected
    uint8_t                 g_num_finger;                   // This time the determined index
    uint32_t                g_Sensor_ON[cNum_MAX_AFE];      // Image Sensing ON bit (the same size as that of the Y number of columns)
    uint16_t                g_LFB;                          // LFB detection values of the respective finger (measured raw values, not rearranged)
    uint16_t                g_SFB;                          // LFB release condition that indicates that it is a Small Finger Bit (less than phi-15)
    uint16_t                g_TFB;                          // Touch Finger Bit (Zv admit that touch the operating surface)
    uint16_t                g_Length_Err_Tap;               // ON detection of magnitude to prohibit the tap
    uint16_t                g_Calc_GRV;                     // This coordinate calculation method
    Pointer_Data            Xdir;
    Pointer_Data            Ydir;
    uint16_t                g_Abs_Z[cMax_Report_Finger];    // Absolute coordinates Z 
    uint16_t                g_Sensor_End;                   // Matrix final number
    uint8_t                 g_Max_Report_Finger;            // 40 largest index of report (although can be smaller after compiled, can not be greater during run-time)
    uint8_t                 g_Image_Filter;                 // Image data filter settings
    int8_t                  g_Movable_Th;                   // Movable determination filter threshold at the time of the contour tracing
    int16_t                 *g_Sensor_Value;// [cNum_MAX_AFE * 32];// Image Sensing amount of change data
    uint32_t                g_Sensor_Mask;
    uint8_t                 g_Resolution_Abs;               // Basic coordinate resolution
    uint8_t                 g_Sensor_Config;                // Sensor Type
    uint8_t                 g_GRV_Calc_ON_Length;           // Electrode size to perform the center of gravity calculation
    uint8_t                 g_Num_Button;                   // PAD number of switches (b0-b3: physical SW number, b4-b7: logic SW number)
    uint8_t                 g_ON_Length_X[cMax_Report_Finger];// ON electrode length of each finger
    uint8_t                 g_ON_Length_Y[cMax_Report_Finger];// ON electrode length of each finger
    uint8_t                 g_Touch_Zv_Th;                  // Electro static variation ZV threshold when a touching finger is detected
    uint8_t                 g_Abs_Z_Mode;                   // Z type selection    0=ZS(Space)  1=ZV(Volume)  2=ZP(Peak)
    uint8_t                 g_Zscale;                       // Z scale
    uint8_t                 g_Valid_Finger[cMax_Report_Finger];    // Valid finger (coordinate's storage number)
    uint16_t                g_Finger_Status[cMax_Report_Finger];// Information of each finger
    uint32_t                g_Negative_Check[cNum_MAX_AFE];        // Negative capacity Calibration run memory bit
    uint16_t                g_Prox_R_AVE;                    // Proximity moving average value of the right
    uint16_t                g_Prox_L_AVE;                    // Proximity moving average value of the left
    uint8_t                 g_Finger_Touch_counter[cMax_Report_Finger];// Touch counter of each finger
    uint8_t                 g_Pointer_Move;                 // Pointer function lock for mobile measurement counter (in the edge swipe also clear)
    uint16_t                g_No_Finger_Counter;            // Counter to measure the time you do not touch (max 655350mS)
    uint16_t                g_No_Motion_ON_Counter;         // Counter that indicates the period of time a touch is inactive
    uint16_t                g_Pointer_Cancel_Timer;         // Pointer movement cancel timer
    uint16_t                g_Tap_Cancel_Timer;             // Tap cancel timer
    uint16_t                g_Finger_Over_Counter;          // Counter that measures that recognize the finger number excessive state is occurring continuously
    uint8_t                 g_Calibration_Ctrl;             // calibration control
    uint8_t                 g_Num_Finger_Change;            // Finger number of the number of changes
    uint16_t                g_Finger_Change_Counter;        // Time counter to measure the finger number of the number of changes
    uint8_t                 g_Touch_counter;                // Touch counter for the tap
    uint8_t                 g_Leave_counter;                // Release counter for the tap
    uint8_t                 g_Prox_R_Inhibit_Counter;       // Counter to measure the time to ban the Palm input of right-hand side
    uint8_t                 g_Prox_L_Inhibit_Counter;       // Counter to measure the time to ban the Palm input of left-hand side
    //uint8_t                 g_num_finger_out;               // This time the determined index
    //uint16_t                g_Finger_Status_out[cMax_Report_Finger];// Information of each finger (Used for Output Data)
    //uint16_t                g_Abs_Z_out[cMax_Report_Finger];// Absolute coordinates Z (for output)
    //uint8_t                 g_Valid_Finger_out[cMax_Report_Finger];// Valid finger (coordinate's storage number)
    uint8_t                 g_Around_LFB_Rate;              // Palm judgment in the outer circumference ADC average Large finger determination threshold - ADC average attenuation rate (%)         FLARE_FINGER_FINDER__AROUND_LF
    uint8_t                 g_Around_LFB_Time;              // Palm judgment in the outer circumference ADC average Recognizes large finger threshold  - Palm confirmed count        FLARE_FINGER_FINDER__AROUND_LF
    uint8_t                 g_Around_LFB_Average;           // Palm judgment in the outer circumference ADC average Recognizes large finger threshold  - ADC average count value    FLARE_FINGER_FINDER__AROUND_LF
    uint8_t                 g_Around_LFB_Zs;                // Palm judgment in the outer circumference ADC average Recognizes large finger threshold  - Zs value                FLARE_FINGER_FINDER__AROUND_LF
    uint8_t                 g_Prox_Num_X;                   // The number of X-axis electrodes for use in Proximity decision (width)
    uint8_t                 g_Prox_Num_Y;                   // The number of Y-axis direction electrode for use in the Proximity decision (height)
    uint8_t                 g_Prox_Th;                      // Proximity decision ADC threshold
    uint8_t                 g_Prox_Inhibit_Time;            // Time setting to prohibit the Palm input
    uint8_t                 g_Zs_LFB_Length;                // Large finger and recognize threshold (electrode length)
    uint8_t                 g_Zs_LFB_Area;                  // Large finger and recognize threshold (electrode area)
    uint8_t                 g_Zs_SFB_Length;                // Small finger and recognize threshold (electrode length)
    uint16_t                g_Finger_Velocity[cMax_Report_Finger];// The moving speed of each finger
    uint8_t                 g_Zs_SFB_Area;                  // Small finger and recognize threshold (electrode area)
    uint8_t                 g_Cusor_Acc_Limit;              // Cursor acceleration limit
    uint8_t                 g_GRV_Unlock_Counter[cMax_Report_Finger];// Counter for removing the lock to the center of gravity calculation
    uint8_t                 g_GRV_Calc_Diff;                // The center of gravity of the calculation two calculation results to unlock the difference ÷ 4
    uint8_t                 g_GRV_Unlock_Time;              // Time setting to remove the lock to the center of gravity calculation
    uint8_t                 g_Touch_Time;                   // Touch recognition number of times
    uint8_t                 g_Gesture_Detect;               // Move count to become a valid finger gesture determination
    uint8_t                 g_Finger_Move_Detect;           // Move count to release the non-operation calibration

#if (FLARE_FINGER_FINDER__JUST_CALC_CONTACTS == 0)
    uint16_t                g_Vaverage[cMax_Report_Finger]; // Adaptive Filter
    uint16_t                g_Adp_Parameter[cMax_Report_Finger];// Adaptive Filter
    uint8_t                 g_Finger_Stop_counter[cMax_Report_Finger];// Move stop time measurement counter of each finger
    uint16_t                g_Big_Noise_Timer;              // Large noise detection timer
    uint8_t                 g_Position_Filter;              // Coordinate calculation filter control
    uint8_t                 g_Jitter_Chk_Counter;           // Jitter confirmation interval counter
    uint8_t                 g_Jitter_Window;                // 80 Cursor absolute coordinates of jitter window settings
    uint8_t                 g_Big_Noise_Continue_Time;      // 87 Time to continue the detection state of large noise 12.5mS / 2 x 320 = 2 seconds
    uint8_t                 g_Mid_Noise_Continue_Time;      // 88 Time to continue the detection state of medium noise 12.5mS / 2 x 320 = 2 seconds
    uint16_t                g_Middle_Noise_Timer;           // Medium noise detection timer
    uint16_t                g_ac_ratio;                     // Sensor pitch correction after acceleration slope value
#endif


    uint8_t                 g_Last_pointing_finger;         // Finger that was used in previous pointing
    uint8_t                 g_Reso_Round_Down_Rel;          // Resolution decrease the number of output relative coordinates with respect to the fundamental resolution (a fraction of)
    uint8_t                 g_Drag_Move;                    // Drag lock movement amount
    uint8_t                 g_Pointing_Lock_Count;          // Relative movement count value to lock in the cursor mode (half)
    uint8_t                 g_Edge_Swipe_flag;              // Edge swipe gesture for the flag
    uint8_t                 g_Edge_Cusor_Disable_Count;     // Count value indicating the distance from the sensor end does not perform the relative output
    uint16_t                g_Rel_Vector_last;              // last of the relative amount of movement

    uint8_t                 g_Pitch_Sens_X;                 // X-axis sensor pitch(1digit = 0.1mm)
    uint8_t                 g_Pitch_Sens_Y;                 // Y-axis sensor pitch(1digit = 0.1mm)

    int8_t                  g_scroll_count_V;               // Scroll code (vertical direction)
    int8_t                  g_scroll_count_H;               // Scroll code (horizontal direction)

    uint8_t                 g_Abs_Buf_PTR;                  // Absolute coordinate buffer pointer 

    uint8_t                 g_Cusor_ACL;                    // Cursor acceleration(%)

    uint8_t                 g_EdgeEx_LFB_NumOn;             // Extended LargeFinger decision Start condition1.  The number of electrodes that detected the finger at the sensor end (0: Extended LargeFinger decision invalid, the number of electrodes)
    uint8_t                 g_EdgeEx_LFB_Area;              // Extended LargeFinger decision Start condition2.  Large finger and recognize threshold at the sensor end (electrode area)
    uint8_t                 g_EdgeEx_LFB_Length;            // Extended LargeFinger decision Start condition3.  Large finger and recognize threshold at the sensor end (electrode length)
    uint8_t                 g_EdgeEx_SFB_NumOn;             // Extended LargeFinger decision End conditions1.  The number of electrodes that detected the finger at the sensor end 
    uint8_t                 g_EdgeEx_SFB_Area;              // Extended LargeFinger decision End conditions2.  Large finger and recognize threshold at the sensor end (electrode area)
    uint8_t                 g_EdgeEx_SFB_Length;            // Extended LargeFinger decision End conditions3.  Large finger and recognize threshold at the sensor end (electrode length)
    uint32_t                g_LFB_EdgeEx;

    int8_t                  RightFrontTbl[4];               // Contour tracing
    int8_t                  RelTbl[4];                      // Next contour tracking number

    Config_Plugin_FlareFingerFinder_RW_t    *configRW;
} Plugin_FlareFingerFinder_Ctx_t;


#endif //__PLUGIN__FLARE_FINGER_FINDER__PRIVATE_H__
