#include <stdio.h>

#include "capture.h"
#include "delay.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Capture_Init();

    printf("Press KEY_UP.\r\n");

    int rounds = 0;
    while (1) {
        if (pulse_is_ready) {
            pulse_is_ready = 0;
            printf("%lu microseconds\r\n", pulse_length);
        }

        rounds++;
        if (rounds == 20) {
            rounds = 0;
            LED0 = !LED0;
        }
        delay_ms(10);
    }
}
// end snippet main
