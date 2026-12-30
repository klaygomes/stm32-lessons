#include "led.h"

static void delay(volatile unsigned int count)
{
    while (count--) {
    }
}

// start snippet clock
static void run_from_crystal(uint32_t input, uint32_t times)
{
    RCC_DeInit();

    RCC_HSEConfig(RCC_HSE_ON);
    if (RCC_WaitForHSEStartUp() != SUCCESS) {
        return;
    }

    RCC_HCLKConfig(RCC_SYSCLK_Div1);
    RCC_PCLK1Config(RCC_HCLK_Div2);
    RCC_PCLK2Config(RCC_HCLK_Div1);

    RCC_PLLConfig(input, times);
    RCC_PLLCmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET) {
    }

    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    while (RCC_GetSYSCLKSource() != 0x08) {
    }

    SystemCoreClockUpdate();
}
// end snippet clock

int main(void)
{
    // start snippet main
    run_from_crystal(RCC_PLLSource_HSE_Div2, RCC_PLLMul_9);
    LED_Init();
    // end snippet main

    while (1) {
        GPIO_ResetBits(LED0_PORT, LED0_PIN);
        delay(3000000);
        GPIO_SetBits(LED0_PORT, LED0_PIN);
        delay(3000000);
    }
}
