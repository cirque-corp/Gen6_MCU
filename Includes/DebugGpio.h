/**
 ******************************************************************************
 * @file    DebugGpio.h
 * @brief   This file contains the macros for using GPIOs for debug purposes
 *
 * @date    2019-10-01
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup DebugGpioOlympus Debug GPIO Olympus
 * @brief Debug GPIO Olympus
 * @{
 */
 
#ifndef __DEBUGGPIO_H__
/** @cond GUARD_MACRO */
#define __DEBUGGPIO_H__	/**< Guard macro */
/** @endcond */
#include "ProjectConfig.h"
#include "PlatformFunctions.h"

#if (REAL_HW == 1)
	#if AFE_OLYMPUS_VER >= 102
        #include "olympus_1p2.h"
    #elif AFE_OLYMPUS_VER >= 100
        #error Olympus 1p0 has been deprecated
	#else
		#ifdef GPIO_DEBUG
			#error Error - UpsetRecovery platform not defined
		#endif
	#endif
#else // TEST
	#undef GPIO_DEBUG
#endif


#ifdef GPIO_DEBUG

/** @brief A macro that enables a debug pin output. */
#define GPIO_DEBUG_PIN_OUTPUT_ENABLE(pin)						\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	*A_GPIO_OE |= 1 << (pin);									\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that sets a debug pin high. */
#define GPIO_DEBUG_PIN_HIGH(pin) 								\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	*A_GPIO_DATA_OUT |= 1 << (pin);								\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that sets a debug pin low. */
#define GPIO_DEBUG_PIN_LOW(pin) 								\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	*A_GPIO_DATA_OUT &= ~(1 << (pin));							\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that inverts a debug pin. */
#define GPIO_DEBUG_PIN_INVERT(pin) 								\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	*A_GPIO_DATA_OUT ^= 1 << (pin);								\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that toggles a debug pin. */
#define GPIO_DEBUG_PIN_TOGGLE(pin, count)						\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	for(size_t i = 0; i < (count); ++i)							\
	{															\
		*A_GPIO_DATA_OUT ^= 1 << (pin);							\
	}															\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that pulses a debug pin high. */
#define GPIO_DEBUG_PIN_PULSE_HIGH(pin)							\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	*A_GPIO_DATA_OUT |= 1 << (pin);								\
	*A_GPIO_DATA_OUT &= ~(1 << (pin));							\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that pulses a debug pin low. */
#define GPIO_DEBUG_PIN_PULSE_LOW(pin)							\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	*A_GPIO_DATA_OUT &= ~(1 << (pin));							\
	*A_GPIO_DATA_OUT |= 1 << (pin);								\
	Platform_EnableInterrupts(interruptStatus);					\
}

/** @brief A macro that disabled the JTAG on pins. */
#define GPIO_DEBUG_DISABLE_JTAG     							\
{																\
	uint32_t interruptStatus = Platform_DisableInterrupts();	\
	_SysController.SECURITY = A_SYS_PROT_CODE | (1 << A_SYS_SECURITY_JTAG_DIS_SHIFT); \
	Platform_EnableInterrupts(interruptStatus);					\
}

#else

/** @brief A macro that enables a debug pin output. */
#define GPIO_DEBUG_PIN_OUTPUT_ENABLE(pin) {}
/** @brief A macro that sets a debug pin high. */
#define GPIO_DEBUG_PIN_HIGH(pin) {}
/** @brief A macro that sets a debug pin low. */
#define GPIO_DEBUG_PIN_LOW(pin) {}
/** @brief A macro that inverts a debug pin. */
#define GPIO_DEBUG_PIN_INVERT(pin) {}
/** @brief A macro that toggles a debug pin. */
#define GPIO_DEBUG_PIN_TOGGLE(pin, count) {}
/** @brief A macro that pulses a debug pin high. */
#define GPIO_DEBUG_PIN_PULSE_HIGH(pin) {}
/** @brief A macro that pulses a debug pin low. */
#define GPIO_DEBUG_PIN_PULSE_LOW(pin) {}
/** @brief A macro that disabled the JTAG on pins. */
#define GPIO_DEBUG_DISABLE_JTAG {}

#endif // GPIO_DEBUG

#endif // __DEBUGGPIO_H__

/**
 * @}
 */
