#include "listener.h"
#include "sound.h"
#include "timer.h"

// start snippet ring
#define SLOTS 32

static uint8_t ring[SLOTS][SOUND_HEARD] __attribute__((aligned(4)));
static volatile uint32_t filled, emptied;

void TIM4_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    if (filled - emptied < SLOTS && Sound_Heard(ring[filled % SLOTS])) {
        filled++;
    }
}
// end snippet ring

// start snippet next
const uint8_t *Listener_Next(void)
{
    static int in_use;

    if (in_use) {
        emptied++;
        in_use = 0;
    }
    if (emptied == filled) {
        return 0;
    }
    in_use = 1;
    return ring[emptied % SLOTS];
}
// end snippet next

// start snippet start
void Listener_Start(int samples_per_second)
{
    Sound_Listen(samples_per_second);
    TIM4_Init(7200, 100);
}

void Listener_Stop(void)
{
    TIM_Cmd(TIM4, DISABLE);
}

void Listener_SetGain(int times)
{
    TIM_Cmd(TIM4, DISABLE);
    Sound_SetGain(times);
    TIM_Cmd(TIM4, ENABLE);
}
// end snippet start
