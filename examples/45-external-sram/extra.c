#include "extra.h"
#include "stm32f10x.h"

static void pins_init(void)
{
    // start snippet pins
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE
                         | RCC_APB2Periph_GPIOF | RCC_APB2Periph_GPIOG, ENABLE);

    GPIO_InitTypeDef pins;
    pins.GPIO_Mode  = GPIO_Mode_AF_PP;
    pins.GPIO_Speed = GPIO_Speed_50MHz;

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_8
                  | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12
                  | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOD, &pins);

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9
                  | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13
                  | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOE, &pins);

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4
                  | GPIO_Pin_5 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOF, &pins);

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4
                  | GPIO_Pin_5 | GPIO_Pin_10;
    GPIO_Init(GPIOG, &pins);
    // end snippet pins
}

// start snippet init
void Extra_Init(void)
{
    pins_init();

    FSMC_NORSRAMTimingInitTypeDef timing;
    FSMC_NORSRAMInitTypeDef memory;
    memory.FSMC_ReadWriteTimingStruct = &timing;
    memory.FSMC_WriteTimingStruct     = &timing;
    FSMC_NORSRAMStructInit(&memory);

    timing.FSMC_AddressSetupTime = 0;
    timing.FSMC_DataSetupTime    = 5;
    timing.FSMC_BusTurnAroundDuration = 0;

    memory.FSMC_Bank            = FSMC_Bank1_NORSRAM3;
    memory.FSMC_DataAddressMux  = FSMC_DataAddressMux_Disable;
    memory.FSMC_MemoryType      = FSMC_MemoryType_SRAM;
    memory.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
    memory.FSMC_WaitSignal      = FSMC_WaitSignal_Disable;
    memory.FSMC_WriteOperation  = FSMC_WriteOperation_Enable;
    FSMC_NORSRAMInit(&memory);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM3, ENABLE);
}
// end snippet init
