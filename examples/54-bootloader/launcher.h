#ifndef LAUNCHER_H
#define LAUNCHER_H

#include <stdint.h>

int Launcher_is_program(uint32_t place, uint32_t size);
int Launcher_Copy(uint32_t place, const uint8_t *program, uint32_t size);
void Launcher_Start(uint32_t place);

#endif
