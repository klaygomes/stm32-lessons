#include <stdio.h>

#include "delay.h"
#include "ds18b20.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    DS18B20_Init();

    while (1) {
        float degrees;

        DS18B20_Start();
        delay_ms(800);
        if (DS18B20_Read(&degrees)) {
            printf("%.2f degrees\r\n", degrees);
        } else {
            printf("I can't hear the sensor.\r\n");
        }
        LED0 = !LED0;
    }
}
// end snippet main
