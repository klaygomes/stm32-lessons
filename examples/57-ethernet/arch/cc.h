#ifndef ARCH_CC_H
#define ARCH_CC_H

#include <stdio.h>
#include <stdlib.h>

#define LWIP_PLATFORM_DIAG(message)    do { printf message; } while (0)
#define LWIP_PLATFORM_ASSERT(message)  printf("lwIP: %s\r\n", message)
#define LWIP_RAND()                    ((u32_t)rand())

#endif
