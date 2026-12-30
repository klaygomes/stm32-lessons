#ifndef MOTION_H
#define MOTION_H

typedef struct {
    float x, y, z;
} three;

typedef struct {
    three pull;
    three turn;
    float degrees;
} motion;

int Motion_Init(void);
void Motion_Read(motion *m);

#endif
