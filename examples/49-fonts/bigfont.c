#include "bigfont.h"
#include "storage.h"

// start snippet index
#define INDEX   0xC00000
#define FILLED  0x55

typedef struct __attribute__((packed)) {
    uint8_t mark;
    uint32_t dictionary, dictionary_size;
    uint32_t small_letters, small_size;
    uint32_t big_letters, big_size;
} font_index;

static font_index fonts;

int BigFont_is_there(void)
{
    Storage_Read(INDEX, &fonts, sizeof(fonts));
    return fonts.mark == FILLED;
}
// end snippet index

// start snippet dictionary
static uint16_t look_up(uint16_t letter)
{
    uint16_t entry[2];
    int first = 0;
    int last = fonts.dictionary_size / 8 - 1;

    while (first <= last) {
        int middle = (first + last) / 2;
        Storage_Read(fonts.dictionary + middle * 4, entry, 4);

        if (entry[0] == letter) {
            return entry[1];
        }
        if (entry[0] < letter) {
            first = middle + 1;
        } else {
            last = middle - 1;
        }
    }
    return 0;
}
// end snippet dictionary

// start snippet find
int BigFont_Find(uint32_t letter, uint8_t dots[DOTS_SIZE])
{
    if (letter == ' ') {
        letter = 0x3000;
    } else if (letter > ' ' && letter <= '~') {
        letter += 0xFEE0;
    }

    uint16_t number = letter <= 0xFFFF ? look_up(letter) : 0;
    if (number == 0) {
        return 0;
    }

    int row    = (number >> 8) - 0x81;
    int column = (number & 0xFF) - ((number & 0xFF) < 0x7F ? 0x40 : 0x41);
    Storage_Read(fonts.big_letters + (row * 190 + column) * DOTS_SIZE, dots, DOTS_SIZE);
    return 1;
}
// end snippet find
