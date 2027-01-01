#include <string.h>

#include "delay.h"
#include "stm32f10x.h"
#include "usb.h"

// start snippet registers
#define USB_REG(offset)  (*(volatile uint16_t *)(0x40005C00 + (offset)))
#define ENDPOINT(n)      USB_REG(4 * (n))
#define CONTROL          USB_REG(0x40)
#define EVENTS           USB_REG(0x44)
#define ADDRESS          USB_REG(0x4C)
#define TABLE            USB_REG(0x50)

#define PACKET_MEMORY(at)  (*(volatile uint16_t *)(0x40006000 + 2 * (at)))
#define SEND_PLACE(n)    PACKET_MEMORY(8 * (n))
#define SEND_COUNT(n)    PACKET_MEMORY(8 * (n) + 2)
#define GET_PLACE(n)     PACKET_MEMORY(8 * (n) + 4)
#define GET_COUNT(n)     PACKET_MEMORY(8 * (n) + 6)
// end snippet registers

// start snippet bits
#define TRANSFER     0x8000
#define SLEEP        0x0800
#define RESET_EVENT  0x0400
#define TICK         0x0200

#define RECEIVED     0x8000
#define GET_TOGGLE   0x4000
#define GET_STATUS   0x3000
#define IS_REQUEST   0x0800
#define KEEP         0x070F
#define SENT         0x0080
#define SEND_TOGGLE  0x0040
#define SEND_STATUS  0x0030

#define STALL        0x1010
#define WAIT         0x2020
#define VALID        0x3030
// end snippet bits

#define ROOM_FOR_64  0x8400
#define FIRST_FREE   0x40

static const usb_device *device;
static volatile int configuration;
static volatile int is_awake;
static volatile uint8_t has_packet;

// start snippet change
static void change(int n, uint16_t mask, uint16_t wanted)
{
    uint16_t now = ENDPOINT(n);
    ENDPOINT(n) = (now & KEEP) | RECEIVED | SENT | ((now ^ wanted) & mask);
}
// end snippet change

// start snippet copy
static void put(int n, const uint8_t *data, int count)
{
    int place = SEND_PLACE(n);

    for (int i = 0; i < count; i += 2) {
        uint16_t pair = data[i];
        if (i + 1 < count) {
            pair |= data[i + 1] << 8;
        }
        PACKET_MEMORY(place + i) = pair;
    }
    SEND_COUNT(n) = count;
    change(n, SEND_STATUS, VALID);
}

static int get(int n, uint8_t *data)
{
    int place = GET_PLACE(n);
    int count = GET_COUNT(n) & 0x3FF;

    for (int i = 0; i < count; i++) {
        uint16_t pair = PACKET_MEMORY(place + (i & ~1));
        data[i] = i % 2 ? pair >> 8 : pair;
    }
    return count;
}
// end snippet copy

// start snippet open
#define IS_ENDPOINT 5

static int free_place;

static void open_endpoint(int address, int kind)
{
    static const uint16_t types[] = {0x0200, 0x0400, 0x0000, 0x0600};
    int n = address & 0x0F;

    ENDPOINT(n) = types[kind] | n;
    if (address & 0x80 || n == 0) {
        SEND_PLACE(n) = free_place;
        free_place += USB_PACKET;
        change(n, SEND_STATUS | SEND_TOGGLE, WAIT);
    }
    if (!(address & 0x80)) {
        GET_PLACE(n) = free_place;
        GET_COUNT(n) = ROOM_FOR_64;
        free_place += USB_PACKET;
        change(n, GET_STATUS | GET_TOGGLE, VALID);
    }
}

static void open_all(void)
{
    const uint8_t *part = device->configuration;
    const uint8_t *end = part + (part[2] | part[3] << 8);

    free_place = FIRST_FREE + 2 * USB_PACKET;
    for (; part < end; part += part[0]) {
        if (part[1] == IS_ENDPOINT) {
            open_endpoint(part[2], part[3] & 3);
        }
    }
}
// end snippet open

// start snippet answer
static usb_request request;
static uint8_t answer[USB_PACKET];
static const uint8_t *next;
static int left;
static int needs_empty;
static int new_address;

static void send_next(void)
{
    int count = left < USB_PACKET ? left : USB_PACKET;

    put(0, next, count);
    next += count;
    left -= count;
    needs_empty = needs_empty && count == USB_PACKET;
}

static int start_answer(const uint8_t *data, int count)
{
    next = data;
    left = count < request.length ? count : request.length;
    needs_empty = count < request.length;
    send_next();
    return 1;
}

static int say_ok(void)
{
    left = 0;
    needs_empty = 0;
    put(0, answer, 0);
    return 1;
}
// end snippet answer

// start snippet describe
static int describe_name(int number)
{
    static const uint8_t languages[] = {4, 3, 0x09, 0x04};

    if (number == 0) {
        return start_answer(languages, sizeof(languages));
    }
    if (number > device->name_count) {
        return 0;
    }

    const char *name = device->names[number - 1];
    int length = strlen(name);
    if (length > USB_PACKET / 2 - 1) {
        length = USB_PACKET / 2 - 1;
    }
    answer[0] = 2 + 2 * length;
    answer[1] = 3;
    for (int i = 0; i < length; i++) {
        answer[2 + 2 * i] = name[i];
        answer[3 + 2 * i] = 0;
    }
    return start_answer(answer, answer[0]);
}

static int describe(void)
{
    const uint8_t *whole = device->configuration;

    switch (request.value >> 8) {
    case 1: return start_answer(device->device, device->device[0]);
    case 2: return start_answer(whole, whole[2] | whole[3] << 8);
    case 3: return describe_name(request.value & 0xFF);
    }
    return 0;
}
// end snippet describe

// start snippet standard
#define STATUS_OF         0
#define CLEAR_FEATURE     1
#define SET_FEATURE       3
#define SET_ADDRESS       5
#define DESCRIBE          6
#define GET_CONFIGURATION 8
#define SET_CONFIGURATION 9
#define GET_INTERFACE     10
#define SET_INTERFACE     11

#define ABOUT_ENDPOINT    2

static int is_stalled(int address)
{
    int n = address & 0x0F;
    return address & 0x80 ? (ENDPOINT(n) & SEND_STATUS) == (STALL & SEND_STATUS)
                          : (ENDPOINT(n) & GET_STATUS) == (STALL & GET_STATUS);
}

static void set_stall(int address, int is_on)
{
    int n = address & 0x0F;

    if (n == 0) {
        return;
    }
    if (address & 0x80) {
        change(n, SEND_STATUS | SEND_TOGGLE, is_on ? STALL : WAIT);
    } else {
        has_packet &= ~(1 << n);
        change(n, GET_STATUS | GET_TOGGLE, is_on ? STALL : VALID);
    }
}

static int do_standard(void)
{
    int is_endpoint = (request.type & 0x1F) == ABOUT_ENDPOINT;

    switch (request.what) {
    case STATUS_OF:
        answer[0] = is_endpoint && is_stalled(request.index);
        answer[1] = 0;
        return start_answer(answer, 2);
    case CLEAR_FEATURE:
    case SET_FEATURE:
        if (!is_endpoint) {
            return 0;
        }
        set_stall(request.index, request.what == SET_FEATURE);
        return say_ok();
    case SET_ADDRESS:
        new_address = request.value & 0x7F;
        return say_ok();
    case DESCRIBE:
        return describe();
    case GET_CONFIGURATION:
        answer[0] = configuration;
        return start_answer(answer, 1);
    case SET_CONFIGURATION:
        if (request.value > 1) {
            return 0;
        }
        configuration = request.value;
        if (configuration) {
            open_all();
        }
        return say_ok();
    case GET_INTERFACE:
        answer[0] = 0;
        return start_answer(answer, 1);
    case SET_INTERFACE:
        return request.value == 0 && say_ok();
    }
    return 0;
}
// end snippet standard

// start snippet control
static int do_special(const uint8_t *data)
{
    if (request.type & 0x80) {
        int count = device->ask(&request, answer);
        return count >= 0 && start_answer(answer, count);
    }
    return device->tell(&request, data) && say_ok();
}

static void on_request(void)
{
    get(0, (uint8_t *)&request);
    left = 0;
    needs_empty = 0;
    new_address = 0;

    int is_standard = (request.type & 0x60) == 0;
    int brings_data = !(request.type & 0x80) && request.length > 0;
    int worked = is_standard ? do_standard() : brings_data || do_special(answer);

    if (!worked) {
        change(0, SEND_STATUS, STALL);
    }
    change(0, GET_STATUS, worked ? VALID : STALL);
}

static void on_data(void)
{
    uint8_t data[USB_PACKET];
    int count = get(0, data);

    if (count > 0 && !do_special(data)) {
        change(0, SEND_STATUS, STALL);
    }
    change(0, GET_STATUS, VALID);
}

static void on_sent(void)
{
    if (new_address) {
        ADDRESS = 0x80 | new_address;
        new_address = 0;
    }
    if (left > 0 || needs_empty) {
        send_next();
    }
}
// end snippet control

// start snippet interrupt
static void on_transfer(void)
{
    int n = EVENTS & 0x0F;
    uint16_t now = ENDPOINT(n);

    if (now & SENT) {
        ENDPOINT(n) = (now & KEEP) | RECEIVED;
        if (n == 0) {
            on_sent();
        }
    }
    if (now & RECEIVED) {
        ENDPOINT(n) = (now & KEEP) | SENT;
        if (n != 0) {
            has_packet |= 1 << n;
        } else if (now & IS_REQUEST) {
            on_request();
        } else {
            on_data();
        }
    }
}

static void on_reset(void)
{
    configuration = 0;
    has_packet = 0;
    device->forget();
    TABLE = 0;
    free_place = FIRST_FREE;
    open_endpoint(0, 0);
    ADDRESS = 0x80;
}

void USB_LP_CAN1_RX0_IRQHandler(void)
{
    uint16_t events = EVENTS;

    if (events & RESET_EVENT) {
        EVENTS = (uint16_t)~RESET_EVENT;
        on_reset();
        return;
    }
    if (events & SLEEP) {
        EVENTS = (uint16_t)~SLEEP;
        is_awake = 0;
    }
    if (events & TICK) {
        EVENTS = (uint16_t)~TICK;
        is_awake = 1;
    }
    while (EVENTS & TRANSFER) {
        on_transfer();
    }
}
// end snippet interrupt

// start snippet use
int USB_is_connected(void)
{
    return configuration && is_awake;
}

int USB_can_send(int number)
{
    return USB_is_connected() && (ENDPOINT(number) & SEND_STATUS) == (WAIT & SEND_STATUS);
}

void USB_Send(int number, const void *data, int count)
{
    __disable_irq();
    if (USB_can_send(number)) {
        put(number, data, count);
    }
    __enable_irq();
}

void USB_Refuse(int number)
{
    __disable_irq();
    change(number, SEND_STATUS, STALL);
    __enable_irq();
}

int USB_Receive(int number, void *data)
{
    int count = 0;

    __disable_irq();
    if (has_packet & 1 << number) {
        count = get(number, data);
        has_packet &= ~(1 << number);
        change(number, GET_STATUS, VALID);
    }
    __enable_irq();
    return count;
}
// end snippet use

// start snippet start
static void pull_the_plug(void)
{
    GPIO_InitTypeDef pin;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    pin.GPIO_Pin   = GPIO_Pin_12;
    pin.GPIO_Mode  = GPIO_Mode_Out_PP;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_ResetBits(GPIOA, GPIO_Pin_12);
    GPIO_Init(GPIOA, &pin);
    delay_ms(100);
    pin.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &pin);
}

void USB_Start(const usb_device *me)
{
    device = me;
    pull_the_plug();

    RCC_USBCLKConfig(RCC_USBCLKSource_PLLCLK_1Div5);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USB, ENABLE);
    CONTROL = 1;
    delay_us(10);
    CONTROL = 0;
    EVENTS = 0;
    CONTROL = TRANSFER | RESET_EVENT | SLEEP | TICK;

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 1;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}
// end snippet start
