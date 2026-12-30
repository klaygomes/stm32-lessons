#include "delay.h"
#include "led.h"
#include "timer.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    TIM4_Init(7200, 5000);

    while (1) {
        LED0 = !LED0;
        delay_ms(200);
    }
}
// end snippet main
