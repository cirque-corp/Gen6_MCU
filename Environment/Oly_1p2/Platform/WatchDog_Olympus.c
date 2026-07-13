/**
 ******************************************************************************
 * @file    Watchdog_Olympus.c
 * @brief   This file contains the implementation of the watchdog algorithms
 *
 * @date    2019-12-10
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#include <stdio.h>
#include <string.h>

#include "Watchdog.h"
#include "olympus_1p2.h"

 // debug
#include "ProjectConfig.h"
#include "DebugGpio.h"

#define SYS_CPUCLK_VALUE (2)
#define WDT_COUNTS_PER_MICROSECOND ((75000000u / SYS_CPUCLK_VALUE) / 1000000u)

static uint32_t watchdogCount = 0xFFFFFFFF; /**< watchdog counter reload */

static void Watchdog_Unlock(void)
{
	_watchdog.unlock1 = 0x1234;
	_watchdog.unlock2 = 0x5665;
	_watchdog.unlock1 = 0x4321;
}

void Watchdog_Start(uint32_t usTimeout)
{
	watchdogCount = usTimeout * WDT_COUNTS_PER_MICROSECOND;
	Watchdog_Unlock();
	_watchdog.counter = watchdogCount;
	Watchdog_Unlock();
	_watchdog.control = 0x01;
}

void Watchdog_Kick()
{
	Watchdog_Unlock();
	_watchdog.counter = watchdogCount;
}

void Watchdog_Stop()
{
	Watchdog_Unlock();
	_watchdog.control = 0x00;
}

bool Watchdog_WasResetCause(void)
{
	return (_SysController.RST_STAT & A_SYS_RST_STAT__WDT_RST) != 0;
}
