#include "delay.h"
#include "i2c.h"

// start snippet pins
void I2C_Pins_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    SCL = 1;
    SDA = 1;

    GPIO_InitTypeDef pins;
    pins.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7;
    pins.GPIO_Mode  = GPIO_Mode_Out_OD;
    pins.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &pins);
}
// end snippet pins

// start snippet begin
void I2C_Begin(void)
{
    SDA = 1;
    delay_us(5);
    SCL = 1;
    delay_us(5);
    SDA = 0;
    delay_us(5);
    SCL = 0;
}

void I2C_End(void)
{
    SDA = 0;
    delay_us(5);
    SCL = 1;
    delay_us(5);
    SDA = 1;
    delay_us(5);
}
// end snippet begin

// start snippet bit
static int one_bit(int bit)
{
    SDA = bit;
    delay_us(5);
    SCL = 1;
    delay_us(5);
    int seen = SDA_IN;
    SCL = 0;
    return seen;
}
// end snippet bit

// start snippet bytes
int I2C_WriteByte(uint8_t byte)
{
    for (int i = 7; i >= 0; i--) {
        one_bit((byte >> i) & 1);
    }
    return one_bit(1);
}

uint8_t I2C_ReadByte(int answer)
{
    uint8_t byte = 0;

    for (int i = 0; i < 8; i++) {
        byte = byte << 1 | one_bit(1);
    }
    one_bit(answer);
    return byte;
}
// end snippet bytes
