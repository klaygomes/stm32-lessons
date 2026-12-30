#ifndef REMOTE_H
#define REMOTE_H

#include "stm32f10x.h"

extern volatile int key_has_come;
extern volatile int key_is_held;

void Remote_Init(void);
int Remote_Key(uint8_t *address, uint8_t *command);

#endif
