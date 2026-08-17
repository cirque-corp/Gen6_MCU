#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CRQ_BUTTON_API_GEN6_GPIO_H__
#define __CRQ_BUTTON_API_GEN6_GPIO_H__

#if (ALL_IN_ONE_COMPILE == 1)
	#include "ProjectConfig.h"
#endif

#include "CRQ_ButtonApi.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
	#ifndef BUTTON_FILTER_COUNT
		#define BUTTON_FILTER_COUNT 3
	#endif
	#ifndef BUTTON_FILTER_SKIP_COUNT
		#define BUTTON_FILTER_SKIP_COUNT 1
	#endif
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER

typedef struct {
	uint16_t    CirqueButtonMapping;
	uint16_t	Gen6GpioMapping;
} Gen6_ButtonGpioMapping_t;


extern Gen6_ButtonGpioMapping_t  *ButtonMapping;
extern size_t                       ButtonMappingEntries;


void Gen6Button_Init();

uint16_t Gen6_GetButtons(void);

#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
	void Gen6_Buttons_TimerCallback(void);
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER


#endif // __CRQ_BUTTON_API_GEN6_GPIO_H__


#ifdef __cplusplus
}
#endif
