#include "settings.h"

// start snippet place
#define PAGE        0x0807F800
#define PLACES      1024
#define NEVER_USED  0xFFFF

static volatile const uint16_t *const places = (const uint16_t *)PAGE;
// end snippet place

// start snippet read
static int first_free_place(void)
{
    int place = 0;

    while (place < PLACES && places[place] != NEVER_USED) {
        place++;
    }
    return place;
}

uint16_t Settings_Read(uint16_t if_empty)
{
    int free = first_free_place();
    return free == 0 ? if_empty : places[free - 1];
}
// end snippet read

// start snippet write
void Settings_Write(uint16_t value)
{
    int free = first_free_place();

    FLASH_Unlock();
    if (free == PLACES) {
        FLASH_ErasePage(PAGE);
        free = 0;
    }
    FLASH_ProgramHalfWord((uint32_t)&places[free], value);
    FLASH_Lock();
}
// end snippet write
