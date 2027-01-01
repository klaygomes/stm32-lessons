#ifndef SOUND_H
#define SOUND_H

#include <stdint.h>

#define SOUND_CHUNK 32

int Sound_Init(void);
void Sound_Restart(void);
void Sound_SetVolume(int percent);
void Sound_Beep(int is_on);
int Sound_wants_data(void);
void Sound_Send(const uint8_t *bytes, int count);
void Sound_Finish(void);
int Sound_Seconds(void);
const char *Sound_Kind(void);

#endif
