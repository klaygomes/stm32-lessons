// start snippet top
#include "registers.h"

#define LED0_PIN 5
// end snippet top

// start snippet settings
#define TIMER_PRESCALER  8   /* 8 MHz / 8 = 1 tick per microsecond */
#define PERIOD_TICKS     500  /* 500 microseconds = 2000 cycles per second */
#define BRIGHTNESS_STEPS 250
#define STEP_DELAY       6750 /* about 6 ms: one breath takes about 3 seconds */
// end snippet settings

// start snippet delay
static void delay(volatile unsigned int count)
{
    while (count--) {
    }
}
// end snippet delay

// start snippet clocks_on
static void clocks_on(void)
{
    RCC_APB2ENR |= 1u << 0;  /* AFIO, for the pin remap */
    RCC_APB2ENR |= 1u << 3;  /* GPIOB */
    RCC_APB1ENR |= 1u << 1;  /* TIM3 */
}
// end snippet clocks_on

// start snippet connect_timer_to_led
static void connect_timer_to_led(void)
{
    AFIO_MAPR = (AFIO_MAPR & ~(0x3u << 10)) | (0x2u << 10);  /* TIM3 channel 2 on PB5 */

    GPIOB_CRL &= ~(0xFu << (4 * LED0_PIN));
    GPIOB_CRL |= 0xBu << (4 * LED0_PIN);  /* the timer drives the pin */
}
// end snippet connect_timer_to_led

// start snippet start_pwm
static void start_pwm(void)
{
    TIM3_PSC = TIMER_PRESCALER - 1;
    TIM3_ARR = PERIOD_TICKS - 1;
    TIM3_CCR2 = 0;

    TIM3_CCMR1 = (0x6u << 12) | (1u << 11);  /* PWM mode 1, change CCR2 between cycles */
    TIM3_CCER = (1u << 5) | (1u << 4);       /* active low, output on */

    TIM3_EGR = 1u << 0;                /* load the settings now */
    TIM3_CR1 = (1u << 7) | (1u << 0);  /* buffer ARR, start counting */
}
// end snippet start_pwm

// start snippet set_brightness
static void set_brightness(unsigned int step)
{
    TIM3_CCR2 = (step * step * PERIOD_TICKS) / (BRIGHTNESS_STEPS * BRIGHTNESS_STEPS);
}
// end snippet set_brightness

// start snippet main
int main(void)
{
    clocks_on();
    connect_timer_to_led();
    start_pwm();

    while (1) {
        for (unsigned int step = 0; step < BRIGHTNESS_STEPS; step++) {
            set_brightness(step);
            delay(STEP_DELAY);
        }
        for (unsigned int step = BRIGHTNESS_STEPS; step > 0; step--) {
            set_brightness(step);
            delay(STEP_DELAY);
        }
    }
}
// end snippet main
