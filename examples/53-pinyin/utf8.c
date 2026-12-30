#include "utf8.h"

// start snippet next
uint32_t next_letter(const char **text)
{
    const uint8_t *bytes = (const uint8_t *)*text;
    uint8_t first = *bytes++;
    uint32_t letter;
    int more;

    if (first < 0x80) {
        letter = first;
        more = 0;
    } else if (first >= 0xF0) {
        letter = first & 0x07;
        more = 3;
    } else if (first >= 0xE0) {
        letter = first & 0x0F;
        more = 2;
    } else {
        letter = first & 0x1F;
        more = 1;
    }

    while (more-- > 0 && (*bytes & 0xC0) == 0x80) {
        letter = letter << 6 | (*bytes++ & 0x3F);
    }
    *text = (const char *)bytes;
    return letter;
}
// end snippet next
