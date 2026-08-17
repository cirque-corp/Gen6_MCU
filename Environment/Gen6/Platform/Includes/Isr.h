#ifdef __cplusplus
extern "C" {
#endif

#ifndef __ISR_H__
#define __ISR_H__

#if (SECURE_BL_MODE == 1)
    void __attribute__((interrupt)) __timer0_interrupt(void);
    void __attribute__((interrupt)) __timer1_interrupt(void);
    void __attribute__((interrupt)) __uart0_interrupt(void);
    void __attribute__((interrupt)) __uart1_interrupt(void);
    void __attribute__((interrupt)) __afe_interrupt(void);
    void __attribute__((interrupt)) __dot_product_interrupt(void);
    void __attribute__((interrupt)) __dma_uart0_interrupt(void);
    void __attribute__((interrupt)) __dma_uart1_interrupt(void);
    void __attribute__((interrupt)) __dma_i2c_interrupt(void);
    void __attribute__((interrupt)) __gpio_interrupt(void);
    void __attribute__((interrupt)) __pwm_timer0_interrupt(void);
    void __attribute__((interrupt)) __pwm_timer1234_interrupt(void);
    void __attribute__((interrupt)) __i2c_interrupt(void);
    void __attribute__((interrupt)) __shtd_interrupt(void);
    void __attribute__((interrupt)) __ps2c_interrupt(void);
    void __attribute__((interrupt)) __ps2h_interrupt(void);
    void __attribute__((interrupt)) __i2cm_interrupt(void);
#else
    void __attribute__((interrupt)) DotProductIsr(void);
    void __attribute__((interrupt)) AfeIsr(void);
    void __attribute__((interrupt)) I2cSlaveIsr(void);
    void __attribute__((interrupt)) TimerIsr0(void);
    void __attribute__((interrupt)) TimerIsr1(void);
    void __attribute__((interrupt)) PwmTimerIsr0(void);
    void __attribute__((interrupt)) PwmTimerIsr1(void);
    void __attribute__((interrupt)) Uart0Isr(void);
    void __attribute__((interrupt)) Uart1Isr(void);
    void __attribute__((interrupt)) GpioIsr(void);
    void __attribute__((interrupt)) DmaUart0Isr(void);
    void __attribute__((interrupt)) DmaUart1Isr(void);
    void __attribute__((interrupt)) DmaI2cIsr(void);
    void __attribute__((interrupt)) ShutdownIsr(void);
    void __attribute__((interrupt)) PS2CIsr(void);
    void __attribute__((interrupt)) PS2HIsr(void);
    void __attribute__((interrupt)) I2cMasterIsr(void);
#endif

#endif // __ISR_H__


#ifdef __cplusplus
}
#endif
