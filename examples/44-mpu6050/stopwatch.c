#include "stm32f10x.h"
#include "stopwatch.h"

void Stopwatch_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = 72 - 1;
    timer.TIM_Period            = 65535;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM4, &timer);
    TIM_Cmd(TIM4, ENABLE);
}

float Stopwatch_Lap(void)
{
    uint16_t time = TIM_GetCounter(TIM4);
    TIM_SetCounter(TIM4, 0);
    return time / 1000000.0f;
}
