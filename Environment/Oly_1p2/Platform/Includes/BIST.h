/*
 * BIST.h
 *
 *  Created on: Jan 19, 2024
 *      Author: luke
 */

#ifndef PLATFORM_INCLUDES_BIST_H_
#define PLATFORM_INCLUDES_BIST_H_

#include <stdbool.h>
#include <stdint.h>

#include "Config_BIST.h"


bool BIST_Init(const Config_BIST_RO_t * configRO);

void BIST_Process(void);

/** Get the time it taks for the AVCC to decay to the point that it is no longer considered valid
*   A low value may indicate that the capacitor is not connected.
*  @return The decay time in microseconds
*  @note This function uses _timer1.  if something else is already using _timer1, calling this may cause errors
*/
uint32_t BIST_Measure_AVCC_Decay_Time(void);

#endif /* PLATFORM_INCLUDES_BIST_H_ */
