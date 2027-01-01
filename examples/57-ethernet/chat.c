#include <stdio.h>
#include <string.h>

#include "chat.h"

#include "lwip/tcp.h"
#include "lwip/udp.h"

// start snippet peer
static struct tcp_pcb *peer;

static void show(struct pbuf *text)
{
    char part[100];
    int count = pbuf_copy_partial(text, part, sizeof(part) - 1, 0);

    part[count] = 0;
    printf("> %s\r\n", part);
}

static err_t on_text(void *nothing, struct tcp_pcb *from, struct pbuf *text, err_t error)
{
    (void)nothing;
    (void)error;

    if (text == NULL) {
        printf("They've hung up.\r\n");
        peer = NULL;
        tcp_recv(from, NULL);
        tcp_err(from, NULL);
        if (tcp_close(from) != ERR_OK) {
            tcp_abort(from);
            return ERR_ABRT;
        }
        return ERR_OK;
    }
    show(text);
    tcp_recved(from, text->tot_len);
    pbuf_free(text);
    return ERR_OK;
}

static void on_error(void *nothing, err_t error)
{
    (void)nothing;
    printf("The line is dead (%d).\r\n", error);
    peer = NULL;
}

static void take_peer(struct tcp_pcb *somebody)
{
    peer = somebody;
    tcp_recv(peer, on_text);
    tcp_err(peer, on_error);
    ip_set_option(peer, SOF_KEEPALIVE);
    peer->keep_idle  = 10000;
    peer->keep_intvl = 5000;
    peer->keep_cnt   = 3;
    printf("Somebody is here: %s\r\n", ipaddr_ntoa(&peer->remote_ip));
    Chat_Say("Hello from the board!");
}
// end snippet peer

// start snippet server
static err_t on_client(void *nothing, struct tcp_pcb *somebody, err_t error)
{
    (void)nothing;
    if (error != ERR_OK || somebody == NULL) {
        return ERR_VAL;
    }
    if (peer != NULL) {
        tcp_abort(somebody);
        return ERR_ABRT;
    }
    take_peer(somebody);
    return ERR_OK;
}
// end snippet server

// start snippet client
#define THEIR_PORT 8087

static err_t on_answer(void *nothing, struct tcp_pcb *connection, err_t error)
{
    (void)nothing;
    (void)error;
    take_peer(connection);
    return ERR_OK;
}

void Chat_Call(const char *address)
{
    ip_addr_t place;

    if (peer != NULL || !ipaddr_aton(address, &place)) {
        printf("I can't call %s now.\r\n", address);
        return;
    }
    struct tcp_pcb *connection = tcp_new();
    if (connection == NULL) {
        return;
    }
    peer = connection;
    tcp_err(connection, on_error);
    if (tcp_connect(connection, &place, THEIR_PORT, on_answer) != ERR_OK) {
        printf("I can't find the way to %s.\r\n", address);
        peer = NULL;
        tcp_err(connection, NULL);
        tcp_abort(connection);
    }
}
// end snippet client

// start snippet say
void Chat_Say(const char *text)
{
    if (peer == NULL) {
        printf("Nobody is here.\r\n");
        return;
    }
    tcp_write(peer, text, strlen(text), TCP_WRITE_FLAG_COPY | TCP_WRITE_FLAG_MORE);
    tcp_write(peer, "\r\n", 2, TCP_WRITE_FLAG_COPY);
    tcp_output(peer);
}
// end snippet say

// start snippet datagram
#define UDP_PORT 8089

static void on_datagram(void *nothing, struct udp_pcb *udp, struct pbuf *text,
                        const ip_addr_t *from, u16_t port)
{
    (void)nothing;
    show(text);
    udp_sendto(udp, text, from, port);
    pbuf_free(text);
}
// end snippet datagram

// start snippet start
#define CHAT_PORT 8088

int Chat_Start(void)
{
    struct udp_pcb *udp = udp_new();
    struct tcp_pcb *listener = tcp_new();

    if (udp == NULL || listener == NULL
        || udp_bind(udp, IP_ADDR_ANY, UDP_PORT) != ERR_OK
        || tcp_bind(listener, IP_ADDR_ANY, CHAT_PORT) != ERR_OK) {
        return 0;
    }
    udp_recv(udp, on_datagram, NULL);
    listener = tcp_listen(listener);
    tcp_accept(listener, on_client);
    return listener != NULL;
}
// end snippet start
