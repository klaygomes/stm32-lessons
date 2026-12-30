#ifndef LISTENER_H
#define LISTENER_H

#include <stdint.h>

void Listener_Start(int samples_per_second);
void Listener_Stop(void);
void Listener_SetGain(int times);
const uint8_t *Listener_Next(void);

#endif
