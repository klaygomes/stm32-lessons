#include "delay.h"
#include "key.h"
#include "led.h"
#include "settings.h"

// start snippet main
int main(void)
{
    uint16_t pause = Settings_Read(500);
    int waited = 0;

    LED_Init();
    KEY_Init();

    while (1) {
        if (KEY_Scan(0) == KEY_UP_PRESSED) {
            pause = pause > 50 ? pause / 2 : 1000;
            Settings_Write(pause);
        }

        waited += 10;
        if (waited >= pause) {
            waited = 0;
            LED0 = !LED0;
        }
    }
}
// end snippet main
