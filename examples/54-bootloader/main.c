#include "delay.h"
#include "key.h"
#include "launcher.h"
#include "led.h"
#include "buffer.h"
#include "usart.h"

// start snippet places
#define NEW_HOME   0x08010000
#define HOME_SIZE  0x70000
// end snippet places

// start snippet help
static void send_number(uint32_t number)
{
    if (number >= 10) {
        send_number(number / 10);
    }
    send_char('0' + number % 10);
}

static void start(uint32_t place, uint32_t size)
{
    if (Launcher_is_program(place, size)) {
        send_text("Off we go!\r\n");
        Launcher_Start(place);
    }
    send_text("There's no program that could run here.\r\n");
}
// end snippet help

// start snippet move
static uint32_t first_function_in_buffer(void)
{
    return *(const uint32_t *)(buffer + 4);
}

static void move_in(uint32_t size)
{
    int is_for_flash = first_function_in_buffer() >> 16 == NEW_HOME >> 16;

    if (size == 0 || size > BUFFER_SIZE || !is_for_flash) {
        send_text("There's nothing that belongs into the flash.\r\n");
        return;
    }
    send_text(Launcher_Copy(NEW_HOME, buffer, size) ? "Moved in.\r\n" : "Something went wrong!\r\n");
}
// end snippet move

// start snippet news
static void report_file(void)
{
    uint32_t size = Buffer_Size();

    if (size == 0) {
        send_text("The mailbox is empty.\r\n");
    } else if (size > BUFFER_SIZE) {
        send_text("That's too much for my mailbox!\r\n");
    } else {
        send_text("I've got ");
        send_number(size);
        send_text(" bytes.\r\n");
    }
    LED1 = size == 0;
}
// end snippet news

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    send_text("Send me a program!\r\n");

    while (1) {
        if (Buffer_has_file()) {
            report_file();
        }

        switch (KEY_Scan(0)) {
        case KEY_UP_PRESSED:
            move_in(Buffer_Size());
            break;
        case KEY1_PRESSED:
            start(NEW_HOME, HOME_SIZE);
            break;
        case KEY0_PRESSED:
            start((uint32_t)buffer, Buffer_Size() <= BUFFER_SIZE ? Buffer_Size() : 0);
            break;
        case KEY2_PRESSED:
            Buffer_Clear();
            break;
        }
    }
}
// end snippet main
