#include <string.h>

#include "usb.h"
#include "usb_serial.h"

// start snippet device
static const uint8_t device[] = {
    18, 1, 0x00, 0x02,
    2, 0, 0, USB_PACKET,
    0x09, 0x12, 0x01, 0x00, 0x00, 0x01,
    1, 2, 3,
    1,
};

static const char *const names[] = {"STM32 lessons", "Pretend serial port", "0001"};
// end snippet device

// start snippet configuration
#define BYTES(number)  (number) & 0xFF, (number) >> 8

#define TO_COMPUTER    1
#define FROM_COMPUTER  2
#define NEWS           3

static const uint8_t configuration[] = {
    9, 2, BYTES(67), 2, 1, 0, 0x80, 250,

    9, 4, 0, 0, 1, 2, 2, 0, 0,
    5, 0x24, 0x00, BYTES(0x0110),
    5, 0x24, 0x01, 0, 1,
    4, 0x24, 0x02, 2,
    5, 0x24, 0x06, 0, 1,
    7, 5, 0x80 | NEWS, 3, BYTES(8), 255,

    9, 4, 1, 0, 2, 10, 0, 0, 0,
    7, 5, FROM_COMPUTER, 2, BYTES(USB_PACKET), 0,
    7, 5, 0x80 | TO_COMPUTER, 2, BYTES(USB_PACKET), 0,
};
// end snippet configuration

// start snippet special
#define SET_SPEED   0x20
#define GET_SPEED   0x21
#define SET_WIRES   0x22
#define SPEED_SIZE  7

static uint8_t speed[SPEED_SIZE] = {0x00, 0xC2, 0x01, 0x00, 0, 0, 8};
static volatile int is_open;

static int ask(const usb_request *request, uint8_t *answer)
{
    if (request->what != GET_SPEED) {
        return -1;
    }
    memcpy(answer, speed, SPEED_SIZE);
    return SPEED_SIZE;
}

static int tell(const usb_request *request, const uint8_t *data)
{
    switch (request->what) {
    case SET_SPEED:
        memcpy(speed, data, SPEED_SIZE);
        return 1;
    case SET_WIRES:
        is_open = request->value & 1;
        return 1;
    }
    return 0;
}

static void forget(void)
{
    is_open = 0;
}
// end snippet special

// start snippet use
void Serial_Start(void)
{
    static const usb_device me = {
        device, configuration, names, 3, ask, tell, forget,
    };
    USB_Start(&me);
}

int Serial_is_open(void)
{
    return USB_is_connected() && is_open;
}

int Serial_Receive(uint8_t *data)
{
    return USB_Receive(FROM_COMPUTER, data);
}

void Serial_Send(const char *text)
{
    int left = strlen(text);
    int count;

    do {
        count = left < USB_PACKET ? left : USB_PACKET;
        while (!USB_can_send(TO_COMPUTER)) {
            if (!Serial_is_open()) {
                return;
            }
        }
        USB_Send(TO_COMPUTER, text, count);
        text += count;
        left -= count;
    } while (count == USB_PACKET);
}
// end snippet use
