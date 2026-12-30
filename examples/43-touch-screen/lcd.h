#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LCD_WIDTH   320
#define LCD_HEIGHT  480

uint32_t LCD_ReadName(void);
void LCD_Init(void);
void LCD_Window(int x, int y, int width, int height);
void LCD_Color(uint16_t color);

#endif
