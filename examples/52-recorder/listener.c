#include "listener.h"
#include "sound.h"
#include "timer.h"

// start snippet room
#define SEATS 32

static uint8_t room[SEATS][SOUND_HEARD] __attribute__((aligned(4)));
static volatile uint32_t came, left;

void TIM4_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    if (came - left < SEATS && Sound_Heard(room[came % SEATS])) {
        came++;
    }
}
// end snippet room

// start snippet next
const uint8_t *Listener_Next(void)
{
    static int is_out;

    if (is_out) {
        left++;
        is_out = 0;
    }
    if (left == came) {
        return 0;
    }
    is_out = 1;
    return room[left % SEATS];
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
