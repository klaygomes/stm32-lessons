#include "bits.h"
#include "delay.h"
#include "ethernet.h"

// start snippet names
#define NUMBER  (*(volatile uint16_t *)0x64000000)
#define VALUE   (*(volatile uint16_t *)0x64000100)
#define AWAKE   PDout(7)

#define CONTROL        0x00
#define STATUS         0x01
#define SEND_CONTROL   0x02
#define GET_CONTROL    0x05
#define MY_ADDRESS     0x10
#define GROUPS         0x16
#define POWER          0x1F
#define NAME           0x28
#define LOOK           0xF0
#define TAKE           0xF2
#define PUT            0xF8
#define SEND_SIZE      0xFC
#define EVENTS         0xFE
#define INTERRUPTS     0xFF
// end snippet names

#define CHIP_NAME    0x90000A46
#define RESTART      0x01
#define SENDING      0x01
#define HAS_LINK     0x40
#define GET_GOOD     0x31
#define WRAP         0x80
#define EVERYBODY    0x80
#define ARRIVED      0x01
#define IS_BROKEN    0xBF
#define CHECKSUM     4

// start snippet registers
static void write(uint8_t number, uint8_t value)
{
    NUMBER = number;
    VALUE = value;
}

static uint8_t read(uint8_t number)
{
    NUMBER = number;
    return VALUE;
}
// end snippet registers

static void bus_init(void)
{
    // start snippet pins
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE
                         | RCC_APB2Periph_GPIOF | RCC_APB2Periph_GPIOG, ENABLE);

    GPIO_InitTypeDef pins;
    pins.GPIO_Mode  = GPIO_Mode_AF_PP;
    pins.GPIO_Speed = GPIO_Speed_50MHz;

    pins.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_8
                  | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOD, &pins);
    pins.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11
                  | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOE, &pins);
    pins.GPIO_Pin = GPIO_Pin_13;
    GPIO_Init(GPIOF, &pins);
    pins.GPIO_Pin = GPIO_Pin_9;
    GPIO_Init(GPIOG, &pins);

    pins.GPIO_Pin  = GPIO_Pin_7;
    pins.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOD, &pins);
    // end snippet pins

    // start snippet bus
    FSMC_NORSRAMTimingInitTypeDef timing;
    FSMC_NORSRAMInitTypeDef bus;
    bus.FSMC_ReadWriteTimingStruct = &timing;
    bus.FSMC_WriteTimingStruct     = &timing;
    FSMC_NORSRAMStructInit(&bus);

    timing.FSMC_AddressSetupTime      = 4;
    timing.FSMC_DataSetupTime         = 4;
    timing.FSMC_BusTurnAroundDuration = 1;
    timing.FSMC_AccessMode            = FSMC_AccessMode_A;

    bus.FSMC_Bank            = FSMC_Bank1_NORSRAM2;
    bus.FSMC_DataAddressMux  = FSMC_DataAddressMux_Disable;
    bus.FSMC_MemoryType      = FSMC_MemoryType_SRAM;
    bus.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
    bus.FSMC_WaitSignal      = FSMC_WaitSignal_Disable;
    bus.FSMC_WriteOperation  = FSMC_WriteOperation_Enable;
    bus.FSMC_ExtendedMode    = FSMC_ExtendedMode_Disable;
    FSMC_NORSRAMInit(&bus);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM2, ENABLE);
    // end snippet bus
}

// start snippet setup
static void set_up(const uint8_t address[6])
{
    write(CONTROL, RESTART);
    delay_ms(1);
    write(CONTROL, 0);

    for (int i = 0; i < 6; i++) {
        write(MY_ADDRESS + i, address[i]);
    }
    for (int i = 0; i < 8; i++) {
        write(GROUPS + i, i == 7 ? EVERYBODY : 0);
    }
    write(EVENTS, 0x3F);
    write(INTERRUPTS, WRAP);
    write(GET_CONTROL, GET_GOOD);
}

static uint8_t mine[6];

int Ethernet_Init(const uint8_t address[6])
{
    uint32_t name = 0;

    bus_init();
    AWAKE = 0;
    delay_ms(1);
    AWAKE = 1;
    delay_ms(10);

    for (int i = 3; i >= 0; i--) {
        name = name << 8 | read(NAME + i);
    }
    if (name != CHIP_NAME) {
        return 0;
    }

    write(POWER, 0);
    delay_ms(10);
    for (int i = 0; i < 6; i++) {
        mine[i] = address[i];
    }
    set_up(mine);
    return 1;
}

int Ethernet_has_cable(void)
{
    return (read(STATUS) & HAS_LINK) != 0;
}
// end snippet setup

// start snippet send
void Ethernet_Send(const void *frame, int count)
{
    const uint16_t *pairs = frame;

    while (read(SEND_CONTROL) & SENDING) {
    }

    NUMBER = PUT;
    for (int i = 0; i < count; i += 2) {
        VALUE = *pairs++;
    }
    write(SEND_SIZE, count);
    write(SEND_SIZE + 1, count >> 8);
    write(SEND_CONTROL, SENDING);
}
// end snippet send

// start snippet receive
static int has_more(void)
{
    static int may_have_more;

    if (!may_have_more && !(read(EVENTS) & ARRIVED)) {
        return 0;
    }
    write(EVENTS, ARRIVED);

    NUMBER = LOOK;
    uint8_t mark = VALUE;
    mark = VALUE;
    if (mark > 1) {
        set_up(mine);
    }
    may_have_more = mark == 1;
    return may_have_more;
}

int Ethernet_Receive(void *frame)
{
    uint16_t *pairs = frame;

    if (!has_more()) {
        return 0;
    }

    NUMBER = TAKE;
    uint8_t status = VALUE >> 8;
    int count = VALUE;
    int fits = count <= FRAME_SIZE;

    for (int i = 0; i < count; i += 2) {
        uint16_t pair = VALUE;
        if (fits) {
            *pairs++ = pair;
        }
    }
    return fits && !(status & IS_BROKEN) ? count - CHECKSUM : 0;
}
// end snippet receive
