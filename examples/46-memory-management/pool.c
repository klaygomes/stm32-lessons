#include <stddef.h>

#include "pool.h"

// start snippet clear
void pool_clear(const pool *p)
{
    for (int block = 0; block < p->block_count; block++) {
        p->list[block] = 0;
    }
}
// end snippet clear

// start snippet take
void *pool_take(const pool *p, int bytes)
{
    int needed = (bytes + p->block_size - 1) / p->block_size;
    int free_in_a_row = 0;

    if (bytes <= 0) {
        return NULL;
    }
    for (int block = 0; block < p->block_count; block++) {
        free_in_a_row = p->list[block] == 0 ? free_in_a_row + 1 : 0;

        if (free_in_a_row == needed) {
            int first = block - needed + 1;
            for (int i = first; i <= block; i++) {
                p->list[i] = needed;
            }
            return p->memory + first * p->block_size;
        }
    }
    return NULL;
}
// end snippet take

// start snippet give
void pool_give_back(const pool *p, void *memory)
{
    if (memory == NULL) {
        return;
    }

    int first = ((uint8_t *)memory - p->memory) / p->block_size;
    int count = p->list[first];

    for (int i = first; i < first + count; i++) {
        p->list[i] = 0;
    }
}
// end snippet give

// start snippet used
int pool_used(const pool *p)
{
    int used = 0;

    for (int block = 0; block < p->block_count; block++) {
        used += p->list[block] != 0;
    }
    return used;
}
// end snippet used
