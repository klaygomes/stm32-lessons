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
        LED0 = !LED0;
        delay(3000000);
    }
    // end snippet blink
}
