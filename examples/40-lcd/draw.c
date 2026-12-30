#include <stdlib.h>

#include "draw.h"
#include "font.h"
#include "lcd.h"

// start snippet box
void draw_box(int x, int y, int width, int height, uint16_t color)
{
    if (x < 0) {
        width += x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        y = 0;
    }
    if (x + width > LCD_WIDTH) {
        width = LCD_WIDTH - x;
    }
    if (y + height > LCD_HEIGHT) {
        height = LCD_HEIGHT - y;
    }
    if (width <= 0 || height <= 0) {
        return;
    }

    LCD_Window(x, y, width, height);
    for (int i = 0; i < width * height; i++) {
        LCD_Color(color);
    }
}

void draw_dot(int x, int y, uint16_t color)
{
    draw_box(x, y, 1, 1, color);
}
// end snippet box

// start snippet line
void draw_line(int x, int y, int to_x, int to_y, uint16_t color)
{
    int wide  = abs(to_x - x);
    int high  = abs(to_y - y);
    int steps = wide > high ? wide : high;

    draw_dot(x, y, color);
    for (int i = 1; i <= steps; i++) {
        draw_dot(x + (to_x - x) * i / steps, y + (to_y - y) * i / steps, color);
    }
}
// end snippet line

// start snippet circle
void draw_circle(int x, int y, int radius, uint16_t color)
{
    int across = radius;

    for (int down = 0; down <= across; down++) {
        while (across * across + down * down > radius * radius + radius) {
            across--;
        }
        draw_dot(x + across, y + down, color);
        draw_dot(x - across, y + down, color);
        draw_dot(x + across, y - down, color);
        draw_dot(x - across, y - down, color);
        draw_dot(x + down, y + across, color);
        draw_dot(x - down, y + across, color);
        draw_dot(x + down, y - across, color);
        draw_dot(x - down, y - across, color);
    }
}
// end snippet circle

// start snippet text
static void draw_letter(int x, int y, char letter, int size, uint16_t color, uint16_t behind)
{
    if (letter < ' ' || letter > '~') {
        letter = '?';
    }

    for (int column = 0; column < 6; column++) {
        uint8_t dots = column < 5 ? font[letter - ' '][column] : 0;

        for (int row = 0; row < 8; row++) {
            draw_box(x + column * size, y + row * size, size, size,
                     (dots >> row) & 1 ? color : behind);
        }
    }
}

void draw_text(int x, int y, const char *text, int size, uint16_t color, uint16_t behind)
{
    while (*text) {
        draw_letter(x, y, *text++, size, color, behind);
        x += 6 * size;
    }
}
// end snippet text

// start snippet picture
void draw_picture(int x, int y, int width, int height, const uint16_t *picture)
{
    LCD_Window(x, y, width, height);
    for (int i = 0; i < width * height; i++) {
        LCD_Color(picture[i]);
    }
}
// end snippet picture
