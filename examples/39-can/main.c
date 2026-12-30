#include <stdio.h>

#include "can.h"
#include "key.h"
#include "led.h"
#include "usart.h"

// start snippet names
#define ALARM  0x010
#define SPEED  0x123
// end snippet names

// start snippet send
static void send(uint16_t id, uint8_t value)
{
    can_message message = {.id = id, .length = 1, .data = {value}};

    if (CAN_Say(&message)) {
        printf("I said:   %03X %d\r\n", id, value);
    } else {
        printf("Nobody has heard me.\r\n");
    }
}
// end snippet send

// start snippet main
int main(void)
{
    uint8_t mode = CAN_Mode_LoopBack;
    uint8_t speed = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    CAN_Start(mode);
    printf("I'm talking to myself.\r\n");

    while (1) {
        can_message message;

        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED:
            mode = mode == CAN_Mode_Normal ? CAN_Mode_LoopBack : CAN_Mode_Normal;
            CAN_Start(mode);
            printf(mode == CAN_Mode_Normal ? "Hello, everybody!\r\n" : "I'm talking to myself.\r\n");
            break;
        case KEY1_PRESSED:
            speed += 10;
            send(SPEED, speed);
            break;
        case KEY0_PRESSED:
            send(ALARM, 1);
            break;
        }

        if (CAN_Hear(&message)) {
            printf("I heard:  %03X %d\r\n", message.id, message.data[0]);
            if (message.id == ALARM) {
                LED1 = !LED1;
            }
        }
    }
}
// end snippet main
