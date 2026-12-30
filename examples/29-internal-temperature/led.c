#include "led.h"

void LED_Init(void)
{
    // start snippet clock
    RCC_APB2PeriphClockCmd(LED0_CLOCK | LED1_CLOCK, ENABLE);
    // end snippet clock

    // start snippet off
    GPIO_SetBits(LED0_PORT, LED0_PIN);
    GPIO_SetBits(LED1_PORT, LED1_PIN);
    // end snippet off

    // start snippet form
    GPIO_InitTypeDef pin;
    pin.GPIO_Mode  = GPIO_Mode_Out_PP;
    pin.GPIO_Speed = GPIO_Speed_50MHz;

    pin.GPIO_Pin = LED0_PIN;
    GPIO_Init(LED0_PORT, &pin);

    pin.GPIO_Pin = LED1_PIN;
    GPIO_Init(LED1_PORT, &pin);
    // end snippet form
}
