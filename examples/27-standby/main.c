#include <stdio.h>

#include "delay.h"
#include "led.h"
#include "standby.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);

    switch (Standby_WhatHappened()) {
    case JUST_STARTED:   printf("Good morning!\r\n");                       break;
    case WOKEN_BY_KEY:   printf("Who pressed KEY_UP? I was asleep!\r\n");   break;
    case WOKEN_BY_RESET: printf("A reset! What a way to wake me up.\r\n");  break;
    }

    for (int seconds = 5; seconds > 0; seconds--) {
        printf("%d...\r\n", seconds);
        LED0 = !LED0;
        delay_ms(1000);
    }

    printf("Good night.\r\n");
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET) {
    }
    Standby_Enter();
}
// end snippet main
