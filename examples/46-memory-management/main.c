#include <stddef.h>
#include <stdio.h>

#include "extra.h"
#include "key.h"
#include "led.h"
#include "pool.h"
#include "usart.h"

// start snippet pools
#define INTERNAL_BLOCKS  64
#define EXTERNAL_BLOCKS  64

static uint8_t internal_memory[INTERNAL_BLOCKS * 256] __attribute__((aligned(4)));
static uint16_t internal_list[INTERNAL_BLOCKS];
static IN_EXTRA_MEMORY uint8_t external_memory[EXTERNAL_BLOCKS * 16384];
static uint16_t external_list[EXTERNAL_BLOCKS];

static const pool internal = {internal_memory, internal_list, 256, INTERNAL_BLOCKS};
static const pool external  = {external_memory, external_list, 16384, EXTERNAL_BLOCKS};
// end snippet pools

// start snippet show
static void show(const char *name, const pool *p)
{
    printf("%-8s", name);
    for (int block = 0; block < p->block_count; block++) {
        printf(p->list[block] ? "#" : ".");
    }
    printf(" %d%%\r\n", 100 * pool_used(p) / p->block_count);
}
// end snippet show

// start snippet main
#define MOST_PIECES 32

int main(void)
{
    const pool *current = &internal;
    const pool *taken_from[MOST_PIECES];
    void *pieces[MOST_PIECES];
    int count = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    Extra_Init();
    pool_clear(&internal);
    pool_clear(&external);

    while (1) {
        int key = KEY_Scan(0);

        if (key == KEY_UP_PRESSED && count < MOST_PIECES) {
            void *piece = pool_take(current, 5 * current->block_size);
            if (piece == NULL) {
                printf("Sorry, there's no room for that.\r\n");
            } else {
                taken_from[count] = current;
                pieces[count] = piece;
                count++;
            }
        }
        if (key == KEY1_PRESSED && count > 0) {
            count--;
            pool_give_back(taken_from[count], pieces[count]);
        }
        if (key == KEY0_PRESSED) {
            current = current == &internal ? &external : &internal;
        }
        if (key != NO_KEY) {
            LED0 = !LED0;
            show("kitchen", &internal);
            show("pantry", &external);
        }
    }
}
// end snippet main
