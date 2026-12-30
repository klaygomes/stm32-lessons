#include "delay.h"
#include "led.h"
#include "usb.h"
#include "usb_serial.h"

// start snippet line
#define LINE_SIZE 200

static char line[LINE_SIZE];
static int length;

static int add_to_line(const uint8_t *data, int count)
{
    for (int i = 0; i < count; i++) {
        if (data[i] == '\r' || data[i] == '\n') {
            line[length] = 0;
            return length > 0;
        }
        if (length < LINE_SIZE - 1) {
            line[length++] = data[i];
        }
    }
    return 0;
}
// end snippet line

// start snippet main
int main(void)
{
    uint8_t packet[USB_PACKET];
    int loops = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    Serial_Start();

    while (1) {
        int count = Serial_Receive(packet);

        if (add_to_line(packet, count)) {
            Serial_Send("You said: ");
            Serial_Send(line);
            Serial_Send("\r\n");
            length = 0;
        }

        LED1 = !USB_is_connected();
        if (++loops % 50 == 0) {
            LED0 = !LED0;
        }
        delay_ms(10);
    }
}
// end snippet main
