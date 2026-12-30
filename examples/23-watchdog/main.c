#include <stdio.h>

#include "delay.h"
#include "key.h"
#include "led.h"
#include "usart.h"
#include "watchdog.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);

    if (RCC_GetFlagStatus(RCC_FLAG_IWDGRST)) {
        printf("Ouch! The dog bit me.\r\n");
    } else {
        printf("Good morning!\r\n");
    }
    RCC_ClearFlag();

    Watchdog_Start(1280);

    int rounds = 0;
    while (1) {
        if (KEY_Scan(0) == KEY_UP_PRESSED) {
            Watchdog_Feed();
            LED1 = 0;
            printf("Yum.\r\n");
        }

        rounds++;
        if (rounds == 20) {
            rounds = 0;
            LED0 = !LED0;
        }
    }
}
// end snippet main
