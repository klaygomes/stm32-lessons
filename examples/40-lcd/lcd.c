#include "bits.h"
#include "delay.h"
#include "lcd.h"

// start snippet address
#define COMMAND  (*(volatile uint16_t *)0x6C000000)
#define DATA     (*(volatile uint16_t *)0x6C000800)
// end snippet address

#define LIGHT    PBout(0)

// start snippet send
static void send(uint16_t command, const uint8_t *values, int count)
{
    COMMAND = command;
    while (count--) {
        DATA = *values++;
    }
}
#define SEND(command, ...) \
    send(command, (const uint8_t[]){__VA_ARGS__}, sizeof((uint8_t[]){__VA_ARGS__}))
// end snippet send

static void pins_init(void)
{
    // start snippet pins
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOD
                         | RCC_APB2Periph_GPIOE | RCC_APB2Periph_GPIOG, ENABLE);

    GPIO_InitTypeDef pins;
    pins.GPIO_Mode  = GPIO_Mode_AF_PP;
    pins.GPIO_Speed = GPIO_Speed_50MHz;

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_8
                  | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOD, &pins);

    pins.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11
                  | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOE, &pins);

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_12;
    GPIO_Init(GPIOG, &pins);

    pins.GPIO_Pin  = GPIO_Pin_0;
    pins.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOB, &pins);
    LIGHT = 1;
    // end snippet pins
}

static void bus_init(void)
{
    // start snippet bus
    FSMC_NORSRAMTimingInitTypeDef reading, writing;
    FSMC_NORSRAMInitTypeDef bus;
    bus.FSMC_ReadWriteTimingStruct = &reading;
    bus.FSMC_WriteTimingStruct     = &writing;
    FSMC_NORSRAMStructInit(&bus);

    reading.FSMC_AddressSetupTime = 1;
    reading.FSMC_DataSetupTime    = 31;
    reading.FSMC_AccessMode       = FSMC_AccessMode_A;
    writing.FSMC_AddressSetupTime = 2;
    writing.FSMC_DataSetupTime    = 5;
    writing.FSMC_AccessMode       = FSMC_AccessMode_A;

    bus.FSMC_Bank            = FSMC_Bank1_NORSRAM4;
    bus.FSMC_DataAddressMux  = FSMC_DataAddressMux_Disable;
    bus.FSMC_MemoryType      = FSMC_MemoryType_SRAM;
    bus.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
    bus.FSMC_WaitSignal      = FSMC_WaitSignal_Disable;
    bus.FSMC_WriteOperation  = FSMC_WriteOperation_Enable;
    bus.FSMC_ExtendedMode    = FSMC_ExtendedMode_Enable;
    FSMC_NORSRAMInit(&bus);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM4, ENABLE);
    // end snippet bus
}

// start snippet name
static uint32_t read_name(uint16_t command)
{
    uint32_t name = 0;

    COMMAND = command;
    for (int i = 0; i < 5; i++) {
        name = name << 8 | (DATA & 0xFF);
    }
    return name;
}

uint32_t LCD_ReadName(void)
{
    uint32_t name = read_name(0xD3) >> 8;
    return (name & 0xFFFF) != 0 ? name & 0xFFFF : read_name(0xBF) & 0xFFFF;
}
// end snippet name

static void settings(void)
{
    // start snippet settings
    SEND(0xB0, 0x00);
    SEND(0xB3, 0x02, 0x00, 0x00, 0x00);
    SEND(0xC0, 0x13, 0x3B, 0x00, 0x00, 0x00, 0x01, 0x00, 0x43);
    SEND(0xC1, 0x08, 0x1B, 0x08, 0x08);
    SEND(0xC4, 0x11, 0x01, 0x73, 0x01);
    SEND(0xC6, 0x00);
    SEND(0xC8, 0x0F, 0x05, 0x14, 0x5C, 0x03, 0x07, 0x07, 0x10, 0x00, 0x23,
               0x10, 0x07, 0x07, 0x53, 0x0C, 0x14, 0x05, 0x0F, 0x23, 0x00);
    SEND(0xD0, 0x07, 0x07, 0x1D, 0x03);
    SEND(0xD1, 0x03, 0x5B, 0x10);
    SEND(0xD2, 0x03, 0x24, 0x04);
    // end snippet settings
}

// start snippet init
void LCD_Init(void)
{
    pins_init();
    bus_init();
    delay_ms(50);

    COMMAND = 0x01;
    delay_ms(120);
    COMMAND = 0x11;
    delay_ms(150);

    if (LCD_ReadName() == 0x9481) {
        settings();
    }
    SEND(0x3A, 0x55);
    SEND(0x36, 0x00);
    COMMAND = 0x29;
    delay_ms(30);
}
// end snippet init

// start snippet window
void LCD_Window(int x, int y, int width, int height)
{
    int right  = x + width - 1;
    int bottom = y + height - 1;

    SEND(0x2A, x >> 8, x, right >> 8, right);
    SEND(0x2B, y >> 8, y, bottom >> 8, bottom);
    COMMAND = 0x2C;
}

void LCD_Color(uint16_t color)
{
    DATA = color;
}
// end snippet window
