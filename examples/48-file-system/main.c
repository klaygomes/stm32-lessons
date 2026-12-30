#include <stdio.h>

#include "fatfs/ff.h"

#include "key.h"
#include "led.h"
#include "usart.h"

// start snippet names
#define DIARY  "flash:/diary.txt"
#define COPY   "card:/diary.txt"

static FATFS flash, card;
// end snippet names

// start snippet list
static void list_files(const char *path)
{
    DIR folder;
    FILINFO info;

    if (f_opendir(&folder, path) != FR_OK) {
        printf("I can't look into %s\r\n", path);
        return;
    }
    while (f_readdir(&folder, &info) == FR_OK && info.fname[0]) {
        printf("%8lu  %s\r\n", (unsigned long)info.fsize, info.fname);
    }
    f_closedir(&folder);
}
// end snippet list

// start snippet append
static void write_diary(const char *text)
{
    FIL file;

    if (f_open(&file, DIARY, FA_OPEN_APPEND | FA_WRITE) != FR_OK) {
        printf("I can't open the diary.\r\n");
        return;
    }
    f_printf(&file, "%s\r\n", text);
    f_close(&file);
}
// end snippet append

// start snippet show
static void show_diary(void)
{
    char text[80];
    FIL file;

    if (f_open(&file, DIARY, FA_READ) != FR_OK) {
        printf("There's no diary yet. Type something!\r\n");
        return;
    }
    while (f_gets(text, sizeof(text), &file)) {
        printf("%s", text);
    }
    f_close(&file);
}
// end snippet show

// start snippet copy
static FRESULT copy_file(const char *from, const char *to)
{
    static uint8_t piece[512];
    FIL source, target;
    UINT size, written;

    FRESULT result = f_open(&source, from, FA_READ);
    if (result != FR_OK) {
        return result;
    }
    result = f_open(&target, to, FA_CREATE_ALWAYS | FA_WRITE);

    while (result == FR_OK) {
        result = f_read(&source, piece, sizeof(piece), &size);
        if (result != FR_OK || size == 0) {
            break;
        }
        result = f_write(&target, piece, size, &written);
        if (written < size) {
            result = FR_DENIED;
        }
    }

    f_close(&source);
    FRESULT closed = f_close(&target);
    return result != FR_OK ? result : closed;
}
// end snippet copy

// start snippet main
int main(void)
{
    static uint8_t work[4096];

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);

    if (f_mount(&flash, "flash:", 1) == FR_NO_FILESYSTEM) {
        printf("This disk is brand-new. I'm preparing it.\r\n");
        f_mkfs("flash:", 0, work, sizeof(work));
        f_mount(&flash, "flash:", 1);
    }
    list_files("flash:/");
    show_diary();

    while (1) {
        if (line_is_ready) {
            write_diary(line);
            LED0 = !LED0;
            line_is_ready = 0;
        }
        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED:
            show_diary();
            break;
        case KEY1_PRESSED:
            f_mount(&card, "card:", 0);
            if (copy_file(DIARY, COPY) == FR_OK) {
                printf("Copied. Take the card to your computer!\r\n");
            } else {
                printf("That didn't work. Is there a card?\r\n");
            }
            break;
        }
    }
}
// end snippet main
