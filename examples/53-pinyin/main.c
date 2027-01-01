#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bigfont.h"
#include "calibration.h"
#include "delay.h"
#include "draw.h"
#include "eeprom.h"
#include "i2c.h"
#include "key.h"
#include "keypad.h"
#include "lcd.h"
#include "led.h"
#include "pinyin.h"
#include "storage.h"
#include "touch.h"
#include "usart.h"
#include "utf8.h"

// start snippet names
#define MOST_DIGITS  6
#define MOST_FOUND   10

static char digits[MOST_DIGITS + 1];
static const syllable *found[MOST_FOUND];
static int count, chosen;
static char text[46];
// end snippet names

// start snippet layout
#define CHOICES_TOP  90
#define CELL         40
#define PER_ROW      (LCD_WIDTH / CELL)
#define ROWS         3
// end snippet layout

// start snippet letter
static void draw_letter(int x, int y, uint32_t letter, int size)
{
    uint8_t dots[DOTS_SIZE];

    if (!BigFont_Find(letter, dots)) {
        return;
    }
    LCD_Window(x, y, 16 * size, 16 * size);
    for (int row = 0; row < 16 * size; row++) {
        for (int column = 0; column < 16 * size; column++) {
            int bit = dots[2 * (column / size) + row / size / 8] >> (7 - row / size % 8) & 1;
            LCD_Color(bit ? BLACK : WHITE);
        }
    }
}
// end snippet letter

// start snippet show
static void show(void)
{
    const char *next = text;

    draw_box(0, 0, LCD_WIDTH, CHOICES_TOP + ROWS * CELL, WHITE);
    for (int i = 0; *next; i++) {
        draw_letter(10 + i * 20, 10, next_letter(&next), 1);
    }
    draw_line(10, 32, LCD_WIDTH - 10, 32, PURPLE);
    draw_text(10, 50, digits, 2, BLACK, WHITE);

    if (count > 0) {
        draw_text(110, 50, found[chosen]->sound, 2, PURPLE, WHITE);
        printf("%s = %s (%d of %d): %s\r\n", digits, found[chosen]->sound,
               chosen + 1, count, found[chosen]->characters);

        next = found[chosen]->characters;
        for (int i = 0; *next && i < PER_ROW * ROWS; i++) {
            draw_letter(i % PER_ROW * CELL + 4, CHOICES_TOP + i / PER_ROW * CELL + 4,
                        next_letter(&next), 2);
        }
    }
}
// end snippet show

// start snippet press
static void press(int key)
{
    int length = strlen(digits);

    if (key != 1 && length < MOST_DIGITS) {
        digits[length] = '0' + key;
        digits[length + 1] = 0;
        if (Pinyin_Find(digits, found, MOST_FOUND) == 0) {
            digits[length] = 0;
        }
    } else if (key == 1 && length > 0) {
        digits[length - 1] = 0;
    }
    count = Pinyin_Find(digits, found, MOST_FOUND);
    chosen = 0;
}
// end snippet press

// start snippet pick
static void pick(int number)
{
    if (count == 0) {
        return;
    }

    const char *from = found[chosen]->characters;
    while (*from && number-- > 0) {
        next_letter(&from);
    }
    const char *to = from;
    if (!*from) {
        return;
    }
    next_letter(&to);
    if (strlen(text) + (to - from) >= sizeof(text)) {
        return;
    }
    strncat(text, from, to - from);

    digits[0] = 0;
    count = 0;
    printf("%s\r\n", text);
}
// end snippet pick

// start snippet line
static void read_line(void)
{
    if (line[0] == '=') {
        pick(atoi(line + 1) - 1);
    } else {
        digits[0] = 0;
        count = 0;
        for (const char *key = line; *key; key++) {
            if (*key >= '2' && *key <= '9') {
                press(*key - '0');
            }
        }
    }
    line_is_ready = 0;
}
// end snippet line

// start snippet calibrate
#define NOTE_PLACE  64
#define MARKER        0x43414C31

typedef struct {
    uint32_t marker;
    calibration values;
} saved_calibration;

static point ask_for_cross(point cross)
{
    point glass;

    draw_line(cross.x - 10, cross.y, cross.x + 10, cross.y, RED);
    draw_line(cross.x, cross.y - 10, cross.x, cross.y + 10, RED);
    while (!Touch_Read(&glass)) {
    }
    draw_box(cross.x - 10, cross.y - 10, 21, 21, WHITE);
    while (Touch_is_pressed()) {
    }
    delay_ms(300);
    return glass;
}

static void calibrate(saved_calibration *saved)
{
    static const point crosses[3] = {
        {30, 30}, {LCD_WIDTH - 30, 60}, {60, LCD_HEIGHT - 30},
    };
    point glass[3];

    do {
        draw_box(0, 0, LCD_WIDTH, LCD_HEIGHT, WHITE);
        draw_text(40, 220, "Touch the crosses", 2, BLACK, WHITE);
        for (int i = 0; i < 3; i++) {
            glass[i] = ask_for_cross(crosses[i]);
        }
    } while (!calibration_make(&saved->values, glass, crosses));

    saved->marker = MARKER;
    EEPROM_Write(NOTE_PLACE, saved, sizeof(*saved));
}
// end snippet calibrate

// start snippet finger
static int read_finger(const saved_calibration *saved)
{
    static int is_down;
    point glass;

    if (is_down || saved->marker != MARKER || !Touch_Read(&glass)) {
        is_down = is_down && Touch_is_pressed();
        return 0;
    }
    is_down = 1;

    point place = calibration_use(&saved->values, glass);
    int key = Keypad_KeyAt(place);
    if (key > 0) {
        Keypad_DrawKey(key, 1);
        press(key);
        delay_ms(100);
        Keypad_DrawKey(key, 0);
    } else if (place.y >= CHOICES_TOP && place.y < CHOICES_TOP + ROWS * CELL) {
        pick((place.y - CHOICES_TOP) / CELL * PER_ROW + place.x / CELL);
    }
    return 1;
}
// end snippet finger

// start snippet main
int main(void)
{
    saved_calibration saved;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    Storage_Init();
    LCD_Init();
    Touch_Init();
    I2C_Pins_Init();

    if (!BigFont_is_there()) {
        printf("There are no letters in your flash chip.\r\n");
    }
    EEPROM_Read(NOTE_PLACE, &saved, sizeof(saved));
    if (saved.marker != MARKER) {
        printf("If you have a screen, press KEY2 to calibrate it.\r\n");
    }
    printf("Type the keys, like 64, and then =1 to pick the first one.\r\n");
    draw_box(0, 0, LCD_WIDTH, LCD_HEIGHT, WHITE);
    Keypad_Draw();
    show();

    while (1) {
        int is_new = 1;

        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED:
            chosen = count ? (chosen + 1) % count : 0;
            break;
        case KEY1_PRESSED:
            chosen = count ? (chosen + count - 1) % count : 0;
            break;
        case KEY0_PRESSED:
            digits[0] = 0;
            text[0] = 0;
            count = 0;
            break;
        case KEY2_PRESSED:
            calibrate(&saved);
            Keypad_Draw();
            break;
        default:
            is_new = read_finger(&saved);
            if (line_is_ready) {
                read_line();
                is_new = 1;
            }
        }
        if (is_new) {
            LED0 = !LED0;
            show();
        }
    }
}
// end snippet main
