#include "delay.h"
#include "rtc.h"

#define MARKER 0xA0A0

volatile int second_has_passed;

// start snippet crystal
static int crystal_starts(void)
{
    RCC_LSEConfig(RCC_LSE_ON);
    for (int ms = 0; ms < 5000; ms++) {
        if (RCC_GetFlagStatus(RCC_FLAG_LSERDY) != RESET) {
            return 1;
        }
        delay_ms(1);
    }
    return 0;
}
// end snippet crystal

// start snippet start
rtc_start RTC_Start(void)
{
    rtc_start result = STILL_RUNNING;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);
    PWR_BackupAccessCmd(ENABLE);

    if (BKP_ReadBackupRegister(BKP_DR1) != MARKER) {
        BKP_DeInit();
        if (!crystal_starts()) {
            return NO_CRYSTAL;
        }
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
        RCC_RTCCLKCmd(ENABLE);
        RTC_WaitForSynchro();
        RTC_WaitForLastTask();
        RTC_SetPrescaler(32768 - 1);
        RTC_WaitForLastTask();
        BKP_WriteBackupRegister(BKP_DR1, MARKER);
        result = STARTED_NEW;
    }

    RTC_WaitForSynchro();
    RTC_WaitForLastTask();
    RTC_ITConfig(RTC_IT_SEC, ENABLE);
    RTC_WaitForLastTask();

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = RTC_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    return result;
}
// end snippet start

// start snippet set
void RTC_SetTime(uint32_t seconds)
{
    RTC_WaitForLastTask();
    RTC_SetCounter(seconds);
    RTC_WaitForLastTask();
}
// end snippet set

// start snippet interrupt
void RTC_IRQHandler(void)
{
    if (RTC_GetITStatus(RTC_IT_SEC) != RESET) {
        RTC_ClearITPendingBit(RTC_IT_SEC);
        second_has_passed = 1;
    }
}
// end snippet interrupt
