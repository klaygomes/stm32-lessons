#include "adc.h"
#include "delay.h"

void ADC1_Init(void)
{
    // start snippet clock
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_1;
    pin.GPIO_Mode  = GPIO_Mode_AIN;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &pin);
    // end snippet clock

    // start snippet form
    ADC_InitTypeDef adc;
    adc.ADC_Mode               = ADC_Mode_Independent;
    adc.ADC_ScanConvMode       = DISABLE;
    adc.ADC_ContinuousConvMode = DISABLE;
    adc.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    adc.ADC_DataAlign          = ADC_DataAlign_Right;
    adc.ADC_NbrOfChannel       = 1;
    ADC_Init(ADC1, &adc);
    // end snippet form

    // start snippet calibrate
    ADC_Cmd(ADC1, ENABLE);
    delay_us(10);

    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1)) {
    }
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1)) {
    }
    // end snippet calibrate
}

// start snippet measure
uint32_t ADC1_Measure(uint8_t channel)
{
    uint32_t sum = 0;

    ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_239Cycles5);
    for (int i = 0; i < 16; i++) {
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);
        while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET) {
        }
        sum += ADC_GetConversionValue(ADC1);
    }
    return sum / 16;
}
// end snippet measure
