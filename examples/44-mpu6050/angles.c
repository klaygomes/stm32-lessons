#include <math.h>

#include "angles.h"

#define DEGREES     57.29578f
#define TRUST_TURN  0.98f

// start snippet update
void Angles_Update(angles *a, const motion *m, float seconds)
{
    float pitch = atan2f(-m->pull.x, sqrtf(m->pull.y * m->pull.y + m->pull.z * m->pull.z)) * DEGREES;
    float roll  = atan2f(m->pull.y, m->pull.z) * DEGREES;

    a->pitch = TRUST_TURN * (a->pitch + m->turn.y * seconds) + (1 - TRUST_TURN) * pitch;
    a->roll  = TRUST_TURN * (a->roll  + m->turn.x * seconds) + (1 - TRUST_TURN) * roll;
    a->yaw  += m->turn.z * seconds;
}
// end snippet update
