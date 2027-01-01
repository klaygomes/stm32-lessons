#ifndef MOTION_H
#define MOTION_H

typedef struct {
    float x, y, z;
} three;

typedef struct {
    three accel;
    three gyro;
    float degrees;
} motion;

int Motion_Init(void);
void Motion_Read(motion *m);

#endif
