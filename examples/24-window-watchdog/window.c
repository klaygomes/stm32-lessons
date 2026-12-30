#include "window.h"
#include "usart.h"

#define FULL         0x7F
#define WINDOW_OPENS 0x5F

// start snippet start
void Window_Start(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG, ENABLE);
    WWDG_SetPrescaler(WWDG_Prescaler_8);
    WWDG_SetWindowValue(WINDOW_OPENS);
    WWDG_Enable(FULL);

    WWDG_ClearFlag();
    WWDG_EnableIT();

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = WWDG_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 0;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}
// end snippet start

// start snippet feed
void Window_Feed(void)
{
    WWDG_SetCounter(FULL);
}
// end snippet feed

// start snippet last_words
void WWDG_IRQHandler(void)
{
    WWDG_ClearFlag();
    send_text("Help! ");
}
// end snippet last_words
