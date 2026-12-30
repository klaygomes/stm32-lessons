#ifndef DRAW_H
#define DRAW_H

#include <stdint.h>

// start snippet color
#define RGB(red, green, blue)  (((red) >> 3) << 11 | ((green) >> 2) << 5 | (blue) >> 3)

#define BLACK   RGB(0, 0, 0)
#define WHITE   RGB(255, 255, 255)
#define PURPLE  RGB(74, 14, 122)
#define YELLOW  RGB(250, 211, 11)
#define GREEN   RGB(40, 160, 90)
#define RED     RGB(220, 40, 40)
#define ORANGE  RGB(250, 140, 20)
#define BLUE    RGB(40, 90, 220)
// end snippet color

void draw_box(int x, int y, int width, int height, uint16_t color);
void draw_dot(int x, int y, uint16_t color);
void draw_line(int x, int y, int to_x, int to_y, uint16_t color);
void draw_circle(int x, int y, int radius, uint16_t color);
void draw_text(int x, int y, const char *text, int size, uint16_t color, uint16_t behind);

#endif
