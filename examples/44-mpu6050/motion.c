#include "delay.h"
#include "i2c.h"
#include "motion.h"

// start snippet names
#define TO_WRITE    0xD0
#define TO_READ     0xD1

#define SPEED       0x19
#define SMOOTHING   0x1A
#define GYRO_RANGE  0x1B
#define ACCEL_RANGE 0x1C
#define RESULTS     0x3B
#define POWER       0x6B
#define WHO_ARE_YOU 0x75
// end snippet names

// start snippet talk
static void write(uint8_t place, uint8_t value)
{
    I2C_Begin();
    I2C_WriteByte(TO_WRITE);
    I2C_WriteByte(place);
    I2C_WriteByte(value);
    I2C_End();
}

static void read(uint8_t place, uint8_t *bytes, int length)
{
    I2C_Begin();
    I2C_WriteByte(TO_WRITE);
    I2C_WriteByte(place);
    I2C_Begin();
    I2C_WriteByte(TO_READ);
    while (length-- > 0) {
        *bytes++ = I2C_ReadByte(length > 0 ? ACK : NACK);
    }
    I2C_End();
}
// end snippet talk

// start snippet init
int Motion_Init(void)
{
    uint8_t name;

    I2C_Pins_Init();
    write(POWER, 0x80);
    delay_ms(100);
    write(POWER, 0x01);
    delay_ms(50);

    write(GYRO_RANGE, 1 << 3);
    write(ACCEL_RANGE, 0 << 3);
    write(SMOOTHING, 3);
    write(SPEED, 4);

    read(WHO_ARE_YOU, &name, 1);
    return name == 0x68;
}
// end snippet init

// start snippet read
static float number(const uint8_t *bytes)
{
    return (int16_t)(bytes[0] << 8 | bytes[1]);
}

void Motion_Read(motion *m)
{
    uint8_t b[14];

    read(RESULTS, b, sizeof(b));
    m->accel.x  = number(&b[0]) / 16384;
    m->accel.y  = number(&b[2]) / 16384;
    m->accel.z  = number(&b[4]) / 16384;
    m->degrees = number(&b[6]) / 340 + 36.53f;
    m->gyro.x  = number(&b[8]) / 65.5f;
    m->gyro.y  = number(&b[10]) / 65.5f;
    m->gyro.z  = number(&b[12]) / 65.5f;
}
// end snippet read
