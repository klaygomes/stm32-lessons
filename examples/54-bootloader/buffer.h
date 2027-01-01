#ifndef BUFFER_H
#define BUFFER_H

#include <stdint.h>

#define BUFFER_SIZE (48 * 1024)

extern uint8_t buffer[BUFFER_SIZE];

int Buffer_has_file(void);
uint32_t Buffer_Size(void);
void Buffer_Clear(void);

#endif
