#include <stdio.h>

#include "adc_dma.h"
#include "delay.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    ADC_DMA_Init();

    while (1) {
        delay_ms(500);
        LED0 = !LED0;
        printf("knob %4d  thermometer %4d  reference %4d\r\n",
               readings[0], readings[1], readings[2]);
    }
}
// end snippet main
