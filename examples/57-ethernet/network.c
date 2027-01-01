#include <string.h>

#include "ethernet.h"
#include "network.h"
#include "timer.h"

#include "lwip/dhcp.h"
#include "lwip/etharp.h"
#include "lwip/init.h"
#include "lwip/netif.h"
#include "lwip/timeouts.h"

// start snippet clock
static volatile uint32_t ms;

void TIM4_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    ms++;
}

uint32_t sys_now(void)
{
    return ms;
}
// end snippet clock

// start snippet out
static uint8_t frame[FRAME_SIZE] __attribute__((aligned(4)));
static struct netif port;

static err_t give_to_chip(struct netif *netif, struct pbuf *packet)
{
    (void)netif;
    pbuf_copy_partial(packet, frame, packet->tot_len, 0);
    Ethernet_Send(frame, packet->tot_len);
    return ERR_OK;
}
// end snippet out

// start snippet receive
static void take_from_chip(void)
{
    int count;

    while ((count = Ethernet_Receive(frame)) > 0) {
        struct pbuf *packet = pbuf_alloc(PBUF_RAW, count, PBUF_POOL);
        if (packet == NULL) {
            return;
        }
        pbuf_take(packet, frame, count);
        if (port.input(packet, &port) != ERR_OK) {
            pbuf_free(packet);
        }
    }
}
// end snippet receive

// start snippet port
#define SERIAL_NUMBER ((const uint8_t *)0x1FFFF7E8)

static err_t prepare_port(struct netif *netif)
{
    netif->name[0]    = 'e';
    netif->name[1]    = 'n';
    netif->hostname   = "stm32-lessons";
    netif->mtu        = 1500;
    netif->hwaddr_len = 6;
    netif->flags      = NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP | NETIF_FLAG_ETHERNET;
    netif->output     = etharp_output;
    netif->linkoutput = give_to_chip;

    netif->hwaddr[0] = 0x02;
    for (int i = 0; i < 12; i++) {
        netif->hwaddr[1 + i % 5] ^= SERIAL_NUMBER[i];
    }
    return Ethernet_Init(netif->hwaddr) ? ERR_OK : ERR_IF;
}
// end snippet port

// start snippet init
int Network_Init(void)
{
    TIM4_Init(72, 1000);
    lwip_init();
    if (netif_add_noaddr(&port, NULL, prepare_port, netif_input) == NULL) {
        return 0;
    }
    srand(port.hwaddr[3] << 16 | port.hwaddr[4] << 8 | port.hwaddr[5]);
    netif_set_default(&port);
    netif_set_up(&port);
    return dhcp_start(&port) == ERR_OK;
}
// end snippet init

// start snippet work
#define LOOK_EVERY_MS 500

void Network_Work(void)
{
    static uint32_t last_look;

    take_from_chip();
    sys_check_timeouts();

    if (ms - last_look >= LOOK_EVERY_MS) {
        last_look = ms;
        int has_cable = Ethernet_has_cable();
        if (has_cable && !netif_is_link_up(&port)) {
            netif_set_link_up(&port);
        } else if (!has_cable && netif_is_link_up(&port)) {
            netif_set_link_down(&port);
        }
    }
}

const char *Network_Address(void)
{
    return ip4addr_ntoa(netif_ip4_addr(&port));
}
// end snippet work
