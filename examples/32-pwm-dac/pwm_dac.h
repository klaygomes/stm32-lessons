#ifndef PWM_DAC_H
#define PWM_DAC_H

#include "stm32f10x.h"

#define PWM_DAC_STEPS 256

void PWM_DAC_Init(void);
void PWM_DAC_Write(uint16_t value);

#endif
