/**
******************************************************************************
* @file    GpioIsrManager.c
* @brief   This file contains the implementation for simple GPIO ISR manager
*
* @date    2017-12-15
* @copyright (C) 2017 by Cirque Corporation
*
* @attention
*
* This Software is copyrighted and owned by Cirque Corporation and is being
* licensed, not sold.  Licensee acknowledges that the Software contains
* copyrighted and proprietary material and Licensee may not decompile,
* reverse engineer or otherwise reduce the object code form of the
* Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
* or create derivative works based upon the Software in whole or in part.
* Licensee may not remove any copyright or other proprietary notices from
* the Software.  Licensee may not copy or reproduce the Software.  Cirque
* Corporation does not grant any express or implied right to Licensee
* under any patents, copyrights, trademarks, trade secret or any other
* intellectual property or proprietary right.
*
******************************************************************************
*/

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "olympus_1p2.h"
#include <esirisc/interrupt.h>
#include "config.h"

#include "GpioIsrManager.h"

GpioIsrData GpioIsrDataArray[GPIOISRMANAGER_MAX_ISR_SLOTS];

void GpioIsrManager_Init(void)
{
	memset(GpioIsrDataArray, 0, sizeof(GpioIsrDataArray));
}

bool GpioIsrManager_RegisterIsrCallback(uint32_t IsrSlot, GpioIsrData* pGpioIsrData)
{
	if(IsrSlot >= GPIOISRMANAGER_MAX_ISR_SLOTS)
		return(false);
	
	if(pGpioIsrData == NULL || pGpioIsrData->Callback == NULL)
		return(false);
	
	GpioIsrDataArray[IsrSlot] = *pGpioIsrData;
	return(true);
}

// This is the one and only GPIO ISR. 
#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __gpio_interrupt(void)
#else
void __attribute__((interrupt)) GpioIsr(void)
#endif
{
	uint32_t IntFlags = (_GPIO.INT_MSK_FLGS);

	for(uint32_t i = 0; (i < GPIOISRMANAGER_MAX_ISR_SLOTS) && (IntFlags != 0); ++i)
	{	
		if((IntFlags & 0x01) != 0)
		{
			if(GpioIsrDataArray[i].Callback != NULL)
			{
				GpioIsrDataArray[i].Callback(GpioIsrDataArray[i].pCallbackData);
			}
			else
			{
				_GPIO.INT_MASK |= (1 << i);
			}
		}

		IntFlags >>= 1;
	}

	esi_interrupt_acknowledge(VectorNumber_Vgpio);
}


