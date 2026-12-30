#include "timer.h"
#include "led.h"

void TIM4_Init(uint32_t divide_by, uint32_t ticks)
{
    // start snippet clock
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    // end snippet clock

    // start snippet form
    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = divide_by - 1;
    timer.TIM_Period            = ticks - 1;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM4, &timer);
    // end snippet form

    // start snippet bell
    TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = TIM4_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 3;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
    // end snippet bell

    // start snippet start
    TIM_Cmd(TIM4, ENABLE);
    // end snippet start
}

// start snippet handler
void TIM4_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM4, TIM_IT_Update)) {
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
        LED1 = !LED1;
    }
}
// end snippet handler
