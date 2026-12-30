#ifndef ANGLES_H
#define ANGLES_H

#include "motion.h"

typedef struct {
    float pitch, roll, yaw;
} angles;

void Angles_Update(angles *a, const motion *m, float seconds);

#endif
