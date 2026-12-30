#include "delay.h"
#include "led.h"
#include "timer.h"
#include "usart.h"

// start snippet main
extern const void *const vectors[];

int main(void)
{
    SCB->VTOR = (uint32_t)vectors;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    TIM4_Init(7200, 5000);

    send_text((uint32_t)vectors < 0x20000000 ? "I'm new here, and I live in the flash.\r\n"
                                             : "I'm new here, and I live in the RAM.\r\n");
    while (1) {
        LED0 = !LED0;
        delay_ms(200);
    }
}
// end snippet main
