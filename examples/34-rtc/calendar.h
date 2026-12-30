#ifndef CALENDAR_H
#define CALENDAR_H

#include <stdint.h>

typedef struct {
    int year, month, day;
    int hour, minute, second;
    int weekday;
} moment;

uint32_t to_seconds(moment m);
moment from_seconds(uint32_t seconds);

#endif
