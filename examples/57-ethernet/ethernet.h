#ifndef ETHERNET_H
#define ETHERNET_H

#include <stdint.h>

#define FRAME_SIZE 1536

int Ethernet_Init(const uint8_t address[6]);
int Ethernet_has_cable(void);
void Ethernet_Send(const void *frame, int count);
int Ethernet_Receive(void *frame);

#endif
