#include "remote.h"

volatile int key_has_come;
volatile int key_is_held;

static volatile uint32_t code;

// start snippet init
void Remote_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_9;
    pin.GPIO_Mode  = GPIO_Mode_IPU;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &pin);

    TIM_TimeBaseInitTypeDef timer;
    timer.TIM_Prescaler         = 72 - 1;
    timer.TIM_Period            = 65535;
    timer.TIM_CounterMode       = TIM_CounterMode_Up;
    timer.TIM_ClockDivision     = TIM_CKD_DIV1;
    timer.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM4, &timer);
    TIM_Cmd(TIM4, ENABLE);

    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource9);
    EXTI_InitTypeDef line;
    line.EXTI_Line    = EXTI_Line9;
    line.EXTI_Mode    = EXTI_Mode_Interrupt;
    line.EXTI_Trigger = EXTI_Trigger_Falling;
    line.EXTI_LineCmd = ENABLE;
    EXTI_Init(&line);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = EXTI9_5_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 1;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}
// end snippet init

// start snippet bell
static int is_about(uint16_t time, uint16_t expected)
{
    return time > expected - expected / 11 && time < expected + expected / 11;
}

void EXTI9_5_IRQHandler(void)
{
    static int bits_missing;

    uint16_t time = TIM_GetCounter(TIM4);
    TIM_SetCounter(TIM4, 0);
    EXTI_ClearITPendingBit(EXTI_Line9);

    if (TIM_GetFlagStatus(TIM4, TIM_FLAG_Update) != RESET) {
        TIM_ClearFlag(TIM4, TIM_FLAG_Update);
        time = 0;
    }

    if (is_about(time, 13500)) {
        bits_missing = 32;
    } else if (is_about(time, 11250)) {
        key_is_held = 1;
    } else if (bits_missing > 0 && (is_about(time, 1125) || is_about(time, 2250))) {
        uint32_t bit = is_about(time, 2250);
        code = code >> 1 | bit << 31;
        bits_missing--;
        if (bits_missing == 0) {
            key_has_come = 1;
        }
    } else {
        bits_missing = 0;
    }
}
// end snippet bell

// start snippet key
int Remote_Key(uint8_t *address, uint8_t *command)
{
    uint8_t opposite = code >> 24;

    *address = code;
    *command = code >> 16;
    return (*command ^ opposite) == 0xFF;
}
// end snippet key
