#include <stdio.h>

#include "fatfs/ff.h"

#include "draw.h"
#include "key.h"
#include "lcd.h"
#include "led.h"
#include "picture.h"
#include "usart.h"

#define PAUSE_LOOPS 500

// start snippet find
static const char *folder = "card:/pictures";

static int find_picture(int number, char *path, int size)
{
    DIR open_folder;
    FILINFO info;
    int count = 0;

    if (f_opendir(&open_folder, folder) != FR_OK) {
        return 0;
    }
    while (f_readdir(&open_folder, &info) == FR_OK && info.fname[0]) {
        if (!Picture_is_one(info.fname)) {
            continue;
        }
        if (count == number) {
            snprintf(path, size, "%s/%s", folder, info.fname);
        }
        count++;
    }
    f_closedir(&open_folder);
    return count;
}
// end snippet find

// start snippet main
int main(void)
{
    static FATFS card, flash;
    static char path[300];
    int number = 0;
    int is_paused = 0;
    int waited = PAUSE_LOOPS;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    LCD_Init();

    if (f_mount(&card, "card:", 1) != FR_OK) {
        f_mount(&flash, "flash:", 1);
        folder = "flash:/pictures";
    }

    int count = find_picture(-1, path, sizeof(path));
    printf("There are %d pictures in %s.\r\n", count, folder);
    while (count == 0) {
    }

    while (1) {
        if (waited >= PAUSE_LOOPS) {
            find_picture(number, path, sizeof(path));
            printf("%s: %s\r\n", path, Picture_Show(path) ? "here it is" : "I can't read this one");
            waited = 0;
        }

        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED:
            number = (number + 1) % count;
            waited = PAUSE_LOOPS;
            break;
        case KEY1_PRESSED:
            number = (number + count - 1) % count;
            waited = PAUSE_LOOPS;
            break;
        case KEY0_PRESSED:
            is_paused = !is_paused;
            LED1 = !is_paused;
            break;
        }

        if (!is_paused && ++waited >= PAUSE_LOOPS) {
            number = (number + 1) % count;
        }
    }
}
// end snippet main
