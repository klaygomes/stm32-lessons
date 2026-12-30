#include "bits.h"
#include "delay.h"
#include "ds18b20.h"

#define WIRE     PGout(11)
#define WIRE_IN  PGin(11)

#define TO_ANYONE     0xCC
#define MEASURE       0x44
#define TELL_ME       0xBE
#define ANSWER_SIZE   9

// start snippet init
void DS18B20_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG, ENABLE);
    WIRE = 1;

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_11;
    pin.GPIO_Mode  = GPIO_Mode_Out_OD;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOG, &pin);
}
// end snippet init

// start snippet there
int DS18B20_is_there(void)
{
    WIRE = 0;
    delay_us(500);
    WIRE = 1;
    delay_us(70);
    int answer = WIRE_IN;
    delay_us(430);
    return answer == 0 && WIRE_IN;
}
// end snippet there

// start snippet bits
static void write_bit(int bit)
{
    __disable_irq();
    WIRE = 0;
    delay_us(bit ? 5 : 60);
    WIRE = 1;
    __enable_irq();
    delay_us(bit ? 60 : 5);
}

static int read_bit(void)
{
    __disable_irq();
    WIRE = 0;
    delay_us(2);
    WIRE = 1;
    delay_us(8);
    int bit = WIRE_IN;
    __enable_irq();
    delay_us(55);
    return bit;
}
// end snippet bits

// start snippet bytes
static void write_byte(uint8_t byte)
{
    for (int i = 0; i < 8; i++) {
        write_bit((byte >> i) & 1);
    }
}

static uint8_t read_byte(void)
{
    uint8_t byte = 0;

    for (int i = 0; i < 8; i++) {
        byte |= read_bit() << i;
    }
    return byte;
}
// end snippet bytes

// start snippet crc
static uint8_t checksum(const uint8_t *bytes, int length)
{
    uint8_t crc = 0;

    while (length--) {
        crc ^= *bytes++;
        for (int i = 0; i < 8; i++) {
            crc = crc & 1 ? (crc >> 1) ^ 0x8C : crc >> 1;
        }
    }
    return crc;
}
// end snippet crc

// start snippet start
void DS18B20_Start(void)
{
    if (DS18B20_is_there()) {
        write_byte(TO_ANYONE);
        write_byte(MEASURE);
    }
}
// end snippet start

// start snippet read
int DS18B20_Read(float *degrees)
{
    uint8_t answer[ANSWER_SIZE];

    if (!DS18B20_is_there()) {
        return 0;
    }
    write_byte(TO_ANYONE);
    write_byte(TELL_ME);
    for (int i = 0; i < ANSWER_SIZE; i++) {
        answer[i] = read_byte();
    }
    if (checksum(answer, ANSWER_SIZE - 1) != answer[ANSWER_SIZE - 1]) {
        return 0;
    }

    int16_t sixteenths = answer[1] << 8 | answer[0];
    *degrees = sixteenths / 16.0f;
    return 1;
}
// end snippet read
