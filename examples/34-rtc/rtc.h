#ifndef RTC_H
#define RTC_H

#include "stm32f10x.h"

typedef enum { STILL_RUNNING, STARTED_NEW, NO_CRYSTAL } rtc_start;

extern volatile int second_has_passed;

rtc_start RTC_Start(void);
void RTC_SetTime(uint32_t seconds);

#endif
