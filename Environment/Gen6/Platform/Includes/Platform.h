#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLATFORM_H__
#define __PLATFORM_H__

#include "olympus_1p2.h"

extern const uint32_t	*BLImage_ExtraData;

typedef struct I2cPinMux_t
{
	uint8_t sclGpio;
	uint8_t sdaGpio;
} I2cPinMux_t;

#define PLATFORM_DEFAULT_I2C_SCL_GPIO 4
#define PLATFORM_DEFAULT_I2C_SDA_GPIO 5

I2cPinMux_t Get_I2C_pin_mux(void);

#define PLATFORM_ALIGN ESI_ALIGN_4

#endif // __PLATFORM_H__

#ifdef __cplusplus
}
#endif
