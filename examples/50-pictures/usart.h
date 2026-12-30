#ifndef USART_H
#define USART_H

#include "stm32f10x.h"

#define LINE_SIZE  200

extern char line[LINE_SIZE];
extern volatile int line_is_ready;

void USART1_Init(uint32_t baud_rate);
void send_char(char letter);
void send_text(const char *text);

#endif
