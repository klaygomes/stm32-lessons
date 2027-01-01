#include "bits.h"
#include "spi.h"
#include "storage.h"

// start snippet names
#define TALK_TO_IT  PBout(12)
#define RADIO       PGout(7)

#define NAME        0x9F
#define READ        0x03
#define ARE_YOU_BUSY  0x05
#define ALLOW       0x06
#define WRITE       0x02
#define ERASE       0x20

#define PAGE_SIZE   256
// end snippet names

// start snippet init
void Storage_Init(void)
{
    SPI2_Init();
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG, ENABLE);
    TALK_TO_IT = 1;
    RADIO = 1;

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_12;
    pin.GPIO_Mode  = GPIO_Mode_Out_PP;
    pin.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &pin);

    pin.GPIO_Pin   = GPIO_Pin_7;
    GPIO_Init(GPIOG, &pin);
}
// end snippet init

// start snippet ask-name
uint32_t Storage_Name(void)
{
    uint32_t name = 0;

    TALK_TO_IT = 0;
    SPI2_Swap(NAME);
    for (int i = 0; i < 3; i++) {
        name = name << 8 | SPI2_Swap(0xFF);
    }
    TALK_TO_IT = 1;
    return name;
}
// end snippet ask-name

// start snippet read
static void send_place(uint8_t command, uint32_t address)
{
    SPI2_Swap(command);
    SPI2_Swap(address >> 16);
    SPI2_Swap(address >> 8);
    SPI2_Swap(address);
}

void Storage_Read(uint32_t address, void *data, int length)
{
    uint8_t *bytes = data;

    TALK_TO_IT = 0;
    send_place(READ, address);
    while (length--) {
        *bytes++ = SPI2_Swap(0xFF);
    }
    TALK_TO_IT = 1;
}
// end snippet read

// start snippet wait
static void allow_changes(void)
{
    TALK_TO_IT = 0;
    SPI2_Swap(ALLOW);
    TALK_TO_IT = 1;
}

static void wait_until_done(void)
{
    TALK_TO_IT = 0;
    SPI2_Swap(ARE_YOU_BUSY);
    while (SPI2_Swap(0xFF) & 1) {
    }
    TALK_TO_IT = 1;
}
// end snippet wait

// start snippet erase
void Storage_Erase(uint32_t address)
{
    allow_changes();
    TALK_TO_IT = 0;
    send_place(ERASE, address);
    TALK_TO_IT = 1;
    wait_until_done();
}
// end snippet erase

// start snippet write
void Storage_Write(uint32_t address, const void *data, int length)
{
    const uint8_t *bytes = data;

    while (length > 0) {
        allow_changes();
        TALK_TO_IT = 0;
        send_place(WRITE, address);
        do {
            SPI2_Swap(*bytes++);
            address++;
            length--;
        } while (length > 0 && address % PAGE_SIZE != 0);
        TALK_TO_IT = 1;
        wait_until_done();
    }
}
// end snippet write
