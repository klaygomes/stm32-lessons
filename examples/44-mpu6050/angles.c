#include <math.h>

#include "angles.h"

#define DEGREES     57.29578f
#define TRUST_GYRO  0.98f

// start snippet update
static float mix(float from_gyro, float from_accel)
{
    float difference = remainderf(from_accel - from_gyro, 360);
    return remainderf(from_gyro + (1 - TRUST_GYRO) * difference, 360);
}

void Angles_Update(angles *a, const motion *m, float seconds)
{
    float pitch = atan2f(-m->accel.x, sqrtf(m->accel.y * m->accel.y + m->accel.z * m->accel.z)) * DEGREES;
    float roll  = atan2f(m->accel.y, m->accel.z) * DEGREES;

    a->pitch = mix(a->pitch + m->gyro.y * seconds, pitch);
    a->roll  = mix(a->roll  + m->gyro.x * seconds, roll);
    a->yaw  += m->gyro.z * seconds;
}
// end snippet update
