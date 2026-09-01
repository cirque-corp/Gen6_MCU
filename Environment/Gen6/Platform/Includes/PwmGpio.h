
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PWM_GPIO_H__
#define __PWM_GPIO_H__

typedef enum PWMGpio_t
{
	PwmGpioShift = 0,
	PwmGpioMask = 0x0F,
	PwmNumShift = 4,
	PwmNumMask = 0xF0,

	PWM0_Gpio0  = ( 0 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM0_Gpio1  = ( 0 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM0_Gpio2  = ( 0 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM0_Gpio3  = ( 0 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM0_Gpio4  = ( 0 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM0_Gpio5  = ( 0 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM0_Gpio6  = ( 0 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM0_Gpio7  = ( 0 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM0_Gpio8  = ( 0 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM0_Gpio9  = ( 0 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM0_Gpio10 = ( 0 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM0_Gpio11 = ( 0 << PwmNumShift ) | ( 11 << PwmGpioShift ),
	PWM1_Gpio0  = ( 1 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM1_Gpio1  = ( 1 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM1_Gpio2  = ( 1 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM1_Gpio3  = ( 1 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM1_Gpio4  = ( 1 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM1_Gpio5  = ( 1 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM1_Gpio6  = ( 1 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM1_Gpio7  = ( 1 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM1_Gpio8  = ( 1 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM1_Gpio9  = ( 1 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM1_Gpio10 = ( 1 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM1_Gpio11 = ( 1 << PwmNumShift ) | ( 11 << PwmGpioShift ),
	PWM2_Gpio0  = ( 2 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM2_Gpio1  = ( 2 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM2_Gpio2  = ( 2 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM2_Gpio3  = ( 2 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM2_Gpio4  = ( 2 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM2_Gpio5  = ( 2 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM2_Gpio6  = ( 2 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM2_Gpio7  = ( 2 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM2_Gpio8  = ( 2 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM2_Gpio9  = ( 2 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM2_Gpio10 = ( 2 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM2_Gpio11 = ( 2 << PwmNumShift ) | ( 11 << PwmGpioShift ),
	PWM3_Gpio0  = ( 3 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM3_Gpio1  = ( 3 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM3_Gpio2  = ( 3 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM3_Gpio3  = ( 3 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM3_Gpio4  = ( 3 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM3_Gpio5  = ( 3 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM3_Gpio6  = ( 3 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM3_Gpio7  = ( 3 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM3_Gpio8  = ( 3 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM3_Gpio9  = ( 3 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM3_Gpio10 = ( 3 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM3_Gpio11 = ( 3 << PwmNumShift ) | ( 11 << PwmGpioShift ),
	PWM4_Gpio0  = ( 4 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM4_Gpio1  = ( 4 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM4_Gpio2  = ( 4 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM4_Gpio3  = ( 4 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM4_Gpio4  = ( 4 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM4_Gpio5  = ( 4 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM4_Gpio6  = ( 4 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM4_Gpio7  = ( 4 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM4_Gpio8  = ( 4 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM4_Gpio9  = ( 4 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM4_Gpio10 = ( 4 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM4_Gpio11 = ( 4 << PwmNumShift ) | ( 11 << PwmGpioShift ),

} PWMGpio_t;

#endif //__PWM_GPIO_H__


#ifdef __cplusplus
}
#endif
