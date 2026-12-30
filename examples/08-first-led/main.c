#include "registers.h"

#define LED0_PIN 5

// start snippet delay
static void delay(volatile unsigned int count)
{
    while (count--) {
    }
}
// end snippet delay

int main(void)
{
    // start snippet clock
    RCC_APB2ENR |= 1u << 3;                  /* turn on the GPIOB clock */
    // end snippet clock

    // start snippet pin
    GPIOB_CRL &= ~(0xFu << (4 * LED0_PIN));  /* clear the 4 settings bits for PB5 */
    GPIOB_CRL |= 0x3u << (4 * LED0_PIN);     /* push-pull output, 50 MHz */
    // end snippet pin

    // start snippet blink
    while (1) {
        GPIOB_BSRR = 1u << (16 + LED0_PIN);  /* PB5 low: LED on */
        delay(400000);
        GPIOB_BSRR = 1u << LED0_PIN;         /* PB5 high: LED off */
        delay(400000);
    }
    // end snippet blink
}
