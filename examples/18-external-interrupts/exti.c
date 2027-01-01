#include "exti.h"
#include "beep.h"
#include "key.h"
#include "led.h"

// start snippet nvic
static void enable_interrupt(uint8_t channel, uint8_t sub_priority)
{
    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = channel;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = sub_priority;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}
// end snippet nvic

void Button_Interrupts_Init(void)
{
    // start snippet wire
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOE, GPIO_PinSource2);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOE, GPIO_PinSource3);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOE, GPIO_PinSource4);
    // end snippet wire

    // start snippet edges
    EXTI_InitTypeDef line;
    line.EXTI_Mode    = EXTI_Mode_Interrupt;
    line.EXTI_LineCmd = ENABLE;

    line.EXTI_Line    = EXTI_Line0;
    line.EXTI_Trigger = EXTI_Trigger_Rising;
    EXTI_Init(&line);

    line.EXTI_Line    = EXTI_Line2 | EXTI_Line3 | EXTI_Line4;
    line.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_Init(&line);
    // end snippet edges

    // start snippet listen
    enable_interrupt(EXTI0_IRQn, 3);
    enable_interrupt(EXTI2_IRQn, 2);
    enable_interrupt(EXTI3_IRQn, 1);
    enable_interrupt(EXTI4_IRQn, 0);
    // end snippet listen
}

// start snippet handler
void EXTI0_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line0);
    LED1 = 0;
}
// end snippet handler

// start snippet others
void EXTI3_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line3);
    LED1 = 1;
}

void EXTI2_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line2);
    BEEP = 1;
}

void EXTI4_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line4);
    BEEP = 0;
}
// end snippet others
