#include <stdio.h>

#include "adc.h"
#include "delay.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    ADC1_Init();

    while (1) {
        uint32_t value = ADC1_Measure(ADC_Channel_1);
        float voltage = value * 3.3f / 4096;
        printf("%4lu  %.2f V\r\n", value, voltage);

        LED0 = !LED0;
        delay_ms(500);
    }
}
// end snippet main
