#ifndef MAILBOX_H
#define MAILBOX_H

#include <stdint.h>

#define MAILBOX_SIZE (48 * 1024)

extern uint8_t mailbox[MAILBOX_SIZE];

int Mailbox_has_news(void);
uint32_t Mailbox_Size(void);
void Mailbox_Forget(void);

#endif
