#include <stdio.h>
#include <string.h>

#include "chat.h"

#include "lwip/tcp.h"
#include "lwip/udp.h"

// start snippet friend
static struct tcp_pcb *friend;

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
        friend = NULL;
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
    friend = NULL;
}

static void become_friends(struct tcp_pcb *somebody)
{
    friend = somebody;
    tcp_recv(friend, on_text);
    tcp_err(friend, on_error);
    ip_set_option(friend, SOF_KEEPALIVE);
    friend->keep_idle  = 10000;
    friend->keep_intvl = 5000;
    friend->keep_cnt   = 3;
    printf("Somebody is here: %s\r\n", ipaddr_ntoa(&friend->remote_ip));
    Chat_Say("Hello from the board!");
}
// end snippet friend

// start snippet server
static err_t on_friend(void *nothing, struct tcp_pcb *somebody, err_t error)
{
    (void)nothing;
    if (error != ERR_OK || somebody == NULL) {
        return ERR_VAL;
    }
    if (friend != NULL) {
        tcp_abort(somebody);
        return ERR_ABRT;
    }
    become_friends(somebody);
    return ERR_OK;
}
// end snippet server

// start snippet client
#define THEIR_DOOR 8087

static err_t on_answer(void *nothing, struct tcp_pcb *phone, err_t error)
{
    (void)nothing;
    (void)error;
    become_friends(phone);
    return ERR_OK;
}

void Chat_Call(const char *address)
{
    ip_addr_t place;

    if (friend != NULL || !ipaddr_aton(address, &place)) {
        printf("I can't call %s now.\r\n", address);
        return;
    }
    struct tcp_pcb *phone = tcp_new();
    if (phone == NULL) {
        return;
    }
    friend = phone;
    tcp_err(phone, on_error);
    if (tcp_connect(phone, &place, THEIR_DOOR, on_answer) != ERR_OK) {
        printf("I can't find the way to %s.\r\n", address);
        friend = NULL;
        tcp_err(phone, NULL);
        tcp_abort(phone);
    }
}
// end snippet client

// start snippet say
void Chat_Say(const char *text)
{
    if (friend == NULL) {
        printf("Nobody is here.\r\n");
        return;
    }
    tcp_write(friend, text, strlen(text), TCP_WRITE_FLAG_COPY | TCP_WRITE_FLAG_MORE);
    tcp_write(friend, "\r\n", 2, TCP_WRITE_FLAG_COPY);
    tcp_output(friend);
}
// end snippet say

// start snippet postcard
#define POSTCARD_DOOR 8089

static void on_postcard(void *nothing, struct udp_pcb *box, struct pbuf *text,
                        const ip_addr_t *from, u16_t door)
{
    (void)nothing;
    show(text);
    udp_sendto(box, text, from, door);
    pbuf_free(text);
}
// end snippet postcard

// start snippet start
#define CHAT_DOOR 8088

int Chat_Start(void)
{
    struct udp_pcb *box = udp_new();
    struct tcp_pcb *door = tcp_new();

    if (box == NULL || door == NULL
        || udp_bind(box, IP_ADDR_ANY, POSTCARD_DOOR) != ERR_OK
        || tcp_bind(door, IP_ADDR_ANY, CHAT_DOOR) != ERR_OK) {
        return 0;
    }
    udp_recv(box, on_postcard, NULL);
    door = tcp_listen(door);
    tcp_accept(door, on_friend);
    return door != NULL;
}
// end snippet start
