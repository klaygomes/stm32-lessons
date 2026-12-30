#include <stdio.h>
#include <string.h>

#include "bigfont.h"
#include "led.h"
#include "storage.h"
#include "usart.h"
#include "utf8.h"

// start snippet banner
#define SIZE      16
#define PER_LINE  5

static int is_dot(const uint8_t *dots, int x, int y)
{
    return (dots[2 * x + y / 8] >> (7 - y % 8)) & 1;
}

static void print_banner(uint8_t letters[][DOTS_SIZE], int count)
{
    static const char *const blocks[] = {" ", "▀", "▄", "█"};

    for (int y = 0; y < SIZE; y += 2) {
        for (int i = 0; i < count; i++) {
            for (int x = 0; x < SIZE; x++) {
                int upper = is_dot(letters[i], x, y);
                int lower = is_dot(letters[i], x, y + 1);
                printf("%s", blocks[upper + 2 * lower]);
            }
        }
        printf("\r\n");
    }
}
// end snippet banner

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Storage_Init();

    if (!BigFont_is_there()) {
        printf("There are no letters in your flash chip.\r\n");
        while (1) {
        }
    }
    printf("Type something, in any language you like!\r\n");

    while (1) {
        if (!line_is_ready) {
            continue;
        }

        const char *text = line;
        while (*text) {
            uint8_t letters[PER_LINE][DOTS_SIZE];
            int count = 0;

            while (*text && count < PER_LINE) {
                uint32_t letter = next_letter(&text);
                if (!BigFont_Find(letter, letters[count])) {
                    memset(letters[count], 0xFF, DOTS_SIZE);
                }
                count++;
            }
            print_banner(letters, count);
        }
        LED0 = !LED0;
        line_is_ready = 0;
    }
}
// end snippet main
