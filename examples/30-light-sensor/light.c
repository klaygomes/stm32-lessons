#include "delay.h"
#include "light.h"

// start snippet init
void Light_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF | RCC_APB2Periph_ADC3, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_8;
    pin.GPIO_Mode  = GPIO_Mode_AIN;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOF, &pin);

    ADC_InitTypeDef adc;
    adc.ADC_Mode               = ADC_Mode_Independent;
    adc.ADC_ScanConvMode       = DISABLE;
    adc.ADC_ContinuousConvMode = DISABLE;
    adc.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    adc.ADC_DataAlign          = ADC_DataAlign_Right;
    adc.ADC_NbrOfChannel       = 1;
    ADC_Init(ADC3, &adc);

    ADC_Cmd(ADC3, ENABLE);
    delay_us(10);

    ADC_ResetCalibration(ADC3);
    while (ADC_GetResetCalibrationStatus(ADC3)) {
    }
    ADC_StartCalibration(ADC3);
    while (ADC_GetCalibrationStatus(ADC3)) {
    }

    ADC_RegularChannelConfig(ADC3, ADC_Channel_6, 1, ADC_SampleTime_239Cycles5);
}
// end snippet init

// start snippet measure
uint32_t Light_Measure(void)
{
    uint32_t sum = 0;

    for (int i = 0; i < 20; i++) {
        ADC_SoftwareStartConvCmd(ADC3, ENABLE);
        while (ADC_GetFlagStatus(ADC3, ADC_FLAG_EOC) == RESET) {
        }
        sum += ADC_GetConversionValue(ADC3);
        delay_ms(1);
    }
    return sum / 20;
}
// end snippet measure

// start snippet level
int Light_Level(void)
{
    return 100 - Light_Measure() * 100 / 4095;
}
// end snippet level
