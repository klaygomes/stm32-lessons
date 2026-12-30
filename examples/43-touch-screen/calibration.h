#ifndef CALIBRATION_H
#define CALIBRATION_H

typedef struct {
    int x, y;
} point;

typedef struct {
    float x_from_x, x_from_y, x_shift;
    float y_from_x, y_from_y, y_shift;
} calibration;

int calibration_make(calibration *c, const point glass[3], const point screen[3]);
point calibration_use(const calibration *c, point glass);

#endif
