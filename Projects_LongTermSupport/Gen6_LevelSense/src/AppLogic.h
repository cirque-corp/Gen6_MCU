#ifndef APPLOGIC_H
#define APPLOGIC_H
#include "CustomMeas_Gen6.h"

/*
Level Sense Application Logic

PCB Number: 02-001338-00_RevA00


****************** User Story ******************
As a user of the Level Sense application, I want the device to detect and indicate
stud position behind a wall using LED feedback so that I can quickly and reliably
identify stud locations during normal use.

1, Pressing the wake button powers the device ON.
2, Pressing AC_SCAN_SWITCH powers the device OFF.
3, Pressing DEEP_SCAN_SWITCH triggers a forced recalibration cycle.
4, LEDs provide clear visual indication of stud position while scanning.
5, After 45 seconds of inactivity, the device powers OFF automatically to conserve battery.
6, The application operates correctly when powered by battery.

******************** PCB Layout********************* 

                Sensor Electrode Layout
E0_A0 - MUTUAL_CAP_TX
E1_A1 - ELECRODE_LEFT_6
E2_A2 - DRIVEN_SHIELD_LEFT_6
E3_A3 - ELECRODE_LEFT_5
E4_A4 - DRIVEN_SHIELD_LEFT_5
E5_A5 - ELECRODE_LEFT_4
E6_A6 - DRIVEN_SHIELD_LEFT_4
E7_A7 - ELECRODE_LEFT_3
E8_A8 - DRIVEN_SHIELD_LEFT_3
E9_A9 - ELECRODE_LEFT_2
E10_A10 - DRIVEN_SHIELD_LEFT_2
E11_A11 - ELECRODE_LEFT_1
E12_A12 - DRIVEN_SHIELD_LEFT_1
E13_A13 - ELECRODE_CENTER
E14_A14 - DRIVEN_SHIELD_CENTER
E15_A15 - ELECRODE_RIGHT_1
E16_A0 - DRIVEN_SHIELD_RIGHT_1
E17_A1 - ELECRODE_RIGHT_2
E18_A2 - DRIVEN_SHIELD_RIGHT_2
E19_A3 - ELECRODE_RIGHT_3
E20_A4 - DRIVEN_SHIELD_RIGHT_3
E21_A5 - ELECRODE_RIGHT_4
E22_A6 - DRIVEN_SHIELD_RIGHT_4
E23_A7 - ELECRODE_RIGHT_5
E24_A8 - DRIVEN_SHIELD_RIGHT_5
E25_A9 - ELECRODE_RIGHT_6
E26_A10 - DRIVEN_SHIELD_RIGHT_6

                LED Electrode layout
E27_A11 - SL6
E28_A12 - SL5
E29_A13 - SL4
E30_A14 - SL3
E31_A15 - SL2
E32_A0 - SL1
E33_A1 - S_CENTER
E34_A2 - SR1
E35_A3 - SR2
E36_A4 - SR3
E37_A5 - SR4
E38_A6 - SR5
E39_A7 - SR6
E40_A8 - LOW_POWER_LED
E41_A9 - LIVE_WIRE_LED
E42_A10 - DEEP_SCAN_LED

                Button Electrode/Gpio Layout
E43_A11_ICI_16 - AC_SCAN_SWITCH
E44_A12_ICI_15 - DEEP_SCAN_SWITCH

*/

/**
 * @brief Initializes the application logic, including setting up necessary configurations and preparing the system for operation.
 */
void AppLogic_Init(void);


/**
 * @brief Callback function called at the end of each frame with the frame results.
 *
 * @param pCustomMeasTaskInfo Pointer to the custom measurement task info structure.
 */
void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);


/**
 * @brief Processes the application logic. Called in the main loop. 
 */
void AppLogic_Process();

#endif // APPLOGIC_H
