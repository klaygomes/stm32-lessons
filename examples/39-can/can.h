#ifndef CAN_H
#define CAN_H

#include "stm32f10x.h"

typedef struct {
    uint16_t id;
    uint8_t length;
    uint8_t data[8];
} can_message;

void CAN_Start(uint8_t mode);
int CAN_Say(const can_message *message);
int CAN_Hear(can_message *message);

#endif
