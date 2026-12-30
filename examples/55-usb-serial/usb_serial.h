#ifndef USB_SERIAL_H
#define USB_SERIAL_H

#include <stdint.h>

void Serial_Start(void);
int Serial_is_open(void);
int Serial_Receive(uint8_t *data);
void Serial_Send(const char *text);

#endif
