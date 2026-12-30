#include "adc.h"
#include "delay.h"
#include "temperature.h"

// start snippet init
void Temperature_Init(void)
{
    ADC1_Init();
    ADC_TempSensorVrefintCmd(ENABLE);
    delay_us(10);
}
// end snippet init

// start snippet read
float Temperature_Read(void)
{
    float supply  = 1.2f * 4096 / ADC1_Measure(ADC_Channel_17);
    float voltage = ADC1_Measure(ADC_Channel_16) * supply / 4096;

    return 25 + (1.43f - voltage) / 0.0043f;
}
// end snippet read
