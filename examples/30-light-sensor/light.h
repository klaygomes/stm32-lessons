#ifndef LIGHT_H
#define LIGHT_H

#include "stm32f10x.h"

void Light_Init(void);
uint32_t Light_Measure(void);
int Light_Level(void);

#endif
