/**
 ******************************************************************************
 * @file    Watchdog.h
 * @brief   This file contains the declaration of the watchdog algorithms
 *
 * @date    2019-12-10
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

 /** @addtogroup Watchdog Watchdog
  * @brief Watchdog
  * @{
  */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __WATCHDOG_H__
#define __WATCHDOG_H__

#include <stdbool.h>
#include <stdint.h>

/**
 * @fn void Watchdog_Start(uint32_t usTimeout);
 *
 * @brief Watchdog start
 *
 * @param usTimeout The timeout.
 */
void Watchdog_Start(uint32_t usTimeout);

/**
 * @fn void Watchdog_Kick();
 *
 * @brief Watchdog kick
 */
void Watchdog_Kick();

/**
 * @fn void Watchdog_Stop();
 *
 * @brief Watchdog stop
 */
void Watchdog_Stop();

/**
 * @fn bool Watchdog_WasResetCause(void);
 *
 * @brief Determines if watchdog was reset cause
 *
 * @return True if it was, false otherwise.
 */
bool Watchdog_WasResetCause(void);

#endif // __WATCHDOG_H__

#ifdef __cplusplus
}
#endif

/**
 * @}
 */
