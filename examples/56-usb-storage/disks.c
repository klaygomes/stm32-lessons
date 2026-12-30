#include <string.h>

#include "card.h"
#include "disks.h"
#include "storage.h"

#define FLASH_DISK     0
#define FLASH_SECTORS  (12 * 1024 * 2)
#define PER_SHEET      (SECTOR_SIZE / DISK_SECTOR)
#define NO_SHEET       0xFFFFFFFF

// start snippet init
static int has_card;

void Disks_Init(void)
{
    Storage_Init();
    has_card = Card_Init() != NO_CARD;
}

int Disks_Count(void)
{
    return has_card ? 2 : 1;
}

uint32_t Disk_Size(int disk)
{
    return disk == FLASH_DISK ? FLASH_SECTORS : Card_SectorCount();
}
// end snippet init

// start snippet sheet
static uint8_t sheet[SECTOR_SIZE];
static uint32_t sheet_start = NO_SHEET;
static int is_changed;

void Disks_Finish(void)
{
    if (is_changed) {
        Storage_Erase(sheet_start);
        Storage_Write(sheet_start, sheet, SECTOR_SIZE);
        is_changed = 0;
    }
}

static uint8_t *place_on_sheet(uint32_t sector)
{
    uint32_t start = sector / PER_SHEET * SECTOR_SIZE;

    if (start != sheet_start) {
        Disks_Finish();
        Storage_Read(start, sheet, SECTOR_SIZE);
        sheet_start = start;
    }
    return sheet + sector % PER_SHEET * DISK_SECTOR;
}
// end snippet sheet

// start snippet use
int Disk_Read(int disk, uint32_t sector, uint8_t *data)
{
    if (disk != FLASH_DISK) {
        return Card_Read(sector, data);
    }
    memcpy(data, place_on_sheet(sector), DISK_SECTOR);
    return 1;
}

int Disk_Write(int disk, uint32_t sector, const uint8_t *data)
{
    if (disk != FLASH_DISK) {
        return Card_Write(sector, data);
    }

    uint8_t *place = place_on_sheet(sector);
    if (memcmp(place, data, DISK_SECTOR) != 0) {
        memcpy(place, data, DISK_SECTOR);
        is_changed = 1;
    }
    return 1;
}
// end snippet use
