#include <stdio.h>

#include "led.h"
#include "rs485.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    RS485_Init(9600);
    printf("Type something, and I'll send it over the long wire.\r\n");

    while (1) {
        if (line_is_ready) {
            RS485_Send(line);
            RS485_Send("\r\n");
            printf("me:    %s\r\n", line);
            line_is_ready = 0;
        }
        if (message_is_ready) {
            printf("them:  %s\r\n", message);
            LED0 = !LED0;
            message_is_ready = 0;
        }
    }
}
// end snippet main
