#ifndef TOUCH_H
#define TOUCH_H

#include "stm32f10x.h"

void Touch_Init(void);
uint32_t Touch_Measure(void);
int Touch_Scan(void);

extern uint32_t touch_untouched;

#endif
