#include <stdio.h>

#include "delay.h"
#include "key.h"
#include "led.h"
#include "usart.h"
#include "window.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);

    if (RCC_GetFlagStatus(RCC_FLAG_WWDGRST)) {
        printf("\r\nThe window dog bit me.\r\n");
    } else {
        printf("\r\nGood morning!\r\n");
    }
    RCC_ClearFlag();

    LED0 = 0;
    delay_ms(500);
    LED0 = 1;

    Window_Start();

    while (1) {
        int work = 30;

        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED: work = 5;   break;
        case KEY1_PRESSED:   work = 200; break;
        }

        delay_ms(work);
        Window_Feed();
        LED1 = !LED1;
    }
}
// end snippet main
