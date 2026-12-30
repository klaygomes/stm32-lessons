#include <stdio.h>

#include "adc.h"
#include "delay.h"
#include "key.h"
#include "led.h"
#include "pwm_dac.h"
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
    PWM_DAC_Init();

    while (1) {
        int key = KEY_Scan(0);

        if (key == KEY_UP_PRESSED) {
            value += 16;
        }
        if (key == KEY1_PRESSED) {
            value -= 16;
        }
        if (value > PWM_DAC_STEPS) {
            value = PWM_DAC_STEPS;
        }
        if (value < 0) {
            value = 0;
        }

        if (key != NO_KEY) {
            PWM_DAC_Write(value);
            delay_ms(1);
            printf("PWM %3d, about %.2f V, ADC %.2f V\r\n",
                   value, value * 3.3f / PWM_DAC_STEPS,
                   ADC1_Measure(ADC_Channel_1) * 3.3f / 4096);
            LED0 = !LED0;
        }
    }
}
// end snippet main
