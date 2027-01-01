#include "delay.h"
#include "led.h"

// start snippet handler
void EXTI0_IRQHandler(void)
{
    LED1 = !LED1;
}
// end snippet handler

// start snippet init
static void exti0_init(void)
{
    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = EXTI0_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}
// end snippet init

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    exti0_init();

    while (1) {
        delay_ms(1000);
        NVIC_SetPendingIRQ(EXTI0_IRQn);
    }
}
// end snippet main
