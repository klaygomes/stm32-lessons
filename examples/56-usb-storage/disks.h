#ifndef DISKS_H
#define DISKS_H

#include <stdint.h>

#define DISK_SECTOR 512

void Disks_Init(void);
int Disks_Count(void);
uint32_t Disk_Size(int disk);
int Disk_Read(int disk, uint32_t sector, uint8_t *data);
int Disk_Write(int disk, uint32_t sector, const uint8_t *data);
void Disks_Finish(void);

#endif
