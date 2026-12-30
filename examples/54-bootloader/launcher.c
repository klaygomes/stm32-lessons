#include "launcher.h"
#include "stm32f10x.h"

// start snippet check
typedef struct {
    uint32_t stack_top;
    uint32_t first_function;
} program_start;

int Launcher_is_program(uint32_t place, uint32_t size)
{
    const program_start *start = (const program_start *)place;

    return start->stack_top > 0x20000000 && start->stack_top <= 0x20010000
        && start->stack_top % 4 == 0
        && start->first_function > place && start->first_function < place + size
        && start->first_function % 2 == 1;
}
// end snippet check

// start snippet copy
#define PAGE_SIZE 2048

int Launcher_Copy(uint32_t place, const uint8_t *program, uint32_t size)
{
    int worked = 1;

    FLASH_Unlock();
    for (uint32_t at = 0; at < size && worked; at += 2) {
        uint16_t pair = program[at] | program[at + 1] << 8;

        if (at % PAGE_SIZE == 0) {
            FLASH_ErasePage(place + at);
        }
        FLASH_ProgramHalfWord(place + at, pair);
        worked = *(volatile uint16_t *)(place + at) == pair;
    }
    FLASH_Lock();
    return worked;
}
// end snippet copy

// start snippet start
void Launcher_Start(uint32_t place)
{
    const program_start *start = (const program_start *)place;

    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET) {
    }
    NVIC_DisableIRQ(USART1_IRQn);
    USART_DeInit(USART1);

    __asm volatile("msr msp, %0 \n bx %1" : : "r"(start->stack_top), "r"(start->first_function));
}
// end snippet start
