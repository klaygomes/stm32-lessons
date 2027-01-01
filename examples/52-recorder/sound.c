#include "bits.h"
#include "delay.h"
#include "sound.h"

// start snippet names
#define XCS     PFout(7)
#define XDCS    PFout(6)
#define XRESET  PEout(6)
#define DREQ    PCin(13)

#define WRITE   2
#define READ    3

#define MODE     0
#define STATUS   1
#define CLOCK    3
#define SECONDS  4
#define MEMORY   6
#define PLACE    7
#define KIND     9
#define VOLUME   11

#define NEW_WAY  0x0800
#define TESTS    0x0020
#define CANCEL   0x0008
#define RESTART  0x0004
// end snippet names

#define SLOW          SPI_BaudRatePrescaler_64
#define FAST          SPI_BaudRatePrescaler_8
#define FASTER_CLOCK  0x9800
#define FILLER_PLACE  0x1E06
#define VS1053        4

// start snippet listen-names
#define RECORD      0x1000

#define HEARD       8
#define HOW_MANY    9
#define RATE        12
#define GAIN        13
#define MOST_GAIN   14
#define FORMAT      15

#define MONO_PCM    6
#define WORDS       (SOUND_HEARD / 2)
#define TOO_LATE    768
// end snippet listen-names

// start snippet spi
static void set_speed(uint16_t divide_by)
{
    SPI_InitTypeDef spi;
    SPI_StructInit(&spi);
    spi.SPI_Mode              = SPI_Mode_Master;
    spi.SPI_NSS               = SPI_NSS_Soft;
    spi.SPI_BaudRatePrescaler = divide_by;
    SPI_Init(SPI1, &spi);
    SPI_Cmd(SPI1, ENABLE);
}

static uint8_t swap(uint8_t byte)
{
    SPI_I2S_SendData(SPI1, byte);
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
    }
    return SPI_I2S_ReceiveData(SPI1);
}
// end snippet spi

static void pins_init(void)
{
    // start snippet pins
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1 | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC
                         | RCC_APB2Periph_GPIOE | RCC_APB2Periph_GPIOF, ENABLE);
    XCS = 1;
    XDCS = 1;
    XRESET = 0;

    GPIO_InitTypeDef pins;
    pins.GPIO_Speed = GPIO_Speed_50MHz;

    pins.GPIO_Mode = GPIO_Mode_AF_PP;
    pins.GPIO_Pin  = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_Init(GPIOA, &pins);

    pins.GPIO_Mode = GPIO_Mode_Out_PP;
    pins.GPIO_Pin  = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOF, &pins);
    pins.GPIO_Pin  = GPIO_Pin_6;
    GPIO_Init(GPIOE, &pins);

    pins.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &pins);
    pins.GPIO_Mode = GPIO_Mode_IPD;
    pins.GPIO_Pin  = GPIO_Pin_13;
    GPIO_Init(GPIOC, &pins);
    // end snippet pins
}

// start snippet registers
int Sound_wants_data(void)
{
    return DREQ;
}

static void wait_until_ready(void)
{
    for (int tries = 0; tries < 1000000 && !DREQ; tries++) {
    }
}

static void write(uint8_t number, uint16_t value)
{
    wait_until_ready();
    set_speed(SLOW);
    XCS = 0;
    swap(WRITE);
    swap(number);
    swap(value >> 8);
    swap(value);
    XCS = 1;
}

static uint16_t read(uint8_t number)
{
    wait_until_ready();
    set_speed(SLOW);
    XCS = 0;
    swap(READ);
    swap(number);
    uint16_t value = swap(0xFF) << 8;
    value |= swap(0xFF);
    XCS = 1;
    return value;
}
// end snippet registers

// start snippet init
int Sound_Init(void)
{
    pins_init();
    delay_ms(10);
    XRESET = 1;
    delay_ms(10);
    Sound_Restart();
    return ((read(STATUS) >> 4) & 0xF) == VS1053;
}

void Sound_Restart(void)
{
    write(MODE, NEW_WAY | RESTART);
    delay_ms(3);
    write(CLOCK, FASTER_CLOCK);
    delay_ms(3);
    write(SECONDS, 0);
    write(SECONDS, 0);
}
// end snippet init

// start snippet volume
void Sound_SetVolume(int percent)
{
    uint8_t softer = (100 - percent) * 3 / 2;
    write(VOLUME, softer << 8 | softer);
}
// end snippet volume

// start snippet feed
void Sound_Send(const uint8_t *bytes, int count)
{
    set_speed(FAST);
    XDCS = 0;
    while (count--) {
        swap(*bytes++);
    }
    XDCS = 1;
}
// end snippet feed

// start snippet beep
void Sound_Beep(int is_on)
{
    static const uint8_t start[8] = {0x53, 0xEF, 0x6E, 0x24};
    static const uint8_t stop[8]  = {0x45, 0x78, 0x69, 0x74};

    write(MODE, NEW_WAY | TESTS);
    wait_until_ready();
    Sound_Send(is_on ? start : stop, 8);
}
// end snippet beep

// start snippet finish
static void send_filler(int chunks)
{
    uint8_t filler[SOUND_CHUNK];

    write(PLACE, FILLER_PLACE);
    uint8_t value = read(MEMORY);
    for (int i = 0; i < SOUND_CHUNK; i++) {
        filler[i] = value;
    }
    while (chunks--) {
        wait_until_ready();
        Sound_Send(filler, SOUND_CHUNK);
    }
}

void Sound_Finish(void)
{
    send_filler(65);
    write(MODE, NEW_WAY | CANCEL);
    for (int i = 0; i < 64 && (read(MODE) & CANCEL); i++) {
        send_filler(1);
    }
    Sound_Restart();
}
// end snippet finish

// start snippet kind
int Sound_Seconds(void)
{
    return read(SECONDS);
}

const char *Sound_Kind(void)
{
    uint16_t kind = read(KIND);

    if (kind >= 0xFFE0) {
        return "MP3";
    }
    switch (kind) {
    case 0x7665: return "WAV";
    case 0x4154:
    case 0x4144:
    case 0x4D34: return "AAC";
    case 0x574D: return "WMA";
    case 0x4F67: return "Ogg";
    }
    return "?";
}
// end snippet kind

// start snippet repair
static void repair(void)
{
    static const uint16_t first[] = {
        0x3E12, 0xB817, 0x3E14, 0xF812, 0x3E01, 0xB811, 0x0007,
        0x9717, 0x0020, 0xFFD2, 0x0030, 0x11D1, 0x3111, 0x8024,
        0x3704, 0xC024, 0x3B81, 0x8024, 0x3101, 0x8024, 0x3B81,
        0x8024, 0x3F04, 0xC024, 0x2808, 0x4800, 0x36F1, 0x9811,
    };

    write(PLACE, 0x8010);
    for (unsigned i = 0; i < sizeof(first) / sizeof(first[0]); i++) {
        write(MEMORY, first[i]);
    }
    write(PLACE, 0x8028);
    write(MEMORY, 0x2A00);
    write(MEMORY, 0x040E);
}
// end snippet repair

// start snippet start-listening
void Sound_SetGain(int times)
{
    write(GAIN, times * 1024);
}

void Sound_Listen(int samples_per_second)
{
    Sound_Restart();
    write(RATE, samples_per_second);
    write(MOST_GAIN, 0);
    write(FORMAT, MONO_PCM);
    write(MODE, NEW_WAY | RECORD | RESTART);
    delay_ms(5);
    repair();
}
// end snippet start-listening

// start snippet heard
int Sound_Heard(uint8_t *bytes)
{
    int waiting = read(HOW_MANY);

    if (waiting < WORDS || waiting >= TOO_LATE) {
        return 0;
    }
    for (int i = 0; i < WORDS; i++) {
        uint16_t word = read(HEARD);
        *bytes++ = word;
        *bytes++ = word >> 8;
    }
    return SOUND_HEARD;
}
// end snippet heard
