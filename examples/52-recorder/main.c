#include <stdio.h>
#include <stdlib.h>

#include "fatfs/ff.h"

#include "delay.h"
#include "key.h"
#include "led.h"
#include "listener.h"
#include "sound.h"
#include "usart.h"
#include "wav.h"

// start snippet names
#define SAMPLES_PER_SECOND  8000
#define BYTES_PER_SECOND    (SAMPLES_PER_SECOND * 2)
#define MOST_TIMES          15

static const char *folder = "card:/recorder";
static char path[40];
static FIL file;
static uint32_t size;
static int is_recording, is_paused;
static int gain = 4;
// end snippet names

// start snippet start
static void start_recording(void)
{
    FILINFO info;
    int number = 1;

    do {
        snprintf(path, sizeof(path), "%s/REC%05d.wav", folder, number++);
    } while (f_stat(path, &info) == FR_OK);

    if (f_open(&file, path, FA_WRITE | FA_CREATE_NEW) != FR_OK) {
        printf("I can't write %s\r\n", path);
        path[0] = 0;
        return;
    }
    size = 0;
    Wav_WriteHeader(&file, SAMPLES_PER_SECOND, size);
    is_recording = 1;
    printf("Recording %s\r\n", path);
}
// end snippet start

// start snippet save
static int loudest_in(const uint8_t *bytes)
{
    const int16_t *samples = (const int16_t *)bytes;
    int loudest = 0;

    for (int i = 0; i < SOUND_HEARD / 2; i++) {
        if (abs(samples[i]) > loudest) {
            loudest = abs(samples[i]);
        }
    }
    return loudest;
}

static int save(const uint8_t *bytes)
{
    UINT written;
    uint32_t seconds = size / BYTES_PER_SECOND;

    if (f_write(&file, bytes, SOUND_HEARD, &written) != FR_OK || written < SOUND_HEARD) {
        return 0;
    }
    size += written;
    if (size / BYTES_PER_SECOND != seconds) {
        printf("%u s, loudest %d\r\n", (unsigned)(seconds + 1), loudest_in(bytes));
    }
    return 1;
}
// end snippet save

// start snippet stop
static void stop_recording(void)
{
    const uint8_t *bytes;

    is_recording = 0;
    while (!is_paused && (bytes = Listener_Next()) && save(bytes)) {
    }
    Wav_WriteHeader(&file, SAMPLES_PER_SECOND, size);
    f_close(&file);
    is_paused = 0;
    printf("Saved %s, %u seconds\r\n", path, (unsigned)(size / BYTES_PER_SECOND));
}
// end snippet stop

// start snippet listen
static void listen(void)
{
    Listener_Start(SAMPLES_PER_SECOND);
    Listener_SetGain(gain);
    printf("Ready\r\n");
}
// end snippet listen

// start snippet play
static void play_recording(void)
{
    static uint8_t bytes[1024];
    UINT count;

    if (!path[0] || f_open(&file, path, FA_READ) != FR_OK) {
        return;
    }
    printf("Playing %s\r\n", path);
    Listener_Stop();
    Sound_Restart();
    while (f_read(&file, bytes, sizeof(bytes), &count) == FR_OK && count > 0) {
        for (UINT at = 0; at < count; at += SOUND_CHUNK) {
            while (!Sound_wants_data()) {
            }
            Sound_Send(bytes + at, count - at < SOUND_CHUNK ? count - at : SOUND_CHUNK);
        }
    }
    f_close(&file);
    Sound_Finish();
    listen();
}
// end snippet play

// start snippet gain
static void change_gain(int by)
{
    gain += by;
    if (gain > MOST_TIMES) {
        gain = MOST_TIMES;
    }
    if (gain < 0) {
        gain = 0;
    }
    Listener_SetGain(gain);
    printf(gain ? "%d times louder\r\n" : "The chip decides\r\n", gain);
}
// end snippet gain

// start snippet main
int main(void)
{
    static FATFS card, flash;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);

    while (!Sound_Init()) {
        printf("The music chip doesn't answer.\r\n");
        delay_ms(500);
    }
    if (f_mount(&card, "card:", 1) != FR_OK) {
        f_mount(&flash, "flash:", 1);
        folder = "flash:/recorder";
    }
    f_mkdir(folder);

    Sound_SetVolume(60);
    listen();

    while (1) {
        switch (KEY_Scan(0)) {
        case KEY0_PRESSED:
            if (is_recording) {
                is_paused = !is_paused;
            } else {
                start_recording();
            }
            break;
        case KEY2_PRESSED:
            if (is_recording) {
                stop_recording();
            } else {
                play_recording();
            }
            break;
        case KEY_UP_PRESSED: change_gain(1);  break;
        case KEY1_PRESSED:   change_gain(-1); break;
        }
        LED0 = !(is_recording && !is_paused);
        LED1 = !is_paused;

        const uint8_t *bytes = Listener_Next();
        if (bytes && is_recording && !is_paused && !save(bytes)) {
            printf("The disk is full.\r\n");
            stop_recording();
        }
    }
}
// end snippet main
