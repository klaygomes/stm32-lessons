#include <stdint.h>

#include "wav.h"

// start snippet header
typedef struct __attribute__((packed)) {
    char riff[4];
    uint32_t rest;
    char wave[4];

    char format[4];
    uint32_t format_size;
    uint16_t kind;
    uint16_t channels;
    uint32_t samples_per_second;
    uint32_t bytes_per_second;
    uint16_t bytes_per_sample;
    uint16_t bits_per_sample;

    char data[4];
    uint32_t data_size;
} wav_header;
// end snippet header

// start snippet write
void Wav_WriteHeader(FIL *file, uint32_t samples_per_second, uint32_t size)
{
    const wav_header header = {
        .riff = {'R', 'I', 'F', 'F'},
        .rest = size + sizeof(header) - 8,
        .wave = {'W', 'A', 'V', 'E'},

        .format             = {'f', 'm', 't', ' '},
        .format_size        = 16,
        .kind               = 1,
        .channels           = 1,
        .samples_per_second = samples_per_second,
        .bytes_per_second   = samples_per_second * 2,
        .bytes_per_sample   = 2,
        .bits_per_sample    = 16,

        .data      = {'d', 'a', 't', 'a'},
        .data_size = size,
    };
    UINT written;

    f_lseek(file, 0);
    f_write(file, &header, sizeof(header), &written);
}
// end snippet write
