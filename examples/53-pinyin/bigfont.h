#ifndef BIGFONT_H
#define BIGFONT_H

#include <stdint.h>

#define DOTS_SIZE 32

int BigFont_is_there(void);
int BigFont_Find(uint32_t letter, uint8_t dots[DOTS_SIZE]);

#endif
