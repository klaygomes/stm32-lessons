#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>

#define SECTOR_SIZE  4096

void Storage_Init(void);
uint32_t Storage_Name(void);
void Storage_Read(uint32_t address, void *data, int length);
void Storage_Erase(uint32_t address);
void Storage_Write(uint32_t address, const void *data, int length);

#endif
