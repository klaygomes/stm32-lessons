#include "spi.h"

void SPI2_Init(void)
{
    // start snippet pins
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);

    GPIO_InitTypeDef pins;
    pins.GPIO_Speed = GPIO_Speed_50MHz;

    pins.GPIO_Pin  = GPIO_Pin_13 | GPIO_Pin_15;
    pins.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOB, &pins);

    pins.GPIO_Pin  = GPIO_Pin_14;
    pins.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &pins);
    // end snippet pins

    // start snippet form
    SPI_InitTypeDef spi;
    spi.SPI_Direction         = SPI_Direction_2Lines_FullDuplex;
    spi.SPI_Mode              = SPI_Mode_Master;
    spi.SPI_DataSize          = SPI_DataSize_8b;
    spi.SPI_CPOL              = SPI_CPOL_High;
    spi.SPI_CPHA              = SPI_CPHA_2Edge;
    spi.SPI_NSS               = SPI_NSS_Soft;
    spi.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
    spi.SPI_FirstBit          = SPI_FirstBit_MSB;
    spi.SPI_CRCPolynomial     = 7;
    SPI_Init(SPI2, &spi);
    SPI_Cmd(SPI2, ENABLE);
    // end snippet form
}

// start snippet swap
uint8_t SPI2_Swap(uint8_t byte)
{
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET) {
    }
    SPI_I2S_SendData(SPI2, byte);
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET) {
    }
    return SPI_I2S_ReceiveData(SPI2);
}
// end snippet swap
