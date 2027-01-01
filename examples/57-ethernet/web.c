#include <stdio.h>
#include <string.h>

#include "led.h"
#include "temperature.h"
#include "web.h"

#include "lwip/sys.h"
#include "lwip/tcp.h"

// start snippet page
static const char page[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html; charset=utf-8\r\n"
    "Connection: close\r\n"
    "\r\n"
    "<!DOCTYPE html><meta name=viewport content='width=device-width'>"
    "<title>My board</title>"
    "<style>body{font:1.5rem sans-serif;text-align:center;background:#eee6f5}"
    "a{display:inline-block;margin:.5rem;padding:1rem 2rem;border-radius:1rem;"
    "background:#4a0e7a;color:#fad30b;text-decoration:none}</style>"
    "<h1>Hello from the board!</h1>"
    "<p>It's %d.%d °C inside of my chip.</p>"
    "<p><a href='/0'>DS0 is %s</a> <a href='/1'>DS1 is %s</a></p>"
    "<p>I've been awake for %lu seconds.</p>";
// end snippet page

// start snippet answer
static void obey(const char *path)
{
    if (path[1] == '0') {
        LED0 = !LED0;
    } else if (path[1] == '1') {
        LED1 = !LED1;
    }
}

static void answer(struct tcp_pcb *visitor)
{
    static char text[sizeof(page) + 40];
    int tenths = Temperature_Read() * 10;

    int length = snprintf(text, sizeof(text), page, tenths / 10, tenths % 10,
                          LED0 ? "off" : "on", LED1 ? "off" : "on", (unsigned long)sys_now() / 1000);
    tcp_write(visitor, text, length, TCP_WRITE_FLAG_COPY);
}
// end snippet answer

// start snippet visit
#define PATIENCE 10

static err_t on_text(void *nothing, struct tcp_pcb *visitor, struct pbuf *text, err_t error)
{
    char start[8] = "";
    (void)nothing;
    (void)error;

    if (text != NULL) {
        tcp_recved(visitor, text->tot_len);
        pbuf_copy_partial(text, start, sizeof(start) - 1, 0);
        pbuf_free(text);
        if (strncmp(start, "GET /", 5) == 0) {
            obey(start + 4);
            answer(visitor);
        }
    }

    tcp_recv(visitor, NULL);
    tcp_poll(visitor, NULL, 0);
    if (tcp_close(visitor) != ERR_OK) {
        tcp_abort(visitor);
        return ERR_ABRT;
    }
    return ERR_OK;
}

static err_t on_silence(void *nothing, struct tcp_pcb *visitor)
{
    (void)nothing;
    tcp_abort(visitor);
    return ERR_ABRT;
}

static err_t on_visit(void *nothing, struct tcp_pcb *visitor, err_t error)
{
    (void)nothing;
    if (error != ERR_OK || visitor == NULL) {
        return ERR_VAL;
    }
    tcp_recv(visitor, on_text);
    tcp_poll(visitor, on_silence, PATIENCE);
    return ERR_OK;
}
// end snippet visit

// start snippet start
#define WEB_PORT 80

int Web_Start(void)
{
    struct tcp_pcb *listener = tcp_new();

    if (listener == NULL || tcp_bind(listener, IP_ADDR_ANY, WEB_PORT) != ERR_OK) {
        return 0;
    }
    listener = tcp_listen(listener);
    tcp_accept(listener, on_visit);
    return listener != NULL;
}
// end snippet start
