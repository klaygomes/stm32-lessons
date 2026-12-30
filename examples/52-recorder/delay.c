#include "delay.h"

// start snippet us
void delay_us(uint32_t us)
{
    if (us == 0) {
        return;
    }

    SysTick->LOAD = us * (SystemCoreClock / 1000000) - 1;
    SysTick->VAL  = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)) {
    }

    SysTick->CTRL = 0;
}
// end snippet us

// start snippet ms
void delay_ms(uint32_t ms)
{
    while (ms--) {
        delay_us(1000);
    }
}
// end snippet ms
