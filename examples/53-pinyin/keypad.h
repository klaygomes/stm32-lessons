#ifndef KEYPAD_H
#define KEYPAD_H

#include "calibration.h"

#define KEYPAD_TOP  225
#define KEY_WIDTH   106
#define KEY_HEIGHT  80

void Keypad_Draw(void);
void Keypad_DrawKey(int key, int is_pressed);
int Keypad_KeyAt(point place);

#endif
