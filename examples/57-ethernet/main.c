#include <stdio.h>
#include <string.h>

#include "chat.h"
#include "led.h"
#include "network.h"
#include "temperature.h"
#include "usart.h"
#include "web.h"

// start snippet main
#define NO_ADDRESS "0.0.0.0"

int main(void)
{
    char address[16] = NO_ADDRESS;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Temperature_Init();

    if (!Network_Init() || !Web_Start() || !Chat_Start()) {
        printf("The network chip doesn't answer.\r\n");
        while (1) {
        }
    }
    printf("Plug in the cable!\r\n");

    while (1) {
        Network_Work();

        if (strcmp(address, Network_Address()) != 0) {
            strcpy(address, Network_Address());
            printf("My address is %s\r\n", address);
        }
        if (line_is_ready) {
            if (line[0] == '@') {
                Chat_Call(line + 1);
            } else {
                Chat_Say(line);
            }
            line_is_ready = 0;
        }
    }
}
// end snippet main
