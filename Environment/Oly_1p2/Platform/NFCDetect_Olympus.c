/**
******************************************************************************
* @file    NFCDetect.c
* @brief   This file contains the NFC detect implementation for Olympus
*
* @date    2017-12-18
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

#if (NFC_DETECT == 1)
#include <stdint.h>
#include <stdbool.h>

#include "olympus_1p2.h"
#include "config.h"
#include "GpioIsrManager.h"
#include "NFCDetect_Olympus.h"
#include "QuickMeasView.h"
#include "PlatformFunctions.h"

void NFCDetect_GpioIsrCallback(void* pCallbackData);

void NFCDetect_Init(NFCDetectData* pNFCDetectData)
{
	// register gpio handler
	GpioIsrData tempIsrData = {
		.Callback = NFCDetect_GpioIsrCallback,
		.pCallbackData = pNFCDetectData,
	};
	
	GpioIsrManager_RegisterIsrCallback(pNFCDetectData->NFCGpioIsrSlot, &tempIsrData);
	
	// setup GPIO
	// not output
	_GPIO.OE &= ~pNFCDetectData->NFCPin;
	// is input
	_GPIO.IE |= pNFCDetectData->NFCPin;

	// enable pull up/down
	if(pNFCDetectData->bDisablePullUpDown == false)
	{
		if(pNFCDetectData->bIsPullUp)
		{
			_GPIO.PULL_POL &= ~(pNFCDetectData->NFCPin);
		}
		else
		{
			_GPIO.PULL_POL |= pNFCDetectData->NFCPin;
		}
		_GPIO.PULL_EN |= pNFCDetectData->NFCPin;
	}
	else
	{
		_GPIO.PULL_EN &= ~pNFCDetectData->NFCPin;
	}

	// interrupt not masked
	_GPIO.INT_MASK &= ~pNFCDetectData->NFCPin;
	// interrupt type level
	_GPIO.INT_TYPE &= ~pNFCDetectData->NFCPin;
	
	if(pNFCDetectData->bIsActiveLow)
	{
		// interrupt polarity falling/low
		_GPIO.INT_POL &= ~pNFCDetectData->NFCPin;
	}
	else
	{
		// interrupt polarity rising/high
		_GPIO.INT_POL |= pNFCDetectData->NFCPin;
	}

	NFCDetect_DisableDetection(pNFCDetectData);
}

void NFCDetect_EnableDetection(NFCDetectData* pNFCDetectData)
{
	#if (DEBUG_TRACING == 1)
	if (QMV_IS_ENABLED(QMV_NFCData))
	{
		QuickMeasView_SendTextPacket(QMV_TextData, "NFC Detect Enabled\r\n");
	}
	#endif 

	uint32_t intStatus = Platform_DisableInterrupts();
	
	// clear any pending interrupt
	_GPIO.INT_RAW_FLGS |= pNFCDetectData->NFCPin;

	if( ((_GPIO.DATA_IN & pNFCDetectData->NFCPin) == 0) == pNFCDetectData->bIsActiveLow )
	{
		// Pin is already in active state
		pNFCDetectData->bNFCDetected = true;
	}
	else
	{
		// reset detected
		pNFCDetectData->bNFCDetected = false;
	}
	// enable interrupt
	_GPIO.INT_EN |= pNFCDetectData->NFCPin;

	Platform_EnableInterrupts(intStatus);
}

void NFCDetect_DisableDetection(NFCDetectData* pNFCDetectData)
{
	// disable interrupt
	_GPIO.INT_EN &= ~pNFCDetectData->NFCPin;
	// clear interrupt flag
	_GPIO.INT_RAW_FLGS |= pNFCDetectData->NFCPin;
	
	pNFCDetectData->bNFCDetectedPrev = pNFCDetectData->bNFCDetected;
	pNFCDetectData->bNFCDetected = false;
	
	#if (DEBUG_TRACING == 1)
	if (QMV_IS_ENABLED(QMV_NFCData))
	{
		QuickMeasView_SendTextPacket(QMV_TextData, "NFC Detect Disabled\r\n\n");
	}
	#endif
}

bool NFCDetect_WasEventDetected(NFCDetectData* pNFCDetectData)
{
	return pNFCDetectData->bNFCDetected;
}

bool NFCDetect_WasEventDetectedPreviously(NFCDetectData* pNFCDetectData)
{
	return pNFCDetectData->bNFCDetectedPrev;
}

void NFCDetect_GpioIsrCallback(void* pCallbackData)
{
	NFCDetectData* pNFCDetectData = (NFCDetectData*)pCallbackData;
	
	// disable interrupt
	_GPIO.INT_EN &= ~pNFCDetectData->NFCPin;
	// clear interrupt flag
	_GPIO.INT_RAW_FLGS |= pNFCDetectData->NFCPin;

	pNFCDetectData->bNFCDetected = true;
}

#else

#include "NFCDetect.h"

void NFCDetect_EnableDetection(NFCDetectData* pNFCDetectData) {}

void NFCDetect_DisableDetection(NFCDetectData* pNFCDetectData) {}

bool NFCDetect_WasEventDetected(NFCDetectData* pNFCDetectData)
{
    return false;
}

bool NFCDetect_WasEventDetectedPreviously(NFCDetectData* pNFCDetectData)
{
    return false;
}
#endif

