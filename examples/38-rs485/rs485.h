#ifndef RS485_H
#define RS485_H

#include "stm32f10x.h"

#define MESSAGE_SIZE 200

extern char message[MESSAGE_SIZE];
extern volatile int message_is_ready;

void RS485_Init(uint32_t baud_rate);
void RS485_Send(const char *text);

#endif
