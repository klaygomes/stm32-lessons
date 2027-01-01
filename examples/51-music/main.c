#include <stdio.h>
#include <strings.h>
#include <string.h>

#include "fatfs/ff.h"

#include "delay.h"
#include "key.h"
#include "led.h"
#include "sound.h"
#include "tune.h"
#include "usart.h"

static const char *folder = "card:/music";
static int volume = 60;

// start snippet find
static int is_song(const char *name)
{
    static const char *const endings[] = {".mp3", ".wav", ".aac", ".m4a", ".ogg", ".wma"};
    const char *dot = strrchr(name, '.');

    for (unsigned i = 0; dot && name[0] != '.' && i < sizeof(endings) / sizeof(endings[0]); i++) {
        if (strcasecmp(dot, endings[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static int find_song(int number, char *path, int size)
{
    DIR open_folder;
    FILINFO info;
    int count = 0;

    if (f_opendir(&open_folder, folder) != FR_OK) {
        return 0;
    }
    while (f_readdir(&open_folder, &info) == FR_OK && info.fname[0]) {
        if (is_song(info.fname) && count++ == number) {
            snprintf(path, size, "%s/%s", folder, info.fname);
        }
    }
    f_closedir(&open_folder);
    return count;
}
// end snippet find

// start snippet volume
static void change_volume(int by)
{
    volume += by;
    if (volume > 100) {
        volume = 100;
    }
    if (volume < 0) {
        volume = 0;
    }
    Sound_SetVolume(volume);
    printf("Volume %d\r\n", volume);
}
// end snippet volume

// start snippet key
static int new_key(void)
{
    static int last;
    int now = KEY_UP ? KEY_UP_PRESSED : !KEY0 ? KEY0_PRESSED
            : !KEY1 ? KEY1_PRESSED : !KEY2 ? KEY2_PRESSED : NO_KEY;

    if (now == last) {
        return NO_KEY;
    }
    delay_ms(5);
    last = now;
    return now;
}
// end snippet key

// start snippet play
static int play(const char *path)
{
    static uint8_t bytes[4096];
    int go = 1;
    int shown = -1;
    FIL song;
    UINT size;

    if (f_open(&song, path, FA_READ) != FR_OK) {
        return go;
    }
    printf("%s\r\n", path);

    while (f_read(&song, bytes, sizeof(bytes), &size) == FR_OK && size > 0) {
        for (UINT at = 0; at < size; at += SOUND_CHUNK) {
            while (!Sound_wants_data()) {
                switch (new_key()) {
                case KEY_UP_PRESSED: change_volume(5);  break;
                case KEY1_PRESSED:   change_volume(-5); break;
                case KEY0_PRESSED:   go = 1; goto finished;
                case KEY2_PRESSED:   go = -1; goto finished;
                }
            }
            Sound_Send(bytes + at, size - at < SOUND_CHUNK ? size - at : SOUND_CHUNK);
        }
        int seconds = Sound_Seconds();
        if (seconds != shown) {
            shown = seconds;
            LED0 = !LED0;
            printf("%s %d:%02d\r\n", Sound_Kind(), seconds / 60, seconds % 60);
        }
    }

finished:
    f_close(&song);
    Sound_Finish();
    Sound_SetVolume(volume);
    return go;
}
// end snippet play

// start snippet main
int main(void)
{
    static FATFS card, flash;
    static char path[300];
    int number = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);

    while (!Sound_Init()) {
        printf("The music chip doesn't answer.\r\n");
        delay_ms(500);
    }
    Sound_SetVolume(volume);
    Sound_Beep(1);
    delay_ms(300);
    Sound_Beep(0);
    Sound_Restart();
    play_tune();

    if (f_mount(&card, "card:", 1) != FR_OK) {
        f_mount(&flash, "flash:", 1);
        folder = "flash:/music";
    }
    int count = find_song(-1, path, sizeof(path));
    printf("There are %d songs in %s.\r\n", count, folder);

    while (count > 0) {
        find_song(number, path, sizeof(path));
        number = (number + play(path) + count) % count;
    }
    while (1) {
    }
}
// end snippet main
