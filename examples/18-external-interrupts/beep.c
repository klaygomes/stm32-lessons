#include "beep.h"

void BEEP_Init(void)
{
    RCC_APB2PeriphClockCmd(BEEP_CLOCK, ENABLE);
    GPIO_ResetBits(BEEP_PORT, BEEP_PIN);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = BEEP_PIN;
    pin.GPIO_Mode  = GPIO_Mode_Out_PP;
    pin.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_PORT, &pin);
}
