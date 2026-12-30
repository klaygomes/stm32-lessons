#include "beep.h"
#include "delay.h"
#include "key.h"
#include "led.h"

int main(void)
{
    LED_Init();
    BEEP_Init();
    KEY_Init();

    // start snippet loop
    int rounds = 0;

    while (1) {
        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED: LED1 = 0; break;
        case KEY1_PRESSED:   LED1 = 1; break;
        case KEY2_PRESSED:   BEEP = 1; break;
        case KEY0_PRESSED:   BEEP = 0; break;
        }

        rounds++;
        if (rounds == 20) {
            rounds = 0;
            LED0 = !LED0;
        }
    }
    // end snippet loop
}
