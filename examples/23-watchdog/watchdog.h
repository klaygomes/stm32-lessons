#ifndef WATCHDOG_H
#define WATCHDOG_H

#include "stm32f10x.h"

void Watchdog_Start(uint32_t milliseconds);
void Watchdog_Feed(void);

#endif
