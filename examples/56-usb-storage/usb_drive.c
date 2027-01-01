#include <string.h>

#include "disks.h"
#include "stm32f10x.h"
#include "usb.h"
#include "usb_drive.h"

// start snippet device
#define TO_COMPUTER    1
#define FROM_COMPUTER  2

static const uint8_t device[] = {
    18, 1, 0x00, 0x02,
    0, 0, 0, USB_PACKET,
    0x09, 0x12, 0x02, 0x00, 0x00, 0x01,
    1, 2, 3,
    1,
};

static const char *const names[] = {"STM32 lessons", "Pretend USB drive", "000000000001"};

static const uint8_t configuration[] = {
    9, 2, 32, 0, 1, 1, 0, 0x80, 250,

    9, 4, 0, 0, 2, 8, 6, 0x50, 0,
    7, 5, 0x80 | TO_COMPUTER, 2, USB_PACKET, 0, 0,
    7, 5, FROM_COMPUTER, 2, USB_PACKET, 0, 0,
};
// end snippet device

// start snippet special
#define HOW_MANY_DISKS  0xFE
#define START_OVER      0xFF

static volatile int must_stop;

static int ask(const usb_request *request, uint8_t *answer)
{
    if (request->what != HOW_MANY_DISKS) {
        return -1;
    }
    answer[0] = Disks_Count() - 1;
    return 1;
}

static int tell(const usb_request *request, const uint8_t *data)
{
    (void)data;
    must_stop = request->what == START_OVER;
    return must_stop;
}

static uint8_t is_ejected;

static void forget(void)
{
    must_stop = 1;
    is_ejected = 0;
}
// end snippet special

// start snippet order
#define ORDER_SIZE   31
#define ORDER_MARK   0x43425355
#define ANSWER_MARK  0x53425355
#define FOR_COMPUTER 0x80

typedef struct __attribute__((packed)) {
    uint32_t mark;
    uint32_t number;
    uint32_t length;
    uint8_t direction;
    uint8_t disk;
    uint8_t command_size;
    uint8_t command[16];
} order;

typedef struct __attribute__((packed)) {
    uint32_t mark;
    uint32_t number;
    uint32_t left;
    uint8_t has_failed;
} report;
// end snippet order

// start snippet send
static order now;
static uint32_t left;

static int wait_for_endpoint(void)
{
    do {
        if (!USB_is_connected() || must_stop) {
            return 0;
        }
    } while (!USB_can_send(TO_COMPUTER));
    return 1;
}

static void give(const void *data, int count)
{
    __disable_irq();
    if (!must_stop) {
        USB_Send(TO_COMPUTER, data, count);
    }
    __enable_irq();
}

static int send(const void *data, uint32_t count)
{
    const uint8_t *bytes = data;

    if (count > left) {
        count = left;
    }
    left -= count;
    while (count > 0) {
        uint32_t size = count < USB_PACKET ? count : USB_PACKET;
        if (!wait_for_endpoint()) {
            return 0;
        }
        give(bytes, size);
        bytes += size;
        count -= size;
    }
    return 1;
}
// end snippet send

// start snippet fetch
static int fetch(uint8_t *data, uint32_t count)
{
    uint8_t packet[USB_PACKET];
    uint32_t got = 0;

    while (got < count) {
        int size = USB_Receive(FROM_COMPUTER, packet);
        if (!USB_is_connected() || must_stop) {
            return 0;
        }
        if (size > (int)(count - got)) {
            size = count - got;
        }
        memcpy(data + got, packet, size);
        got += size;
    }
    left -= count;
    return 1;
}
// end snippet fetch

// start snippet complain
#define NOT_THERE    0x023A
#define BAD_READ     0x0311
#define BAD_WRITE    0x030C
#define NO_IDEA      0x0520
#define TOO_FAR      0x0521

static int problem;

static int complain(int what)
{
    problem = what;
    return 0;
}
// end snippet complain

// start snippet big
static uint32_t big_number(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] << 24 | bytes[1] << 16 | bytes[2] << 8 | bytes[3];
}

static void put_big(uint8_t *bytes, uint32_t number)
{
    bytes[0] = number >> 24;
    bytes[1] = number >> 16;
    bytes[2] = number >> 8;
    bytes[3] = number;
}
// end snippet big

// start snippet sectors
static uint8_t sector[DISK_SECTOR];

static int is_inside(uint32_t first, uint32_t count)
{
    uint32_t size = Disk_Size(now.disk);
    return first < size && count <= size - first && count * DISK_SECTOR == now.length;
}

static int read_sectors(uint32_t first, uint32_t count)
{
    if (!is_inside(first, count) || !(now.direction & FOR_COMPUTER)) {
        return complain(TOO_FAR);
    }
    while (count--) {
        if (!Disk_Read(now.disk, first++, sector)) {
            return complain(BAD_READ);
        }
        if (!send(sector, DISK_SECTOR)) {
            return 0;
        }
    }
    return 1;
}

static int write_sectors(uint32_t first, uint32_t count)
{
    if (!is_inside(first, count) || now.direction & FOR_COMPUTER) {
        return complain(TOO_FAR);
    }
    while (count--) {
        if (!fetch(sector, DISK_SECTOR)) {
            return 0;
        }
        if (!Disk_Write(now.disk, first++, sector)) {
            return complain(BAD_WRITE);
        }
    }
    return 1;
}
// end snippet sectors

// start snippet describe
static int say_who(void)
{
    static const char card[] = "Lessons SD card         1.00";
    static const char flash[] = "Lessons Flash chip      1.00";
    uint8_t text[36] = {0, 0x80, 4, 2, 31};

    memcpy(text + 8, now.disk == 0 ? flash : card, 28);
    return send(text, sizeof(text));
}

static int say_size(int is_long)
{
    uint8_t text[12] = {0, 0, 0, 8};
    uint32_t size = Disk_Size(now.disk);

    if (is_long) {
        put_big(text + 4, size);
        put_big(text + 8, DISK_SECTOR);
        text[8] = 2;
        return send(text, 12);
    }
    put_big(text, size - 1);
    put_big(text + 4, DISK_SECTOR);
    return send(text, 8);
}

static int say_problem(void)
{
    uint8_t text[18] = {0x70, 0, problem >> 8, 0, 0, 0, 0, 10, 0, 0, 0, 0, problem & 0xFF};

    problem = 0;
    return send(text, sizeof(text));
}
// end snippet describe

// start snippet obey
#define WHAT_WENT_WRONG  0x03
#define WHO_ARE_YOU      0x12
#define EJECT            0x02

static int start_or_stop(void)
{
    Disks_Finish();
    if ((now.command[4] & 3) == EJECT) {
        is_ejected |= 1 << now.disk;
    }
    return 1;
}

static int obey(void)
{
    const uint8_t *command = now.command;
    uint32_t first = big_number(command + 2);
    uint32_t count = command[7] << 8 | command[8];
    static const uint8_t mode_short[4] = {3};
    static const uint8_t mode_long[8] = {0, 6};

    if (now.disk >= Disks_Count()) {
        return complain(NOT_THERE);
    }
    if (is_ejected & 1 << now.disk && command[0] != WHO_ARE_YOU && command[0] != WHAT_WENT_WRONG) {
        return complain(NOT_THERE);
    }
    switch (command[0]) {
    case 0x00: return 1;
    case WHAT_WENT_WRONG: return say_problem();
    case WHO_ARE_YOU: return command[1] & 1 ? complain(NO_IDEA) : say_who();
    case 0x1A: return send(mode_short, 4);
    case 0x5A: return send(mode_long, 8);
    case 0x23: return say_size(1);
    case 0x25: return say_size(0);
    case 0x28: return read_sectors(first, count);
    case 0x2A: return write_sectors(first, count);
    case 0x2F: return 1;
    case 0x1B: return start_or_stop();
    case 0x1E:
    case 0x35:
        Disks_Finish();
        return 1;
    }
    return complain(NO_IDEA);
}
// end snippet obey

// start snippet work
int Drive_Work(void)
{
    uint8_t packet[USB_PACKET];
    int count = USB_Receive(FROM_COMPUTER, packet);

    must_stop = 0;
    if (count != ORDER_SIZE) {
        return 0;
    }
    memcpy(&now, packet, sizeof(now));
    if (now.mark != ORDER_MARK) {
        return 0;
    }

    left = now.length;
    int worked = obey();
    uint32_t missing = left;

    while (left > 0 && !(now.direction & FOR_COMPUTER)) {
        if (!fetch(sector, left < DISK_SECTOR ? left : DISK_SECTOR)) {
            return 1;
        }
    }
    int is_last_full = (now.length - left) % USB_PACKET == 0;
    if (left > 0 && is_last_full && wait_for_endpoint()) {
        USB_Refuse(TO_COMPUTER);
    }

    report done = {ANSWER_MARK, now.number, missing, !worked};
    left = sizeof(done);
    send(&done, sizeof(done));
    return 1;
}
// end snippet work

// start snippet start
void Drive_Start(void)
{
    static const usb_device me = {
        device, configuration, names, 3, ask, tell, forget,
    };
    Disks_Init();
    USB_Start(&me);
}
// end snippet start
