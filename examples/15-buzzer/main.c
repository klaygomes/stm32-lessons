#include "beep.h"
#include "delay.h"
#include "led.h"

int main(void)
{
    LED_Init();
    BEEP_Init();

    // start snippet loop
    while (1) {
        LED0 = !LED0;
        BEEP = !BEEP;
        delay_ms(500);
    }
    // end snippet loop
}
