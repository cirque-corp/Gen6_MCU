/**
 ******************************************************************************
 * @file    UpsetRecovery.c
 * @brief   This file contains the implementation of the upset recovery algorithm
 *
 * @date    2019-11-22
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "UpsetRecovery.h"

// debug
#include "ProjectConfig.h"
#include "DebugGpio.h"

#if (REAL_HW == 1)
	#if (SECURE_BL_MODE == 1)
		static __attribute__((used)) __attribute__((section(".upset_ram"))) uint64_t UpsetRecoveryKey;
		static __attribute__((used)) __attribute__((section(".upset_ram"))) uint32_t UpsetRecoveryChecksum;
	#elif AFE_OLYMPUS_VER >= 102
        static __attribute__((used)) __attribute__((section(".quick_ram"))) uint64_t UpsetRecoveryKey;
        static __attribute__((used)) __attribute__((section(".quick_ram"))) uint32_t UpsetRecoveryChecksum;
	#else
		#error Error - UpsetRecovery platform not defined
	#endif
#else // TEST
	uint64_t UpsetRecoveryKey;
	uint32_t UpsetRecoveryChecksum;
#endif

static UpsetRecoveryChecksumRegionSet* pChecksumRegionSet = NULL;

void UpsetRecovery_Init(UpsetRecoveryChecksumRegionSet* pUpsetChecksumRegionSet)
{
	pChecksumRegionSet = pUpsetChecksumRegionSet;
}

void UpsetRecovery_SetUpsetKey(void)
{
	UpsetRecoveryKey = UPSET_RECOVERY_KEY_VALID;
}

void UpsetRecovery_ClearUpsetKey(void)
{
	UpsetRecoveryKey = UPSET_RECOVERY_KEY_INVALID;
}

bool UpsetRecovery_IsKeyValid(void)
{
	return UpsetRecoveryKey == UPSET_RECOVERY_KEY_VALID;
}

bool UpsetRecovery_IsChecksumValid(uint32_t checksum)
{
	return checksum == UpsetRecoveryChecksum;
}

uint32_t UpsetRecovery_GenChecksum(void)
{
	if(pChecksumRegionSet == NULL)
		return(0);

	uint32_t sum = 0;
	UpsetRecoveryChecksumRegion_t* pRegion;
	
	for(size_t i = 0; i < pChecksumRegionSet->numRegions; ++i)
	{
		pRegion = &pChecksumRegionSet->pRegions[i];
		
		for(size_t j = 0; j < pRegion->length; ++j )
		{
			sum += *((uint8_t*)pRegion->startAddress + j);
		}
	}

	return sum;
}

void UpsetRecovery_SetChecksum(uint32_t checksum)
{
	UpsetRecoveryChecksum = checksum;
}

uint32_t UpsetRecovery_GetChecksum(void)
{
	return UpsetRecoveryChecksum;
}
