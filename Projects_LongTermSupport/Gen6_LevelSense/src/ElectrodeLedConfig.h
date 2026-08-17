#ifndef ELECTRODELEDCONFIG_H_
#define ELECTRODELEDCONFIG_H_

#include <stddef.h>
#include <stdint.h>

typedef struct
{
	uint8_t pinIndex : 6;
	uint8_t reserved : 2;
} ElectrodeLEDConfig_t;

extern const ElectrodeLEDConfig_t ElectrodeLEDConfigs[];
extern const size_t ElectrodeLEDConfigsSize;
extern uint32_t ElectrodeLED_CurrentState;

#endif /* ELECTRODELEDCONFIG_H_ */
