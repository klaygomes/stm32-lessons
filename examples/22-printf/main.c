#include <stdio.h>

#include "delay.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);

    int number = 1234;
    float voltage = 12.34f;
    char name[] = "cauliflower";

    while (1) {
        printf("number  = %d\r\n", number);
        printf("in hex  = %X\r\n", number);
        printf("in octal = %o\r\n", number);
        printf("voltage = %.2f\r\n", voltage);
        printf("name    = %s\r\n\r\n", name);

        LED0 = !LED0;
        delay_ms(500);
    }
}
// end snippet main
