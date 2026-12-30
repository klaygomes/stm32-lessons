#include <stdio.h>

#include "delay.h"
#include "led.h"
#include "light.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Light_Init();

    while (1) {
        printf("light: %d\r\n", Light_Level());

        LED0 = !LED0;
        delay_ms(500);
    }
}
// end snippet main
