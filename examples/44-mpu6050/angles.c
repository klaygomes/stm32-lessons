#include <math.h>

#include "angles.h"

#define DEGREES     57.29578f
#define TRUST_TURN  0.98f

// start snippet update
static float mix(float from_turn, float from_pull)
{
    float difference = remainderf(from_pull - from_turn, 360);
    return remainderf(from_turn + (1 - TRUST_TURN) * difference, 360);
}

void Angles_Update(angles *a, const motion *m, float seconds)
{
    float pitch = atan2f(-m->pull.x, sqrtf(m->pull.y * m->pull.y + m->pull.z * m->pull.z)) * DEGREES;
    float roll  = atan2f(m->pull.y, m->pull.z) * DEGREES;

    a->pitch = mix(a->pitch + m->turn.y * seconds, pitch);
    a->roll  = mix(a->roll  + m->turn.x * seconds, roll);
    a->yaw  += m->turn.z * seconds;
}
// end snippet update
