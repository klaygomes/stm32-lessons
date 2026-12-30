#ifndef CARD_H
#define CARD_H

#include <stdint.h>

#define CARD_SECTOR 512

typedef enum { NO_CARD, SMALL_CARD, BIG_CARD } card_kind;

card_kind Card_Init(void);
uint32_t Card_SectorCount(void);
int Card_Read(uint32_t sector, void *data);
int Card_Write(uint32_t sector, const void *data);

#endif
