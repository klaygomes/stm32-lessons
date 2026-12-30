#include "delay.h"
#include "mailbox.h"
#include "usart.h"

// start snippet catch
__attribute__((section(".room"))) uint8_t mailbox[MAILBOX_SIZE];

static volatile uint32_t came;
static volatile int is_closed;

void USART1_IRQHandler(void)
{
    uint8_t byte = USART_ReceiveData(USART1);

    if (is_closed) {
        is_closed = 0;
        came = 0;
    }
    if (came < MAILBOX_SIZE) {
        mailbox[came] = byte;
    }
    came++;
}
// end snippet catch

// start snippet size
#define SILENCE_MS 200

int Mailbox_has_news(void)
{
    static uint32_t last;

    if (last == came) {
        return 0;
    }
    while (last != came) {
        last = came;
        delay_ms(SILENCE_MS);
    }
    is_closed = 1;
    return 1;
}

uint32_t Mailbox_Size(void)
{
    return came;
}

void Mailbox_Forget(void)
{
    came = 0;
}
// end snippet size
