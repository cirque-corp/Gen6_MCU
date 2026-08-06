#ifndef APPLOGIC_H
#define APPLOGIC_H
#include "CustomMeas_Olympus.h"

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
