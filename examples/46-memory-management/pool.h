#ifndef POOL_H
#define POOL_H

#include <stdint.h>

typedef struct {
    uint8_t *memory;
    uint16_t *list;
    int block_size;
    int block_count;
} pool;

void pool_clear(const pool *p);
void *pool_take(const pool *p, int bytes);
void pool_give_back(const pool *p, void *memory);
int pool_used(const pool *p);

#endif
