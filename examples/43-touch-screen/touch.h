#ifndef TOUCH_H
#define TOUCH_H

#include "calibration.h"

void Touch_Init(void);
int Touch_is_pressed(void);
int Touch_Read(point *glass);

#endif
