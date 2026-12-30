#include "led.h"

static void delay(volatile unsigned int count)
{
    while (count--) {
    }
}

int main(void)
{
    LED_Init();

    // start snippet blink
    while (1) {
        GPIO_ResetBits(LED0_PORT, LED0_PIN);
        delay(3000000);
        GPIO_SetBits(LED0_PORT, LED0_PIN);
        delay(3000000);
    }
    // end snippet blink
}
