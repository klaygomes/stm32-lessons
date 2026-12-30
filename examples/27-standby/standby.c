#include "standby.h"

// start snippet what
int Standby_WhatHappened(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    int was_asleep = PWR_GetFlagStatus(PWR_FLAG_SB) != RESET;
    int was_woken  = PWR_GetFlagStatus(PWR_FLAG_WU) != RESET;

    PWR_ClearFlag(PWR_FLAG_SB);
    PWR_ClearFlag(PWR_FLAG_WU);

    if (!was_asleep) {
        return JUST_STARTED;
    }
    return was_woken ? WOKEN_BY_KEY : WOKEN_BY_RESET;
}
// end snippet what

// start snippet enter
void Standby_Enter(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    PWR_WakeUpPinCmd(ENABLE);
    PWR_ClearFlag(PWR_FLAG_WU);
    PWR_EnterSTANDBYMode();
}
// end snippet enter
