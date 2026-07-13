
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

	PWM0_Gpio0 = ( 0 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM0_Gpio1 = ( 0 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM0_Gpio2 = ( 0 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM0_Gpio3 = ( 0 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM0_Gpio4 = ( 0 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM0_Gpio5 = ( 0 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM0_Gpio6 = ( 0 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM0_Gpio7 = ( 0 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM0_Gpio8 = ( 0 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM0_Gpio9 = ( 0 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM0_Gpio10 = ( 0 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM0_Gpio11 = ( 0 << PwmNumShift ) | ( 11 << PwmGpioShift ),

} PWMGpio_t;

#endif //__PWM_GPIO_H__


#ifdef __cplusplus
}
#endif
