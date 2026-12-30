#ifndef PWM_H
#define PWM_H

#include "stm32f10x.h"

void TIM3_PWM_Init(uint32_t divide_by, uint32_t ticks);

#endif
