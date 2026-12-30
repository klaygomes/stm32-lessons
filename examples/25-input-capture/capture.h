#ifndef CAPTURE_H
#define CAPTURE_H

#include "stm32f10x.h"

extern volatile uint32_t pulse_length;
extern volatile int pulse_is_ready;

void Capture_Init(void);

#endif
