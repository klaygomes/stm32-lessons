#include "delay.h"
#include "led.h"

int main(void)
{
    LED_Init();

    // start snippet loop
    while (1) {
        LED0 = 0;
        LED1 = 1;
        delay_ms(500);
        LED0 = 1;
        LED1 = 0;
        delay_ms(500);
    }
    // end snippet loop
}
