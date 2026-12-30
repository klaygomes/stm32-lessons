#ifndef SOUND_H
#define SOUND_H

#include <stdint.h>

#define SOUND_BITE 32
#define SOUND_HEARD 512

int Sound_Init(void);
void Sound_Restart(void);
void Sound_SetVolume(int percent);
void Sound_Beep(int is_on);
int Sound_is_hungry(void);
void Sound_Feed(const uint8_t *bytes, int count);
void Sound_Finish(void);
int Sound_Seconds(void);
const char *Sound_Kind(void);

void Sound_Listen(int samples_per_second);
void Sound_SetGain(int times);
int Sound_Heard(uint8_t *bytes);

#endif
