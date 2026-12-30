#include <stdio.h>

#include "delay.h"
#include "led.h"
#include "touch.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Touch_Init();

    printf("Untouched: %lu ticks\r\n", touch_untouched);

    int rounds = 0;
    while (1) {
        if (Touch_Scan()) {
            LED1 = !LED1;
            printf("Hey, that tickles!\r\n");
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
