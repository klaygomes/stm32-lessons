#ifndef LWIPOPTS_H
#define LWIPOPTS_H

#define NO_SYS                    1
#define SYS_LIGHTWEIGHT_PROT      0
#define LWIP_NETCONN              0
#define LWIP_SOCKET               0

#define LWIP_IPV4                 1
#define LWIP_IPV6                 0
#define LWIP_ICMP                 1
#define LWIP_UDP                  1
#define LWIP_TCP                  1
#define LWIP_DHCP                 1
#define LWIP_AUTOIP               1
#define LWIP_DHCP_AUTOIP_COOP     1
#define LWIP_DHCP_AUTOIP_COOP_TRIES 3
#define IP_REASSEMBLY             0
#define IP_FRAG                   0

#define MEM_ALIGNMENT             4
#define MEM_SIZE                  (8 * 1024)
#define PBUF_POOL_SIZE            12
#define PBUF_POOL_BUFSIZE         600
#define TCP_MSS                   1460
#define TCP_WND                   (2 * TCP_MSS)
#define TCP_SND_BUF               (2 * TCP_MSS)
#define MEMP_NUM_TCP_PCB          8
#define LWIP_TCP_KEEPALIVE        1

#define LWIP_NETIF_HOSTNAME       1
#define LWIP_NETIF_LINK_CALLBACK  0
#define LWIP_STATS                0

#endif
