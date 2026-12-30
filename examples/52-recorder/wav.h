#ifndef WAV_H
#define WAV_H

#include "fatfs/ff.h"

void Wav_WriteHeader(FIL *file, uint32_t samples_per_second, uint32_t size);

#endif
