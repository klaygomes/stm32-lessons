#ifndef DS18B20_H
#define DS18B20_H

#include <stdint.h>

void DS18B20_Init(void);
int DS18B20_is_there(void);
void DS18B20_Start(void);
int DS18B20_Read(float *degrees);

#endif
