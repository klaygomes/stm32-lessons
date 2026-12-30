#include <stdio.h>

#include "led.h"
#include "remote.h"
#include "usart.h"

// start snippet main
int main(void)
{
    uint8_t address, command;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Remote_Init();

    while (1) {
        if (key_has_come) {
            key_has_come = 0;
            if (Remote_Key(&address, &command)) {
                printf("remote %d, key %d\r\n", address, command);
                LED0 = !LED0;
            }
        }
        if (key_is_held) {
            key_is_held = 0;
            printf("still holding it\r\n");
        }
    }
}
// end snippet main
