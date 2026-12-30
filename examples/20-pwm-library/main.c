#include "delay.h"
#include "pwm.h"

#define PERIOD_TICKS 500
#define STEPS        100

static void set_brightness(uint32_t step)
{
    TIM_SetCompare2(TIM3, step * step * PERIOD_TICKS / (STEPS * STEPS));
}

int main(void)
{
    TIM3_PWM_Init(72, PERIOD_TICKS);

    while (1) {
        for (uint32_t step = 0; step <= STEPS; step++) {
            set_brightness(step);
            delay_ms(15);
        }
        for (uint32_t step = STEPS; step > 0; step--) {
            set_brightness(step);
            delay_ms(15);
        }
    }
}
