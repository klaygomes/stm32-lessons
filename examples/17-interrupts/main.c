#include "delay.h"
#include "led.h"

// start snippet handler
void EXTI0_IRQHandler(void)
{
    LED1 = !LED1;
}
// end snippet handler

// start snippet init
static void bell_init(void)
{
    NVIC_InitTypeDef bell;
    bell.NVIC_IRQChannel = EXTI0_IRQn;
    bell.NVIC_IRQChannelPreemptionPriority = 2;
    bell.NVIC_IRQChannelSubPriority = 0;
    bell.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&bell);
}
// end snippet init

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    bell_init();

    while (1) {
        delay_ms(1000);
        NVIC_SetPendingIRQ(EXTI0_IRQn);
    }
}
// end snippet main
