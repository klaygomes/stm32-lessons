#ifndef STANDBY_H
#define STANDBY_H

#include "stm32f10x.h"

#define JUST_STARTED    0
#define WOKEN_BY_KEY    1
#define WOKEN_BY_RESET  2

int  Standby_WhatHappened(void);
void Standby_Enter(void);

#endif
