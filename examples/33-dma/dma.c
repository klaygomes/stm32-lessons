#include "dma.h"

// start snippet init
void DMA_Send_Init(void)
{
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    DMA_InitTypeDef dma;
    dma.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;
    dma.DMA_MemoryBaseAddr     = 0;
    dma.DMA_DIR                = DMA_DIR_PeripheralDST;
    dma.DMA_BufferSize         = 0;
    dma.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;
    dma.DMA_MemoryInc          = DMA_MemoryInc_Enable;
    dma.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    dma.DMA_MemoryDataSize     = DMA_MemoryDataSize_Byte;
    dma.DMA_Mode               = DMA_Mode_Normal;
    dma.DMA_Priority           = DMA_Priority_Medium;
    dma.DMA_M2M                = DMA_M2M_Disable;
    DMA_Init(DMA1_Channel4, &dma);

    USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
}
// end snippet init

// start snippet send
void DMA_Send(const char *data, uint16_t length)
{
    DMA_Cmd(DMA1_Channel4, DISABLE);
    DMA1_Channel4->CMAR = (uint32_t)data;
    DMA_SetCurrDataCounter(DMA1_Channel4, length);
    DMA_Cmd(DMA1_Channel4, ENABLE);
}

int DMA_is_sending(void)
{
    return DMA_GetCurrDataCounter(DMA1_Channel4) > 0;
}
// end snippet send
