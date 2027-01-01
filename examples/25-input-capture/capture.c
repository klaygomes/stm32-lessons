#include "capture.h"

void Capture_Init(void)
{
    // start snippet pin
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_0;
    pin.GPIO_Mode  = GPIO_Mode_IPD;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &pin);
    // end snippet pin

    // start snippet timer
    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = 72 - 1;
    timer.TIM_Period            = 65536 - 1;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM5, &timer);
    // end snippet timer

    // start snippet channel
    TIM_ICInitTypeDef channel;
    channel.TIM_Channel     = TIM_Channel_1;
    channel.TIM_ICPolarity  = TIM_ICPolarity_Rising;
    channel.TIM_ICSelection = TIM_ICSelection_DirectTI;
    channel.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    channel.TIM_ICFilter    = 0;
    TIM_ICInit(TIM5, &channel);
    // end snippet channel

    // start snippet interrupt
    TIM_ClearITPendingBit(TIM5, TIM_IT_Update | TIM_IT_CC1);
    TIM_ITConfig(TIM5, TIM_IT_Update | TIM_IT_CC1, ENABLE);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = TIM5_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    TIM_Cmd(TIM5, ENABLE);
    // end snippet interrupt
}

// start snippet handler
volatile uint32_t pulse_length;
volatile int pulse_is_ready;

void TIM5_IRQHandler(void)
{
    static uint32_t rounds, start;
    static int is_high;

    uint16_t flags = TIM5->SR;
    int new_round = flags & TIM_FLAG_Update;
    int new_edge  = flags & TIM_FLAG_CC1;

    if (new_round) {
        TIM_ClearITPendingBit(TIM5, TIM_IT_Update);
        rounds++;
    }

    if (new_edge) {
        uint32_t ticks = TIM_GetCapture1(TIM5);
        uint32_t now = rounds * 65536 + ticks;
        if (new_round && ticks > 32768) {
            now -= 65536;
        }

        if (is_high) {
            if (!pulse_is_ready) {
                pulse_length = now - start;
                pulse_is_ready = 1;
            }
            TIM_OC1PolarityConfig(TIM5, TIM_ICPolarity_Rising);
        } else {
            start = now;
            TIM_OC1PolarityConfig(TIM5, TIM_ICPolarity_Falling);
        }
        is_high = !is_high;
    }
}
// end snippet handler
