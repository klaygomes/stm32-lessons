#ifndef USB_H
#define USB_H

#include <stdint.h>

#define USB_PACKET 64

// start snippet request
typedef struct {
    uint8_t type;
    uint8_t what;
    uint16_t value;
    uint16_t index;
    uint16_t length;
} usb_request;
// end snippet request

// start snippet device
typedef struct {
    const uint8_t *device;
    const uint8_t *configuration;
    const char *const *names;
    int name_count;
    int (*ask)(const usb_request *request, uint8_t *answer);
    int (*tell)(const usb_request *request, const uint8_t *data);
    void (*forget)(void);
} usb_device;
// end snippet device

void USB_Start(const usb_device *me);
int USB_is_connected(void);
int USB_can_send(int number);
void USB_Send(int number, const void *data, int count);
void USB_Refuse(int number);
int USB_Receive(int number, void *data);

#endif
