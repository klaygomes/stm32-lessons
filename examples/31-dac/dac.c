#include "dac.h"

void DAC1_Init(void)
{
    // start snippet pin
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_4;
    pin.GPIO_Mode  = GPIO_Mode_AIN;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &pin);
    // end snippet pin

    // start snippet form
    DAC_InitTypeDef dac;
    dac.DAC_Trigger                      = DAC_Trigger_None;
    dac.DAC_WaveGeneration               = DAC_WaveGeneration_None;
    dac.DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bit0;
    dac.DAC_OutputBuffer                 = DAC_OutputBuffer_Disable;
    DAC_Init(DAC_Channel_1, &dac);

    DAC_Cmd(DAC_Channel_1, ENABLE);
    // end snippet form
}

// start snippet write
void DAC1_Write(uint16_t value)
{
    DAC_SetChannel1Data(DAC_Align_12b_R, value);
}
// end snippet write
