#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>

#define EEPROM_SIZE  256

int EEPROM_is_there(void);
void EEPROM_Write(uint8_t address, const void *data, int length);
void EEPROM_Read(uint8_t address, void *data, int length);

#endif
