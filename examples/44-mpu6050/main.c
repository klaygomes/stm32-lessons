#include <stdio.h>

#include "angles.h"
#include "delay.h"
#include "key.h"
#include "led.h"
#include "motion.h"
#include "stopwatch.h"
#include "usart.h"

// start snippet rest
#define SAMPLES 200

static three turn_at_rest(void)
{
    three sum = {0, 0, 0};
    motion m;

    for (int i = 0; i < SAMPLES; i++) {
        Motion_Read(&m);
        sum.x += m.turn.x / SAMPLES;
        sum.y += m.turn.y / SAMPLES;
        sum.z += m.turn.z / SAMPLES;
        delay_ms(5);
    }
    return sum;
}
// end snippet rest

// start snippet main
int main(void)
{
    motion m;
    angles a = {0, 0, 0};
    int rounds = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);

    while (!Motion_Init()) {
        printf("The motion sensor doesn't answer.\r\n");
        delay_ms(500);
    }
    LED0 = 0;
    three rest = turn_at_rest();
    LED0 = 1;
    Stopwatch_Init();

    while (1) {
        if (KEY_Scan(0) == KEY_UP_PRESSED) {
            a.yaw = 0;
        }

        Motion_Read(&m);
        m.turn.x -= rest.x;
        m.turn.y -= rest.y;
        m.turn.z -= rest.z;
        Angles_Update(&a, &m, Stopwatch_Lap());

        printf("%.1f %.1f %.1f\r\n", a.pitch, a.roll, a.yaw);
        if (++rounds == 100) {
            printf("%.1f C\r\n", m.degrees);
            rounds = 0;
        }
    }
}
// end snippet main
