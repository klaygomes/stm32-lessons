#include "calendar.h"

#define SECONDS_PER_DAY 86400

// start snippet leap
static int days_in_year(int year)
{
    int is_leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return is_leap ? 366 : 365;
}

static int days_in_month(int year, int month)
{
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && days_in_year(year) == 366) {
        return 29;
    }
    return days[month - 1];
}
// end snippet leap

// start snippet to
uint32_t to_seconds(moment m)
{
    uint32_t days = m.day - 1;

    for (int year = 1970; year < m.year; year++) {
        days += days_in_year(year);
    }
    for (int month = 1; month < m.month; month++) {
        days += days_in_month(m.year, month);
    }
    return days * SECONDS_PER_DAY + m.hour * 3600 + m.minute * 60 + m.second;
}
// end snippet to

// start snippet from
moment from_seconds(uint32_t seconds)
{
    int days = seconds / SECONDS_PER_DAY;
    int rest = seconds % SECONDS_PER_DAY;

    moment m = {.year = 1970, .month = 1};
    m.hour    = rest / 3600;
    m.minute  = rest / 60 % 60;
    m.second  = rest % 60;
    m.weekday = (days + 4) % 7;

    while (days >= days_in_year(m.year)) {
        days -= days_in_year(m.year);
        m.year++;
    }
    while (days >= days_in_month(m.year, m.month)) {
        days -= days_in_month(m.year, m.month);
        m.month++;
    }
    m.day = days + 1;
    return m;
}
// end snippet from
