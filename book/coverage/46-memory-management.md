# Coverage: chapter 46

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 660 | Chapter 46 is called "Memory management experiment" | kept | The title, the introduction and Running a small hotel |
| 660 | The last chapter added 1 MB of external SRAM to the 64 KB inside; so much memory needs a way to be managed, like C's malloc and free | kept | The title, the introduction and Running a small hotel |
| 660 | This chapter presents one simple method: block memory management | kept | The title, the introduction and Running a small hotel |
| 660 | What the program does: KEY_UP allocates, KEY1 frees, KEY0 picks internal or external memory; usage shown on the TFTLCD and serial port 1; DS0 blinks | kept | Two pools |
| 660 | Reading: the external SRAM chapter | kept | The pool and its blocks, linked to 45 |
| 660 | Chapter map: 46.1 introduction, 46.2 hardware, 46.3 software, 46.4 results | dropped | Our page has its own contents list |
| 661 | Memory management: allocating and using memory while software runs; the aim is fast, efficient allocation and timely release | kept | The introduction |
| 661 | There are many implementations, all providing something like malloc (request) and free (release) | kept | The introduction |
| 661 | Figure: a memory pool of blocks 1 to n, each paired with an entry 1 to n of a management table; an arrow shows the allocation direction from n towards 1; malloc and free act on both | kept | Running a small hotel |
| 661 | The pool is split into n blocks; the table says whether each block is in use | kept | Running a small hotel |
| 661 | A table entry of 0 means free; non-zero means used, and the number is how many contiguous blocks that allocation took | kept | Running a small hotel |
| 661 | Allocation searches from the far end of the pool; after initialization the whole table is zero | kept | Running a small hotel, from the front; the list starts empty in The pool and its blocks |
| 661-662 | Allocation: work out the m blocks needed, search downward from entry n for m contiguous free entries, set all m to m, return that block's address to p | kept | Running a small hotel |
| 662 | If no run of m free blocks is found, malloc returns NULL: the allocation failed | kept | Running a small hotel |
| 662 | Release: free finds the block for p, reads m from its table entry and clears those m entries | kept | Running a small hotel |
| 662 | Pointer to further reading: search online for more about memory management | dropped | We tell what's needed here |
| 662 | Hardware used: DS0, KEY_UP, KEY1 and KEY0, serial port 1, TFTLCD, external SRAM (the list says SDRAM); circuits covered in earlier chapters | kept | Two pools |
| 662 | Role of each part: DS0 shows the system runs, KEY_UP allocates, KEY1 frees, KEY0 picks the memory, serial and LCD show the choice and usage | kept | Two pools |
| 662-663 | Program outline: init pools, mymalloc, myfree, usage rate, main | kept | The order of the sections |
| 663 | Project 38 adds a Malloc group with malloc.c (the driver); add the header include path; only the key functions are shown | kept | Two pools |
| 663 | Code: my_mem_init(memx): clear the management table (memtblsize*4 bytes) and set the ready flag | kept | The pool and its blocks |
| 663 | Explanation: memx picks SRAMIN or SRAMEX; the text says table and pool are cleared; the control struct is declared in malloc.h | kept | The pool and its blocks |
| 663-664 | Code: my_mem_set(s, c, num): write the byte c into num bytes | dropped | A loop of one line does it |
| 664 | Code: mymalloc(memx, size): call my_mem_malloc; return NULL on 0xFFFFFFFF, else the pool base plus the offset | kept | The pool and its blocks |
| 664 | Explanation: memx picks the pool, size is in bytes, the result is the first address; membase in the struct holds each pool's start | kept | The pool and its blocks |
| 664 | Code: internal pool: a 32-byte aligned array mem1base[MEM1_MAX_SIZE], placed by the toolchain | kept | Two pools |
| 664 | Code: external pool: a 32-byte aligned array mem2base[MEM2_MAX_SIZE] placed at 0x68000000 with __attribute__((at())) | kept | Two pools |
| 664 | Two pools because the two memory areas have different addresses; external SRAM spans 1024 KB from 0x68000000 | kept | Two pools |
| 664 | Pool sizes are macros in malloc.h; 32-byte alignment suits varied uses; see malloc.c and malloc.h for the full definitions | kept | Two pools |
| 664-665 | Code: my_mem_malloc: init if needed; size 0 returns 0xFFFFFFFF; round size up to whole blocks | kept | The pool and its blocks |
| 665 | Code: my_mem_malloc: scan the table from the last entry down, counting contiguous free entries; on reaching the count, mark them with it and return offset times block size, else 0xFFFFFFFF | kept | The pool and its blocks |
| 665 | Note: this is the internal function; to allocate, call mymalloc | kept | The pool and its blocks |
| 665-666 | Code: myfree(memx, paddr): ignore NULL, turn the address into an offset, call my_mem_free | kept | The pool and its blocks |
| 666 | Code: my_mem_free: init if needed and return 1; offset inside the pool: clear as many entries as the first one says and return 0; outside: return 2 | kept | The pool and its blocks |
| 666 | Explanation: freeing amounts to clearing the blocks and the table | kept | The pool and its blocks |
| 666-667 | Code: my_mem_perused(memx): count non-zero entries, return used*100 / table size | kept | The pool and its blocks |
| 667 | Explanation: the usage rate is an integer from 0 to 100 | kept | The pool and its blocks |
| 667-668 | Code: main setup: SysTick, priority group 2, LED, USART at 115200, LCD, keys, FSMC SRAM, init both pools, titles and key help on screen | kept | Two pools |
| 668-669 | Code: main loop: KEY_UP allocates 2 KB and prints success, KEY1 frees p and nulls it, KEY0 toggles the pool and shows its name | kept | Two pools |
| 668-669 | Code: main loop: show both usage rates; every 20 passes of 10 ms toggle DS0 and print both rates | kept | Two pools |
| 669 | Explanation of main; DS0 blinks at 200 ms intervals | kept | Two pools |
| 669 | Warning: allocating repeatedly into one pointer without freeing is a memory leak and can use up all memory; always free what you finish with | kept | The memory that never comes back |
| 669 | Result: DS0 blinks to show the program runs | kept | Two pools |
| 669 | Figure: photo of the LCD showing titles, key help, the selected pool, SRAMIN used 5% and SRAMEX used 0% | dropped | Our program needs no screen |
| 669 | Result: usage starts at 0%; one KEY_UP takes internal usage to 5% and further presses keep raising it | kept | Two pools |
| 669-670 | Result: KEY1 lowers usage by 5% once, further presses do nothing: that is the leak | kept | The memory that never comes back |
| 670 | Result: KEY0 switches the pool, shown as SRAMIN or SRAMEX on the LCD | kept | Two pools |
| 670 | Homework: heading present but no task is given | kept | Your turn, with our own tasks |
