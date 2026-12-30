#ifndef TIMER_H
#define TIMER_H

#include "stm32f10x.h"

void TIM4_Init(uint32_t divide_by, uint32_t ticks);

#endif
