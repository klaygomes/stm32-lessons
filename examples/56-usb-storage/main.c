#include "delay.h"
#include "disks.h"
#include "led.h"
#include "usb_drive.h"

// start snippet main
#define QUIET_LOOPS  500

int main(void)
{
    int quiet = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    Drive_Start();

    while (1) {
        if (Drive_Work()) {
            LED1 = 0;
            quiet = 0;
            continue;
        }

        delay_ms(1);
        if (++quiet % QUIET_LOOPS == 0) {
            LED0 = !LED0;
            LED1 = 1;
            Disks_Finish();
        }
    }
}
// end snippet main
