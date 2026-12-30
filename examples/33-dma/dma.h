#ifndef DMA_H
#define DMA_H

#include "stm32f10x.h"

void DMA_Send_Init(void);
void DMA_Send(const char *data, uint16_t length);
int DMA_is_sending(void);

#endif
