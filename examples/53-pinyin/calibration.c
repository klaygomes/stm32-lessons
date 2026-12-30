#include "calibration.h"

// start snippet make
int calibration_make(calibration *c, const point glass[3], const point screen[3])
{
    float ax = glass[1].x - glass[0].x, ay = glass[1].y - glass[0].y;
    float bx = glass[2].x - glass[0].x, by = glass[2].y - glass[0].y;
    float area = ax * by - bx * ay;

    if (area > -100000 && area < 100000) {
        return 0;
    }

    float ux = screen[1].x - screen[0].x, uy = screen[1].y - screen[0].y;
    float vx = screen[2].x - screen[0].x, vy = screen[2].y - screen[0].y;

    c->x_from_x = (ux * by - vx * ay) / area;
    c->x_from_y = (vx * ax - ux * bx) / area;
    c->y_from_x = (uy * by - vy * ay) / area;
    c->y_from_y = (vy * ax - uy * bx) / area;
    c->x_shift  = screen[0].x - c->x_from_x * glass[0].x - c->x_from_y * glass[0].y;
    c->y_shift  = screen[0].y - c->y_from_x * glass[0].x - c->y_from_y * glass[0].y;
    return 1;
}
// end snippet make

// start snippet use
point calibration_use(const calibration *c, point glass)
{
    point screen = {
        .x = c->x_from_x * glass.x + c->x_from_y * glass.y + c->x_shift,
        .y = c->y_from_x * glass.x + c->y_from_y * glass.y + c->y_shift,
    };
    return screen;
}
// end snippet use
