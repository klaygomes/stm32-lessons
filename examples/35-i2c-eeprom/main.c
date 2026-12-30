#include <stdio.h>
#include <string.h>

#include "delay.h"
#include "eeprom.h"
#include "i2c.h"
#include "led.h"
#include "usart.h"

// start snippet main
#define SECRET_SIZE 64
#define NEVER_USED  0xFF

int main(void)
{
    char secret[SECRET_SIZE];

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    I2C_Pins_Init();

    while (!EEPROM_is_there()) {
        printf("The memory chip doesn't answer.\r\n");
        delay_ms(500);
    }

    EEPROM_Read(0, secret, SECRET_SIZE);
    secret[SECRET_SIZE - 1] = 0;
    if (secret[0] == NEVER_USED) {
        printf("Tell me a secret!\r\n");
    } else {
        printf("I still know your secret: %s\r\n", secret);
    }

    while (1) {
        if (line_is_ready) {
            strncpy(secret, line, SECRET_SIZE - 1);
            secret[SECRET_SIZE - 1] = 0;
            line_is_ready = 0;

            EEPROM_Write(0, secret, strlen(secret) + 1);
            printf("I'll never forget it.\r\n");
        }
        LED0 = !LED0;
        delay_ms(200);
    }
}
// end snippet main
