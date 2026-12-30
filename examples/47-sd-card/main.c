#include <stdio.h>

#include "card.h"
#include "delay.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    static uint8_t sector[CARD_SECTOR];
    card_kind kind;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);

    while ((kind = Card_Init()) == NO_CARD) {
        printf("Is there a card in the slot?\r\n");
        delay_ms(500);
    }
    printf("A %s card with %lu MB.\r\n", kind == BIG_CARD ? "big" : "small",
           Card_SectorCount() / 2048);

    if (Card_Read(0, sector)) {
        printf("The first sector ends with %02X %02X.\r\n", sector[510], sector[511]);
    } else {
        printf("I can't read it.\r\n");
    }

    while (1) {
        LED0 = !LED0;
        delay_ms(200);
    }
}
// end snippet main
