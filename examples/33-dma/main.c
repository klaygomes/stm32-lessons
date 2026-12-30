#include <stdio.h>

#include "delay.h"
#include "dma.h"
#include "key.h"
#include "led.h"
#include "usart.h"

// start snippet letter
#define LETTER_SIZE 5000
#define LINE_WIDTH  50

static char letter[LETTER_SIZE];

static void write_letter(void)
{
    for (int i = 0; i < LETTER_SIZE; i++) {
        letter[i] = '0' + i % 10;
        if (i % LINE_WIDTH == LINE_WIDTH - 2) letter[i] = '\r';
        if (i % LINE_WIDTH == LINE_WIDTH - 1) letter[i] = '\n';
    }
}
// end snippet letter

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    DMA_Send_Init();
    write_letter();

    while (1) {
        if (KEY_Scan(0) == KEY_UP_PRESSED) {
            int blinks = 0;

            DMA_Send(letter, LETTER_SIZE);
            while (DMA_is_sending()) {
                LED1 = !LED1;
                delay_ms(50);
                blinks++;
            }
            LED1 = 1;
            printf("Meanwhile, I switched DS1 %d times.\r\n", blinks);
        }
    }
}
// end snippet main
