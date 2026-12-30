#include "eeprom.h"
#include "i2c.h"

// start snippet names
#define TO_WRITE  0xA0
#define TO_READ   0xA1
#define PAGE_SIZE 8
// end snippet names

// start snippet there
int EEPROM_is_there(void)
{
    I2C_Begin();
    int answer = I2C_WriteByte(TO_WRITE);
    I2C_End();
    return answer == ACK;
}
// end snippet there

// start snippet write
void EEPROM_Write(uint8_t address, const void *data, int length)
{
    const uint8_t *bytes = data;

    while (length > 0) {
        I2C_Begin();
        I2C_WriteByte(TO_WRITE);
        I2C_WriteByte(address);
        do {
            I2C_WriteByte(*bytes++);
            address++;
            length--;
        } while (length > 0 && address % PAGE_SIZE != 0);
        I2C_End();

        while (!EEPROM_is_there()) {
        }
    }
}
// end snippet write

// start snippet read
void EEPROM_Read(uint8_t address, void *data, int length)
{
    uint8_t *bytes = data;

    I2C_Begin();
    I2C_WriteByte(TO_WRITE);
    I2C_WriteByte(address);

    I2C_Begin();
    I2C_WriteByte(TO_READ);
    while (length-- > 0) {
        *bytes++ = I2C_ReadByte(length > 0 ? ACK : NACK);
    }
    I2C_End();
}
// end snippet read
