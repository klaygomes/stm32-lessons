#include <string.h>

#include "card.h"
#include "delay.h"
#include "stm32f10x.h"

// start snippet names
#define GO_TO_SLEEP     0
#define SHOW_NAME       2
#define TAKE_A_NUMBER   3
#define FOUR_WIRES      6
#define YOU_THERE       7
#define WHAT_VOLTAGE    8
#define HOW_BIG         9
#define HOW_ARE_YOU     13
#define SECTOR_LENGTH   16
#define READ_SECTOR     17
#define WRITE_SECTOR    24
#define WAKE_UP         41
#define SPECIAL         55

#define SLOW            178
#define FAST            18
// end snippet names

#define ALL_FLAGS       0x00C007FF
#define ERRORS          (SDIO_FLAG_DTIMEOUT | SDIO_FLAG_DCRCFAIL | SDIO_FLAG_RXOVERR | SDIO_FLAG_TXUNDERR | SDIO_FLAG_STBITERR)
#define STATE           0x1F00
#define READY           0x0900
#define PATIENCE        0xFFFFFF

static card_kind kind;
static uint32_t my_number;
static uint32_t sector_count;

static void pins_init(void)
{
    // start snippet pins
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_SDIO, ENABLE);

    GPIO_InitTypeDef pins;
    pins.GPIO_Mode  = GPIO_Mode_AF_PP;
    pins.GPIO_Speed = GPIO_Speed_50MHz;
    pins.GPIO_Pin   = GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12;
    GPIO_Init(GPIOC, &pins);
    pins.GPIO_Pin   = GPIO_Pin_2;
    GPIO_Init(GPIOD, &pins);
    // end snippet pins
}

// start snippet speed
static void set_speed(uint8_t divide_by, uint32_t wires)
{
    SDIO_InitTypeDef sdio;
    SDIO_StructInit(&sdio);
    sdio.SDIO_ClockDiv = divide_by;
    sdio.SDIO_BusWide  = wires;
    SDIO_Init(&sdio);
}
// end snippet speed

// start snippet say
static int say(uint32_t command, uint32_t argument, uint32_t answer)
{
    SDIO_ClearFlag(ALL_FLAGS);

    SDIO_CmdInitTypeDef order;
    order.SDIO_CmdIndex = command;
    order.SDIO_Argument = argument;
    order.SDIO_Response = answer;
    order.SDIO_Wait     = SDIO_Wait_No;
    order.SDIO_CPSM     = SDIO_CPSM_Enable;
    SDIO_SendCommand(&order);

    uint32_t done = answer == SDIO_Response_No ? SDIO_FLAG_CMDSENT
                  : SDIO_FLAG_CMDREND | SDIO_FLAG_CCRCFAIL;
    while (!(SDIO->STA & (done | SDIO_FLAG_CTIMEOUT))) {
    }
    return (SDIO->STA & SDIO_FLAG_CTIMEOUT) == 0;
}

static int say_special(uint32_t command, uint32_t argument)
{
    return say(SPECIAL, my_number, SDIO_Response_Short)
        && say(command, argument, SDIO_Response_Short);
}
// end snippet say

// start snippet wake
static card_kind wake_up(void)
{
    say(GO_TO_SLEEP, 0, SDIO_Response_No);
    int is_modern = say(WHAT_VOLTAGE, 0x1AA, SDIO_Response_Short);

    for (int ms = 0; ms < 1000; ms++) {
        if (!say_special(WAKE_UP, 0x00FF8000 | (is_modern ? 1u << 30 : 0))) {
            return NO_CARD;
        }
        uint32_t answer = SDIO_GetResponse(SDIO_RESP1);
        if (answer & 1u << 31) {
            return answer & 1u << 30 ? BIG_CARD : SMALL_CARD;
        }
        delay_ms(1);
    }
    return NO_CARD;
}
// end snippet wake

// start snippet size
static uint32_t count_sectors(void)
{
    say(HOW_BIG, my_number, SDIO_Response_Long);
    uint32_t second = SDIO_GetResponse(SDIO_RESP2);
    uint32_t third  = SDIO_GetResponse(SDIO_RESP3);

    if (kind == BIG_CARD) {
        return (((second & 0x3F) << 16 | third >> 16) + 1) * 1024;
    }

    uint32_t size  = (second & 0x3FF) << 2 | third >> 30;
    uint32_t steps = ((third >> 15) & 7) + 2;
    uint32_t block = (second >> 16) & 0xF;
    return (size + 1) << (steps + block - 9);
}
// end snippet size

// start snippet init
card_kind Card_Init(void)
{
    pins_init();
    SDIO_DeInit();
    set_speed(SLOW, SDIO_BusWide_1b);
    SDIO_SetPowerState(SDIO_PowerState_ON);
    SDIO_ClockCmd(ENABLE);
    delay_ms(2);

    my_number = 0;
    kind = wake_up();
    if (kind == NO_CARD) {
        return NO_CARD;
    }

    say(SHOW_NAME, 0, SDIO_Response_Long);
    say(TAKE_A_NUMBER, 0, SDIO_Response_Short);
    my_number = SDIO_GetResponse(SDIO_RESP1) & 0xFFFF0000;
    sector_count = count_sectors();

    say(YOU_THERE, my_number, SDIO_Response_Short);
    say(SECTOR_LENGTH, CARD_SECTOR, SDIO_Response_Short);
    say_special(FOUR_WIRES, 2);
    set_speed(FAST, SDIO_BusWide_4b);
    return kind;
}

uint32_t Card_SectorCount(void)
{
    return sector_count;
}
// end snippet init

// start snippet data
static void expect_sector(uint32_t direction)
{
    SDIO_DataInitTypeDef data;
    data.SDIO_DataTimeOut   = PATIENCE;
    data.SDIO_DataLength    = CARD_SECTOR;
    data.SDIO_DataBlockSize = SDIO_DataBlockSize_512b;
    data.SDIO_TransferDir   = direction;
    data.SDIO_TransferMode  = SDIO_TransferMode_Block;
    data.SDIO_DPSM          = SDIO_DPSM_Enable;
    SDIO_DataConfig(&data);
}

static uint32_t place_of(uint32_t sector)
{
    return kind == BIG_CARD ? sector : sector * CARD_SECTOR;
}
// end snippet data

// start snippet read
int Card_Read(uint32_t sector, void *data)
{
    uint8_t *bytes = data;
    int received = 0;

    __disable_irq();
    expect_sector(SDIO_TransferDir_ToSDIO);
    if (!say(READ_SECTOR, place_of(sector), SDIO_Response_Short)) {
        __enable_irq();
        return 0;
    }

    while (received < CARD_SECTOR && !(SDIO->STA & ERRORS)) {
        if (SDIO->STA & SDIO_FLAG_RXDAVL) {
            uint32_t word = SDIO->FIFO;
            memcpy(bytes + received, &word, 4);
            received += 4;
        }
    }
    while (!(SDIO->STA & (ERRORS | SDIO_FLAG_DBCKEND))) {
    }
    __enable_irq();
    return received == CARD_SECTOR && !(SDIO->STA & ERRORS);
}
// end snippet read

// start snippet write
int Card_Write(uint32_t sector, const void *data)
{
    const uint8_t *bytes = data;
    int sent = 0;

    if (!say(WRITE_SECTOR, place_of(sector), SDIO_Response_Short)) {
        return 0;
    }
    expect_sector(SDIO_TransferDir_ToCard);

    __disable_irq();
    while (sent < CARD_SECTOR && !(SDIO->STA & ERRORS)) {
        if (!(SDIO->STA & SDIO_FLAG_TXFIFOF)) {
            uint32_t word;
            memcpy(&word, bytes + sent, 4);
            SDIO->FIFO = word;
            sent += 4;
        }
    }
    while (!(SDIO->STA & (ERRORS | SDIO_FLAG_DBCKEND))) {
    }
    __enable_irq();
    if (SDIO->STA & ERRORS) {
        return 0;
    }

    do {
        if (!say(HOW_ARE_YOU, my_number, SDIO_Response_Short)) {
            return 0;
        }
    } while ((SDIO_GetResponse(SDIO_RESP1) & STATE) != READY);
    return 1;
}
// end snippet write
