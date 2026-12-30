#ifndef ADC_DMA_H
#define ADC_DMA_H

#include "stm32f10x.h"

#define CHANNELS 3

extern volatile uint16_t readings[CHANNELS];

void ADC_DMA_Init(void);

#endif
