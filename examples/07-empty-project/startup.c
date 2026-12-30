// start snippet names
extern unsigned int _data_start, _data_end, _data_load;
extern unsigned int _bss_start, _bss_end, _stack_top;

int main(void);
// end snippet names

// start snippet reset
void Reset_Handler(void)
{
    unsigned int *from = &_data_load;

    for (unsigned int *to = &_data_start; to < &_data_end; ) {
        *to++ = *from++;
    }
    for (unsigned int *to = &_bss_start; to < &_bss_end; ) {
        *to++ = 0;
    }

    main();
    while (1) {
    }
}
// end snippet reset

// start snippet vectors
static void Default_Handler(void)
{
    while (1) {
    }
}

__attribute__((section(".vectors"), used))
static const void *const vectors[16] = {
    &_stack_top,
    Reset_Handler,
    Default_Handler, /* NMI */
    Default_Handler, /* HardFault */
    Default_Handler, /* MemManage */
    Default_Handler, /* BusFault */
    Default_Handler, /* UsageFault */
    0, 0, 0, 0,
    Default_Handler, /* SVCall */
    Default_Handler, /* DebugMonitor */
    0,
    Default_Handler, /* PendSV */
    Default_Handler, /* SysTick */
};
// end snippet vectors
