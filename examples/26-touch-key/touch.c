#include "touch.h"
#include "delay.h"

uint32_t touch_untouched;

// start snippet pin
static void set_pin(GPIOMode_TypeDef mode)
{
    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_1;
    pin.GPIO_Mode  = mode;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &pin);
}
// end snippet pin

// start snippet measure
uint32_t Touch_Measure(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_1);
    set_pin(GPIO_Mode_Out_PP);
    delay_ms(1);

    TIM_SetCounter(TIM5, 0);
    TIM_ClearFlag(TIM5, TIM_FLAG_CC2 | TIM_FLAG_Update);
    set_pin(GPIO_Mode_IN_FLOATING);

    while (TIM_GetFlagStatus(TIM5, TIM_FLAG_CC2) == RESET) {
        if (TIM_GetFlagStatus(TIM5, TIM_FLAG_Update)) {
            return 65535;
        }
    }
    return TIM_GetCapture2(TIM5);
}
// end snippet measure

void Touch_Init(void)
{
    // start snippet timer
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);

    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = 1 - 1;
    timer.TIM_Period            = 65536 - 1;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM5, &timer);
    // end snippet timer

    // start snippet channel
    TIM_ICInitTypeDef channel;
    channel.TIM_Channel     = TIM_Channel_2;
    channel.TIM_ICPolarity  = TIM_ICPolarity_Rising;
    channel.TIM_ICSelection = TIM_ICSelection_DirectTI;
    channel.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    channel.TIM_ICFilter    = 0;
    TIM_ICInit(TIM5, &channel);
    TIM_Cmd(TIM5, ENABLE);
    // end snippet channel

    // start snippet learn
    uint32_t sum = 0;
    for (int i = 0; i < 16; i++) {
        sum += Touch_Measure();
    }
    touch_untouched = sum / 16;
    // end snippet learn
}

// start snippet scan
int Touch_Scan(void)
{
    static int quiet = 3;

    if (Touch_Measure() < touch_untouched * 5 / 4) {
        quiet++;
        return 0;
    }

    int is_new = quiet >= 3;
    quiet = 0;
    return is_new;
}
// end snippet scan
