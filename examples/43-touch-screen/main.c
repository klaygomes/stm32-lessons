#include <stdint.h>

#include "calibration.h"
#include "delay.h"
#include "draw.h"
#include "eeprom.h"
#include "i2c.h"
#include "key.h"
#include "lcd.h"
#include "touch.h"

// start snippet names
#define NOTE_PLACE  64
#define MARKER        0x43414C31
#define COLOR_SIZE  40
#define BRUSH_SIZE  3

typedef struct {
    uint32_t marker;
    calibration values;
} saved_calibration;

static const uint16_t colors[] = {BLACK, PURPLE, RED, ORANGE, YELLOW, GREEN, BLUE, WHITE};
#define COLOR_COUNT ((int)(sizeof(colors) / sizeof(colors[0])))
// end snippet names

// start snippet cross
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
// end snippet cross

// start snippet calibrate
static calibration calibrate(void)
{
    static const point crosses[3] = {
        {30, 30}, {LCD_WIDTH - 30, 60}, {60, LCD_HEIGHT - 30},
    };
    saved_calibration saved = {.marker = MARKER};
    point glass[3];

    do {
        draw_box(0, 0, LCD_WIDTH, LCD_HEIGHT, WHITE);
        draw_text(40, 220, "Touch the crosses", 2, BLACK, WHITE);
        for (int i = 0; i < 3; i++) {
            glass[i] = ask_for_cross(crosses[i]);
        }
    } while (!calibration_make(&saved.values, glass, crosses));

    EEPROM_Write(NOTE_PLACE, &saved, sizeof(saved));
    return saved.values;
}
// end snippet calibrate

// start snippet paper
static void new_paper(void)
{
    draw_box(0, COLOR_SIZE, LCD_WIDTH, LCD_HEIGHT - COLOR_SIZE, WHITE);
    for (int i = 0; i < COLOR_COUNT; i++) {
        draw_box(i * COLOR_SIZE, 0, COLOR_SIZE, COLOR_SIZE, colors[i]);
    }
    draw_text((COLOR_COUNT - 1) * COLOR_SIZE + 5, 16, "clear", 1, BLACK, WHITE);
}
// end snippet paper

// start snippet brush
static void brush(point from, point to, uint16_t color)
{
    for (int i = 0; i < BRUSH_SIZE * BRUSH_SIZE; i++) {
        int right = i % BRUSH_SIZE;
        int down  = i / BRUSH_SIZE;
        draw_line(from.x + right, from.y + down, to.x + right, to.y + down, color);
    }
}
// end snippet brush

// start snippet main
int main(void)
{
    saved_calibration saved;
    point glass, last;
    int is_drawing = 0;
    uint16_t color = BLACK;

    KEY_Init();
    LCD_Init();
    Touch_Init();
    I2C_Pins_Init();

    EEPROM_Read(NOTE_PLACE, &saved, sizeof(saved));
    if (saved.marker != MARKER) {
        saved.values = calibrate();
    }
    new_paper();

    while (1) {
        if (KEY_Scan(0) == KEY_UP_PRESSED) {
            saved.values = calibrate();
            new_paper();
        }
        if (!Touch_Read(&glass)) {
            is_drawing = Touch_is_pressed() && is_drawing;
            continue;
        }

        point now = calibration_use(&saved.values, glass);
        if (now.y < COLOR_SIZE) {
            int chosen = now.x / COLOR_SIZE;
            if (chosen == COLOR_COUNT - 1) {
                new_paper();
            } else if (chosen >= 0 && chosen < COLOR_COUNT) {
                color = colors[chosen];
            }
            is_drawing = 0;
        } else {
            brush(is_drawing ? last : now, now, color);
            last = now;
            is_drawing = 1;
        }
    }
}
// end snippet main
