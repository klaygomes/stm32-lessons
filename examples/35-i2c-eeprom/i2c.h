#ifndef I2C_H
#define I2C_H

#include "bits.h"

#define SCL      PBout(6)
#define SDA      PBout(7)
#define SDA_IN   PBin(7)

#define ACK   0
#define NACK  1

void I2C_Pins_Init(void);
void I2C_Begin(void);
void I2C_End(void);
int I2C_WriteByte(uint8_t byte);
uint8_t I2C_ReadByte(int answer);

#endif
