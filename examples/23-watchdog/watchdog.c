#include "watchdog.h"

// start snippet start
void Watchdog_Start(uint32_t milliseconds)
{
    IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
    IWDG_SetPrescaler(IWDG_Prescaler_64);
    IWDG_SetReload(milliseconds * 40 / 64 - 1);
    IWDG_ReloadCounter();
    IWDG_Enable();
}
// end snippet start

// start snippet feed
void Watchdog_Feed(void)
{
    IWDG_ReloadCounter();
}
// end snippet feed
