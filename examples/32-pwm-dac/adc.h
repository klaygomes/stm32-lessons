#ifndef ADC_H
#define ADC_H

#include "stm32f10x.h"

void ADC1_Init(void);
uint32_t ADC1_Measure(uint8_t channel);

#endif
