#include <stdio.h>

#include "delay.h"
#include "draw.h"
#include "lcd.h"
#include "led.h"
#include "picture.h"
#include "usart.h"

// start snippet poster
static void poster(void)
{
    draw_box(0, 0, LCD_WIDTH, LCD_HEIGHT, WHITE);
    draw_box(0, 0, LCD_WIDTH, 80, PURPLE);
    draw_text(16, 20, "Hello, LCD!", 4, YELLOW, PURPLE);

    draw_text(16, 100, "small", 1, BLACK, WHITE);
    draw_text(16, 116, "bigger", 2, BLACK, WHITE);
    draw_text(16, 140, "BIG", 5, GREEN, WHITE);

    for (int radius = 5; radius <= 45; radius += 5) {
        draw_circle(250, 145, radius, PURPLE);
    }
    draw_line(0, 200, LCD_WIDTH - 1, 230, GREEN);
    draw_line(0, 230, LCD_WIDTH - 1, 200, GREEN);

    draw_picture((LCD_WIDTH - PICTURE_WIDTH) / 2, 270,
                 PICTURE_WIDTH, PICTURE_HEIGHT, picture);
    draw_text(52, 410, "I'm on television!", 2, BLACK, WHITE);
}
// end snippet poster

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    LCD_Init();
    printf("The screen says that it's a %04lX.\r\n", LCD_ReadName());

    poster();

    while (1) {
        LED0 = !LED0;
        delay_ms(200);
    }
}
// end snippet main
