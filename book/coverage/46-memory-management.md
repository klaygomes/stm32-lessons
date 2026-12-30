# Coverage: chapter 46

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 660 | Chapter 46 is called "Memory management experiment" | todo | |
| 660 | The last chapter added 1 MB of external SRAM to the 64 KB inside; so much memory needs a way to be managed, like C's malloc and free | todo | |
| 660 | This chapter presents one simple method: block memory management | todo | |
| 660 | What the program does: KEY_UP allocates, KEY1 frees, KEY0 picks internal or external memory; usage shown on the TFTLCD and serial port 1; DS0 blinks | todo | |
| 660 | Reading: the external SRAM chapter | todo | |
| 660 | Chapter map: 46.1 introduction, 46.2 hardware, 46.3 software, 46.4 results | todo | |
| 661 | Memory management: allocating and using memory while software runs; the aim is fast, efficient allocation and timely release | todo | |
| 661 | There are many implementations, all providing something like malloc (request) and free (release) | todo | |
| 661 | Figure: a memory pool of blocks 1 to n, each paired with an entry 1 to n of a management table; an arrow shows the allocation direction from n towards 1; malloc and free act on both | todo | |
| 661 | The pool is split into n blocks; the table says whether each block is in use | todo | |
| 661 | A table entry of 0 means free; non-zero means used, and the number is how many contiguous blocks that allocation took | todo | |
| 661 | Allocation searches from the far end of the pool; after initialization the whole table is zero | todo | |
| 661-662 | Allocation: work out the m blocks needed, search downward from entry n for m contiguous free entries, set all m to m, return that block's address to p | todo | |
| 662 | If no run of m free blocks is found, malloc returns NULL: the allocation failed | todo | |
| 662 | Release: free finds the block for p, reads m from its table entry and clears those m entries | todo | |
| 662 | Pointer to further reading: search online for more about memory management | todo | |
| 662 | Hardware used: DS0, KEY_UP, KEY1 and KEY0, serial port 1, TFTLCD, external SRAM (the list says SDRAM); circuits covered in earlier chapters | todo | |
| 662 | Role of each part: DS0 shows the system runs, KEY_UP allocates, KEY1 frees, KEY0 picks the memory, serial and LCD show the choice and usage | todo | |
| 662-663 | Program outline: init pools, mymalloc, myfree, usage rate, main | todo | |
| 663 | Project 38 adds a Malloc group with malloc.c (the driver); add the header include path; only the key functions are shown | todo | |
| 663 | Code: my_mem_init(memx): clear the management table (memtblsize*4 bytes) and set the ready flag | todo | |
| 663 | Explanation: memx picks SRAMIN or SRAMEX; the text says table and pool are cleared; the control struct is declared in malloc.h | todo | |
| 663-664 | Code: my_mem_set(s, c, num): write the byte c into num bytes | todo | |
| 664 | Code: mymalloc(memx, size): call my_mem_malloc; return NULL on 0xFFFFFFFF, else the pool base plus the offset | todo | |
| 664 | Explanation: memx picks the pool, size is in bytes, the result is the first address; membase in the struct holds each pool's start | todo | |
| 664 | Code: internal pool: a 32-byte aligned array mem1base[MEM1_MAX_SIZE], placed by the toolchain | todo | |
| 664 | Code: external pool: a 32-byte aligned array mem2base[MEM2_MAX_SIZE] placed at 0x68000000 with __attribute__((at())) | todo | |
| 664 | Two pools because the two memory areas have different addresses; external SRAM spans 1024 KB from 0x68000000 | todo | |
| 664 | Pool sizes are macros in malloc.h; 32-byte alignment suits varied uses; see malloc.c and malloc.h for the full definitions | todo | |
| 664-665 | Code: my_mem_malloc: init if needed; size 0 returns 0xFFFFFFFF; round size up to whole blocks | todo | |
| 665 | Code: my_mem_malloc: scan the table from the last entry down, counting contiguous free entries; on reaching the count, mark them with it and return offset times block size, else 0xFFFFFFFF | todo | |
| 665 | Note: this is the internal function; to allocate, call mymalloc | todo | |
| 665-666 | Code: myfree(memx, paddr): ignore NULL, turn the address into an offset, call my_mem_free | todo | |
| 666 | Code: my_mem_free: init if needed and return 1; offset inside the pool: clear as many entries as the first one says and return 0; outside: return 2 | todo | |
| 666 | Explanation: freeing amounts to clearing the blocks and the table | todo | |
| 666-667 | Code: my_mem_perused(memx): count non-zero entries, return used*100 / table size | todo | |
| 667 | Explanation: the usage rate is an integer from 0 to 100 | todo | |
| 667-668 | Code: main setup: SysTick, priority group 2, LED, USART at 115200, LCD, keys, FSMC SRAM, init both pools, titles and key help on screen | todo | |
| 668-669 | Code: main loop: KEY_UP allocates 2 KB and prints success, KEY1 frees p and nulls it, KEY0 toggles the pool and shows its name | todo | |
| 668-669 | Code: main loop: show both usage rates; every 20 passes of 10 ms toggle DS0 and print both rates | todo | |
| 669 | Explanation of main; DS0 blinks at 200 ms intervals | todo | |
| 669 | Warning: allocating repeatedly into one pointer without freeing is a memory leak and can use up all memory; always free what you finish with | todo | |
| 669 | Result: DS0 blinks to show the program runs | todo | |
| 669 | Figure: photo of the LCD showing titles, key help, the selected pool, SRAMIN used 5% and SRAMEX used 0% | todo | |
| 669 | Result: usage starts at 0%; one KEY_UP takes internal usage to 5% and further presses keep raising it | todo | |
| 669-670 | Result: KEY1 lowers usage by 5% once, further presses do nothing: that is the leak | todo | |
| 670 | Result: KEY0 switches the pool, shown as SRAMIN or SRAMEX on the LCD | todo | |
| 670 | Homework: heading present but no task is given | todo | |
