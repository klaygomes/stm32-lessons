#include "beep.h"
#include "delay.h"
#include "exti.h"
#include "key.h"
#include "led.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    BEEP_Init();
    KEY_Init();
    Button_Interrupts_Init();

    while (1) {
        LED0 = !LED0;
        delay_ms(200);
    }
}
// end snippet main
