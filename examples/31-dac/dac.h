#ifndef DAC_H
#define DAC_H

#include "stm32f10x.h"

void DAC1_Init(void);
void DAC1_Write(uint16_t value);

#endif
