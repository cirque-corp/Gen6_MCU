#ifdef __cplusplus
extern "C" {
#endif

/**
******************************************************************************
* @file    GpioIsrManager.h
* @brief   This file contains the declaration for simple GPIO ISR manager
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

#ifndef __GPIOISRMANAGER_H__
#define __GPIOISRMANAGER_H__

#include <stdbool.h>

#define GPIOISRMANAGER_MAX_ISR_SLOTS (17)

#define GPIO0_ISR_SLOT     (0)
#define GPIO1_ISR_SLOT     (1)
#define GPIO2_ISR_SLOT     (2)
#define GPIO3_ISR_SLOT     (3)
#define GPIO4_ISR_SLOT     (4)
#define GPIO5_ISR_SLOT     (5)
#define GPIO6_ISR_SLOT     (6)
#define GPIO7_ISR_SLOT     (7)
#define GPIO8_ISR_SLOT     (8)
#define GPIO9_ISR_SLOT     (9)
#define GPIO10_ISR_SLOT     (10)
#define GPIO11_ISR_SLOT     (11)
#define GPIO12_ISR_SLOT     (12)
#define GPIO13_ISR_SLOT     (13)
#define GPIO14_ISR_SLOT     (14)
#define GPIO15_ISR_SLOT     (15)
#define GPIO16_ISR_SLOT     (16)

typedef void (*GpioIsrCallback)(void* pGpioIsrData);

typedef struct GpioIsrData
{
	GpioIsrCallback Callback;
	void* pCallbackData;

} GpioIsrData;

void GpioIsrManager_Init(void);
bool GpioIsrManager_RegisterIsrCallback(uint32_t IsrSlot, GpioIsrData* pGpioIsrData);

#endif // __GPIOISRMANAGER_H__

#ifdef __cplusplus
}
#endif
