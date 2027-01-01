#include <stdint.h>

#include "sound.h"
#include "tune.h"

// start snippet notes
#define SAMPLES_PER_SECOND  16000
#define BEAT                (SAMPLES_PER_SECOND * 2 / 5)

typedef struct {
    uint16_t pitch;
    uint8_t beats;
} note;

static const note song[] = {
    {262, 1}, {262, 1}, {392, 1}, {392, 1}, {440, 1}, {440, 1}, {392, 2},
    {349, 1}, {349, 1}, {330, 1}, {330, 1}, {294, 1}, {294, 1}, {262, 2},
};
// end snippet notes

// start snippet header
static const uint8_t header[44] = {
    'R', 'I', 'F', 'F', 0xFF, 0xFF, 0xFF, 0x7F, 'W', 'A', 'V', 'E',
    'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 1, 0,
    SAMPLES_PER_SECOND & 0xFF, SAMPLES_PER_SECOND >> 8, 0, 0,
    SAMPLES_PER_SECOND & 0xFF, SAMPLES_PER_SECOND >> 8, 0, 0,
    1, 0, 8, 0, 'd', 'a', 't', 'a', 0xDB, 0xFF, 0xFF, 0x7F,
};
// end snippet header

// start snippet play
static uint8_t chunk[SOUND_CHUNK];
static int chunk_size;

static void send(uint8_t byte)
{
    chunk[chunk_size++] = byte;
    if (chunk_size == SOUND_CHUNK) {
        while (!Sound_wants_data()) {
        }
        Sound_Send(chunk, SOUND_CHUNK);
        chunk_size = 0;
    }
}

void play_tune(void)
{
    chunk_size = 0;
    for (unsigned i = 0; i < sizeof(header); i++) {
        send(header[i]);
    }

    for (unsigned i = 0; i < sizeof(song) / sizeof(song[0]); i++) {
        int length = song[i].beats * BEAT;
        uint32_t wave = 0;

        for (int sample = 0; sample < length; sample++) {
            int loudness = 100 * (length - sample) / length;
            wave += song[i].pitch * 256 * 256 / SAMPLES_PER_SECOND;
            int place = (wave >> 8) & 0xFF;
            int triangle = place < 128 ? place - 64 : 192 - place;
            send(128 + triangle * loudness / 64);
        }
    }
    Sound_Finish();
}
// end snippet play
