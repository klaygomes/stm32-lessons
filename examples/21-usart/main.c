#include "delay.h"
#include "led.h"
#include "usart.h"

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);

    send_text("Hello! Type something and press Enter.\r\n");

    int rounds = 0;
    while (1) {
        if (line_is_ready) {
            send_text("You said: ");
            send_text(line);
            send_text("\r\n");
            line_is_ready = 0;
        }

        rounds++;
        if (rounds == 20) {
            rounds = 0;
            LED0 = !LED0;
        }
        delay_ms(10);
    }
}
// end snippet main
