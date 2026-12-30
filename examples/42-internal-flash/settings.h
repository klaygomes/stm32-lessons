#ifndef SETTINGS_H
#define SETTINGS_H

#include "stm32f10x.h"

uint16_t Settings_Read(uint16_t if_empty);
void Settings_Write(uint16_t value);

#endif
