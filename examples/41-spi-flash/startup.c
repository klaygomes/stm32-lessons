extern unsigned int _data_start, _data_end, _data_load;
extern unsigned int _bss_start, _bss_end, _stack_top;

int main(void);
void SystemInit(void);

void Reset_Handler(void)
{
    unsigned int *from = &_data_load;

    for (unsigned int *to = &_data_start; to < &_data_end; ) {
        *to++ = *from++;
    }
    for (unsigned int *to = &_bss_start; to < &_bss_end; ) {
        *to++ = 0;
    }

    SystemInit();
    main();
    while (1) {
    }
}

static void Default_Handler(void)
{
    while (1) {
    }
}

// start snippet weak
#define HANDLER(name) \
    void name(void) __attribute__((weak, alias("Default_Handler")))
// end snippet weak

HANDLER(NMI_Handler);
HANDLER(HardFault_Handler);
HANDLER(MemManage_Handler);
HANDLER(BusFault_Handler);
HANDLER(UsageFault_Handler);
HANDLER(SVC_Handler);
HANDLER(DebugMon_Handler);
HANDLER(PendSV_Handler);
HANDLER(SysTick_Handler);

HANDLER(WWDG_IRQHandler);
HANDLER(PVD_IRQHandler);
HANDLER(TAMPER_IRQHandler);
HANDLER(RTC_IRQHandler);
HANDLER(FLASH_IRQHandler);
HANDLER(RCC_IRQHandler);
HANDLER(EXTI0_IRQHandler);
HANDLER(EXTI1_IRQHandler);
HANDLER(EXTI2_IRQHandler);
HANDLER(EXTI3_IRQHandler);
HANDLER(EXTI4_IRQHandler);
HANDLER(DMA1_Channel1_IRQHandler);
HANDLER(DMA1_Channel2_IRQHandler);
HANDLER(DMA1_Channel3_IRQHandler);
HANDLER(DMA1_Channel4_IRQHandler);
HANDLER(DMA1_Channel5_IRQHandler);
HANDLER(DMA1_Channel6_IRQHandler);
HANDLER(DMA1_Channel7_IRQHandler);
HANDLER(ADC1_2_IRQHandler);
HANDLER(USB_HP_CAN1_TX_IRQHandler);
HANDLER(USB_LP_CAN1_RX0_IRQHandler);
HANDLER(CAN1_RX1_IRQHandler);
HANDLER(CAN1_SCE_IRQHandler);
HANDLER(EXTI9_5_IRQHandler);
HANDLER(TIM1_BRK_IRQHandler);
HANDLER(TIM1_UP_IRQHandler);
HANDLER(TIM1_TRG_COM_IRQHandler);
HANDLER(TIM1_CC_IRQHandler);
HANDLER(TIM2_IRQHandler);
HANDLER(TIM3_IRQHandler);
HANDLER(TIM4_IRQHandler);
HANDLER(I2C1_EV_IRQHandler);
HANDLER(I2C1_ER_IRQHandler);
HANDLER(I2C2_EV_IRQHandler);
HANDLER(I2C2_ER_IRQHandler);
HANDLER(SPI1_IRQHandler);
HANDLER(SPI2_IRQHandler);
HANDLER(USART1_IRQHandler);
HANDLER(USART2_IRQHandler);
HANDLER(USART3_IRQHandler);
HANDLER(EXTI15_10_IRQHandler);
HANDLER(RTCAlarm_IRQHandler);
HANDLER(USBWakeUp_IRQHandler);
HANDLER(TIM8_BRK_IRQHandler);
HANDLER(TIM8_UP_IRQHandler);
HANDLER(TIM8_TRG_COM_IRQHandler);
HANDLER(TIM8_CC_IRQHandler);
HANDLER(ADC3_IRQHandler);
HANDLER(FSMC_IRQHandler);
HANDLER(SDIO_IRQHandler);
HANDLER(TIM5_IRQHandler);
HANDLER(SPI3_IRQHandler);
HANDLER(UART4_IRQHandler);
HANDLER(UART5_IRQHandler);
HANDLER(TIM6_IRQHandler);
HANDLER(TIM7_IRQHandler);
HANDLER(DMA2_Channel1_IRQHandler);
HANDLER(DMA2_Channel2_IRQHandler);
HANDLER(DMA2_Channel3_IRQHandler);
HANDLER(DMA2_Channel4_5_IRQHandler);

__attribute__((section(".vectors"), used))
static const void *const vectors[16 + 60] = {
    &_stack_top,
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0, 0, 0, 0,
    SVC_Handler,
    DebugMon_Handler,
    0,
    PendSV_Handler,
    SysTick_Handler,

    WWDG_IRQHandler,                /*  0 */
    PVD_IRQHandler,                 /*  1 */
    TAMPER_IRQHandler,              /*  2 */
    RTC_IRQHandler,                 /*  3 */
    FLASH_IRQHandler,               /*  4 */
    RCC_IRQHandler,                 /*  5 */
    EXTI0_IRQHandler,               /*  6 */
    EXTI1_IRQHandler,               /*  7 */
    EXTI2_IRQHandler,               /*  8 */
    EXTI3_IRQHandler,               /*  9 */
    EXTI4_IRQHandler,               /* 10 */
    DMA1_Channel1_IRQHandler,       /* 11 */
    DMA1_Channel2_IRQHandler,       /* 12 */
    DMA1_Channel3_IRQHandler,       /* 13 */
    DMA1_Channel4_IRQHandler,       /* 14 */
    DMA1_Channel5_IRQHandler,       /* 15 */
    DMA1_Channel6_IRQHandler,       /* 16 */
    DMA1_Channel7_IRQHandler,       /* 17 */
    ADC1_2_IRQHandler,              /* 18 */
    USB_HP_CAN1_TX_IRQHandler,      /* 19 */
    USB_LP_CAN1_RX0_IRQHandler,     /* 20 */
    CAN1_RX1_IRQHandler,            /* 21 */
    CAN1_SCE_IRQHandler,            /* 22 */
    EXTI9_5_IRQHandler,             /* 23 */
    TIM1_BRK_IRQHandler,            /* 24 */
    TIM1_UP_IRQHandler,             /* 25 */
    TIM1_TRG_COM_IRQHandler,        /* 26 */
    TIM1_CC_IRQHandler,             /* 27 */
    TIM2_IRQHandler,                /* 28 */
    TIM3_IRQHandler,                /* 29 */
    TIM4_IRQHandler,                /* 30 */
    I2C1_EV_IRQHandler,             /* 31 */
    I2C1_ER_IRQHandler,             /* 32 */
    I2C2_EV_IRQHandler,             /* 33 */
    I2C2_ER_IRQHandler,             /* 34 */
    SPI1_IRQHandler,                /* 35 */
    SPI2_IRQHandler,                /* 36 */
    USART1_IRQHandler,              /* 37 */
    USART2_IRQHandler,              /* 38 */
    USART3_IRQHandler,              /* 39 */
    EXTI15_10_IRQHandler,           /* 40 */
    RTCAlarm_IRQHandler,            /* 41 */
    USBWakeUp_IRQHandler,           /* 42 */
    TIM8_BRK_IRQHandler,            /* 43 */
    TIM8_UP_IRQHandler,             /* 44 */
    TIM8_TRG_COM_IRQHandler,        /* 45 */
    TIM8_CC_IRQHandler,             /* 46 */
    ADC3_IRQHandler,                /* 47 */
    FSMC_IRQHandler,                /* 48 */
    SDIO_IRQHandler,                /* 49 */
    TIM5_IRQHandler,                /* 50 */
    SPI3_IRQHandler,                /* 51 */
    UART4_IRQHandler,               /* 52 */
    UART5_IRQHandler,               /* 53 */
    TIM6_IRQHandler,                /* 54 */
    TIM7_IRQHandler,                /* 55 */
    DMA2_Channel1_IRQHandler,       /* 56 */
    DMA2_Channel2_IRQHandler,       /* 57 */
    DMA2_Channel3_IRQHandler,       /* 58 */
    DMA2_Channel4_5_IRQHandler,     /* 59 */
};
