#include <string.h>

#include "fatfs/ff.h"
#include "fatfs/diskio.h"

#include "card.h"
#include "storage.h"

// start snippet names
#define CARD   0
#define FLASH  1

#define SMALL           512
#define PER_BIG         (SECTOR_SIZE / SMALL)
#define FLASH_SECTORS   (12 * 1024 * 2)
#define NO_SECTOR        0xFFFFFFFF
// end snippet names

// start snippet start
static DSTATUS status[2] = {STA_NOINIT, STA_NOINIT};

DSTATUS disk_initialize(BYTE drive)
{
    if (drive == FLASH) {
        Storage_Init();
        status[FLASH] = 0;
    } else {
        status[CARD] = Card_Init() == NO_CARD ? STA_NOINIT : 0;
    }
    return status[drive];
}

DSTATUS disk_status(BYTE drive)
{
    return status[drive];
}
// end snippet start

// start snippet flash
static uint8_t sector_buffer[SECTOR_SIZE];
static uint32_t buffer_start = NO_SECTOR;
static int is_changed;

static void write_buffer_back(void)
{
    if (is_changed) {
        Storage_Erase(buffer_start);
        Storage_Write(buffer_start, sector_buffer, SECTOR_SIZE);
        is_changed = 0;
    }
}

static void write_flash(uint32_t sector, const uint8_t *data)
{
    uint32_t start = sector / PER_BIG * SECTOR_SIZE;
    uint8_t *place = sector_buffer + sector % PER_BIG * SMALL;

    if (start != buffer_start) {
        write_buffer_back();
        Storage_Read(start, sector_buffer, SECTOR_SIZE);
        buffer_start = start;
    }
    if (memcmp(place, data, SMALL) != 0) {
        memcpy(place, data, SMALL);
        is_changed = 1;
    }
}
// end snippet flash

// start snippet read
DRESULT disk_read(BYTE drive, BYTE *data, LBA_t sector, UINT count)
{
    if (drive == FLASH) {
        write_buffer_back();
        Storage_Read(sector * SMALL, data, count * SMALL);
        return RES_OK;
    }
    while (count--) {
        if (!Card_Read(sector++, data)) {
            return RES_ERROR;
        }
        data += SMALL;
    }
    return RES_OK;
}
// end snippet read

// start snippet write
DRESULT disk_write(BYTE drive, const BYTE *data, LBA_t sector, UINT count)
{
    while (count--) {
        if (drive == FLASH) {
            write_flash(sector, data);
        } else if (!Card_Write(sector, data)) {
            return RES_ERROR;
        }
        sector++;
        data += SMALL;
    }
    return RES_OK;
}
// end snippet write

// start snippet questions
DRESULT disk_ioctl(BYTE drive, BYTE question, void *answer)
{
    switch (question) {
    case CTRL_SYNC:
        if (drive == FLASH) {
            write_buffer_back();
        }
        return RES_OK;
    case GET_SECTOR_COUNT:
        *(LBA_t *)answer = drive == FLASH ? FLASH_SECTORS : Card_SectorCount();
        return RES_OK;
    case GET_BLOCK_SIZE:
        *(DWORD *)answer = drive == FLASH ? PER_BIG : 1;
        return RES_OK;
    }
    return RES_PARERR;
}
// end snippet questions
