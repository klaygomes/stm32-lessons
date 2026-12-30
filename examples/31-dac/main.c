#include <stdio.h>

#include "adc.h"
#include "dac.h"
#include "delay.h"
#include "key.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    int value = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    ADC1_Init();
    DAC1_Init();

    while (1) {
        int key = KEY_Scan(0);

        if (key == KEY_UP_PRESSED) {
            value += 400;
        }
        if (key == KEY1_PRESSED) {
            value -= 400;
        }
        if (value > 4095) {
            value = 4095;
        }
        if (value < 0) {
            value = 0;
        }

        if (key != NO_KEY) {
            DAC1_Write(value);
            delay_ms(1);
            printf("DAC %4d, about %.2f V, ADC %4lu\r\n",
                   value, value * 3.3f / 4096, ADC1_Measure(ADC_Channel_4));
            LED0 = !LED0;
        }
    }
}
// end snippet main
