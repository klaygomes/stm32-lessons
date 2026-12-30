#include <stdio.h>

#include "extra.h"
#include "led.h"
#include "usart.h"

// start snippet array
#define COUNT 1048576

static IN_EXTRA_MEMORY uint8_t is_crossed_out[COUNT];
// end snippet array

// start snippet test
static int test_memory(void)
{
    volatile uint32_t *words = (volatile uint32_t *)is_crossed_out;

    for (uint32_t i = 0; i < COUNT / 4; i++) {
        words[i] = i * 2654435761u;
    }
    for (uint32_t i = 0; i < COUNT / 4; i++) {
        if (words[i] != i * 2654435761u) {
            return i * 4 / 1024;
        }
    }
    return COUNT / 1024;
}
// end snippet test

// start snippet sieve
static int count_primes(void)
{
    int primes = 0;

    for (int number = 0; number < COUNT; number++) {
        is_crossed_out[number] = 0;
    }
    for (int number = 2; number < COUNT; number++) {
        if (is_crossed_out[number]) {
            continue;
        }
        primes++;
        for (int multiple = 2 * number; multiple < COUNT; multiple += number) {
            is_crossed_out[multiple] = 1;
        }
    }
    return primes;
}
// end snippet sieve

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    USART1_Init(115200);
    Extra_Init();

    printf("%d KB are fine.\r\n", test_memory());
    printf("Below %d, there are %d primes.\r\n", COUNT, count_primes());

    while (1) {
    }
}
// end snippet main
