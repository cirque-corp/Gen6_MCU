#ifndef APPLOGIC_H
#define APPLOGIC_H
#include "CustomMeas_Olympus.h"


/** Appliance Panel Application Logic 

PCB Number: 02-001225-00_RevA00

***** Physical Layout of LED Labels ******
|   B_LED13  |      B_LED14     |                                   |      LED18      |   B_LED17  |
|   B_LED12  |      B_LED11     |     B_LED9      |      LED20      |      LED19      |   B_LED15  |
|   B_LED10  | S_LED4  | S_LED3 | S_LED2 | S_LED1 | S_LED8 | S_LED7 | S_LED6 | S_LED5 |   B_LED16  |

***** Schematic LED Wiring *****
LED wiring <DeviceIndex_LedIndex>
|   D1_L04   |       D1_L05     |                                   |      D1_L09     |   D1_L08   |
|   D1_L03   |       D1_L02     |     D1_L00      |      D1_L11     |      D1_L10     |   D1_L06   |
|   D1_L01   | D0_L03  | D0_L02 | D0_L01 | D0_L00 | D0_L07 | D0_L06 | D0_L05 | D0_L04 |   D1_L07   |

***** Button/Slider Sensor Electrode Layout *****
Button/Slider Measurement positions
|                                                                                     |  M0_ADC08  |
|  M1_ADC07  |     M1_ADC09     |     M1_ADC11    |     M0_ADC02    |    M0_ADC04     |  M0_ADC11  |
|  M1_ADC05  |  M2_A10 |  M2_A12 |  M2_A14 |  M2_A15  |  M2_A01 |  M2_A03 |  M2_A06   |  M0_ADC13  |

***** User Story *****
As a user interacting with the appliance panel, I want button, proximity, and slider inputs 
to drive LED feedback in real time so that panel state is immediately visible and intuitive.

1, When a button is pressed, the mapped LED toggles between ON and OFF.
2, When hand proximity is detected, the status LEDs turn ON 
    (and turn OFF when proximity is no longer detected, if applicable).
3, When the slider is touched, LEDs illuminate progressively from the start position 
    up to the current touch position.
4, The row of buttons above the slider behaves as a radio group, where only one mapped LED
    is ON at any time and selecting one button turns the previously selected LED OFF.
5, The buttons to the left and right of the slider provide decrement and increment control,
    respectively: a short press adjusts the slider by one position, and a long press repeats
    adjustment continuously while held.
6, If no interaction occurs for 30 seconds, all LEDs turn OFF. When hand proximity is detected again, all LEDs turn ON and then restore to
    their previous state after proximity is removed.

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
