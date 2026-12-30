#include "draw.h"
#include "keypad.h"

// start snippet names
static const char *const letters[9] = {
    "delete", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz",
};
// end snippet names

// start snippet draw
void Keypad_DrawKey(int key, int is_pressed)
{
    int x = (key - 1) % 3 * KEY_WIDTH + 1;
    int y = KEYPAD_TOP + (key - 1) / 3 * KEY_HEIGHT;
    uint16_t color = is_pressed ? YELLOW : PURPLE;
    uint16_t ink = is_pressed ? BLACK : WHITE;
    char digit[2] = {key == 1 ? '<' : '0' + key, 0};

    draw_box(x + 2, y + 2, KEY_WIDTH - 4, KEY_HEIGHT - 4, color);
    draw_text(x + 44, y + 12, digit, 3, ink, color);
    draw_text(x + 12, y + 50, letters[key - 1], 2, ink, color);
}

void Keypad_Draw(void)
{
    for (int key = 1; key <= 9; key++) {
        Keypad_DrawKey(key, 0);
    }
}
// end snippet draw

// start snippet where
int Keypad_KeyAt(point place)
{
    int column = place.x / KEY_WIDTH;
    int row    = (place.y - KEYPAD_TOP) / KEY_HEIGHT;

    if (place.y < KEYPAD_TOP || place.x < 0 || column > 2 || row > 2) {
        return 0;
    }
    return row * 3 + column + 1;
}
// end snippet where
