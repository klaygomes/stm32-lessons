#ifndef SPI_H
#define SPI_H

#include "stm32f10x.h"

void SPI2_Init(void);
uint8_t SPI2_Swap(uint8_t byte);

#endif
