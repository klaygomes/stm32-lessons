#include <stdio.h>

#include "calendar.h"
#include "led.h"
#include "rtc.h"
#include "usart.h"

// start snippet show
static void show_time(void)
{
    static const char *names[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    moment now = from_seconds(RTC_GetCounter());

    printf("%s %04d-%02d-%02d %02d:%02d:%02d\r\n", names[now.weekday],
           now.year, now.month, now.day, now.hour, now.minute, now.second);
}
// end snippet show

// start snippet read
static void read_time(void)
{
    moment m = {0};

    int found = sscanf(line, "%d-%d-%d %d:%d:%d",
                       &m.year, &m.month, &m.day, &m.hour, &m.minute, &m.second);
    if (found == 6 && m.year >= 1970 && m.year < 2106 && m.month >= 1 && m.month <= 12) {
        RTC_SetTime(to_seconds(m));
    } else {
        printf("Please type it like this: 2026-12-31 23:59:50\r\n");
    }
    line_is_ready = 0;
}
// end snippet read

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);

    rtc_start start = RTC_Start();
    switch (start) {
    case STILL_RUNNING: printf("I never stopped counting.\r\n");    break;
    case STARTED_NEW:   printf("What time is it? Tell me!\r\n");    break;
    case NO_CRYSTAL:    printf("The slow crystal doesn't start.\r\n"); break;
    }

    while (1) {
        if (second_has_passed) {
            second_has_passed = 0;
            LED0 = !LED0;
            show_time();
        }
        if (line_is_ready && start != NO_CRYSTAL) {
            read_time();
        }
    }
}
// end snippet main
