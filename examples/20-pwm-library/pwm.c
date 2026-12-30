#include "pwm.h"

void TIM3_PWM_Init(uint32_t divide_by, uint32_t ticks)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

    GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);
    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_5;
    pin.GPIO_Mode  = GPIO_Mode_AF_PP;
    pin.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &pin);

    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = divide_by - 1;
    timer.TIM_Period            = ticks - 1;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM3, &timer);

    // start snippet channel
    TIM_OCInitTypeDef channel;
    TIM_OCStructInit(&channel);
    channel.TIM_OCMode      = TIM_OCMode_PWM1;
    channel.TIM_OCPolarity  = TIM_OCPolarity_Low;
    channel.TIM_OutputState = TIM_OutputState_Enable;
    channel.TIM_Pulse       = 0;
    TIM_OC2Init(TIM3, &channel);
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM3, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    // end snippet channel
}
