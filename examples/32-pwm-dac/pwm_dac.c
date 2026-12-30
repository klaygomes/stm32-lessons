#include "pwm_dac.h"

// start snippet init
void PWM_DAC_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_TIM1, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_8;
    pin.GPIO_Mode  = GPIO_Mode_AF_PP;
    pin.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &pin);

    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = 0;
    timer.TIM_Period            = PWM_DAC_STEPS - 1;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM1, &timer);

    TIM_OCInitTypeDef channel;
    TIM_OCStructInit(&channel);
    channel.TIM_OCMode      = TIM_OCMode_PWM1;
    channel.TIM_OCPolarity  = TIM_OCPolarity_High;
    channel.TIM_OutputState = TIM_OutputState_Enable;
    channel.TIM_Pulse       = 0;
    TIM_OC1Init(TIM1, &channel);
    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);

    TIM_CtrlPWMOutputs(TIM1, ENABLE);
    TIM_Cmd(TIM1, ENABLE);
}
// end snippet init

// start snippet write
void PWM_DAC_Write(uint16_t value)
{
    TIM_SetCompare1(TIM1, value);
}
// end snippet write
