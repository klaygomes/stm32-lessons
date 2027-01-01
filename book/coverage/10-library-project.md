# Coverage: chapter 10

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 102 | Chapter 10 is called "Creating the library function template" | kept | Chapter title |
| 102 | Purpose: show how to create a library-based project template, to make later library-based development easier | kept | Opening |
| 102 | The "Introduction to the STM32 firmware library" chapter can be used as a reference while studying this one | kept | Moving in, link to chapter 9 |
| 102 | Chapter map: 10.1 getting the firmware library, 10.2 creating the library project, 10.3 the startup file | dropped | The sidebar shows the sections |
| 103 | 10.1: a template needs the firmware library package first. Many versions exist; the one supplied is V3.5, called the latest | moved | 9: Getting your copy |
| 103 | If a newer version appears, the template can be created the same way | moved | 9: Getting your copy |
| 103 | Tip (red path): the package is on the CD at "8--STM32 related material\STM32 latest firmware library v3.5", ready to use | moved | 9: Getting your copy |
| 103 | It can also be downloaded from ST's website or found through a Baidu search | moved | 9: Getting your copy |
| 103 | Warning: it must be the STM32F1 library. A template built from another series' library will have problems when downloaded to the board | moved | 9: the link there leads straight to the F1 library |
| 103 | Keep a backup copy so the package on the CD is not modified | dropped | We never change the shared library, so there is nothing to back up |
| 103 | Figure: a folder icon named "STM32 latest firmware library v3.5" | dropped | A folder icon |
| 103 | 10.2.1: anywhere on the computer, create a folder named "Library function template creation" (in Chinese), with 3 new folders inside | kept | Moving in |
| 103 | Warning (red): folder names are free, but must not use Chinese or special characters; here they are named after the kind of file | kept | Moving in, friendly tip |
| 103 | Figure: three folders, Libraries, Obj, User | dropped | Our project is one folder, see chapter 7 |
| 103 | Obj folder: holds compiler output: C, assembly and linker listings, debug information, hex file, browse information, library archives | dropped | Our project is one folder, see chapter 7 |
| 103 | User folder: holds user-written main.c, the stm32f10x.h header, the stm32f10x_conf.h configuration file, and the interrupt files stm32f10x_it.c and stm32f10x_it.h | kept | Moving in, only the files we need; the interrupt file waits for 17 |
| 103 | Libraries folder: holds the CMSIS standard files and the STM32 peripheral driver files | kept | Moving in, as the shared library folder |
| 104 | Compared with the register template, there is one extra folder, Libraries | kept | Moving in |
| 104 | Inside Libraries create two folders, CMSIS and STM32F10x_StdPeriph_Driver, names copied from the library's own folders | dropped | We keep one shared library instead of copying it |
| 104 | Figure: the two folders CMSIS and STM32F10x_StdPeriph_Driver | dropped | We keep one shared library instead of copying it |
| 104 | CMSIS holds CMSIS standard files and the startup file; STM32F10x_StdPeriph_Driver holds the peripheral driver files | dropped | We keep one shared library instead of copying it |
| 104 | The standard files, peripheral files and their paths are explained in the library introduction chapter, with detailed steps | kept | Moving in, link to chapter 9 |
| 104 | Figure: the library's CMSIS folder (CM3, Documentation, CMSIS debug support, CMSIS_changes, License), with an arrow from CM3 to its contents CoreSupport and DeviceSupport | dropped | We keep one shared library instead of copying it; the Makefile names each file |
| 104 | Take only the few files the template's CMSIS folder needs; their library paths were covered earlier and are not repeated | dropped | We keep one shared library instead of copying it; the Makefile names each file |
| 104 | Figure: the template's CMSIS folder: core_cm3.c, core_cm3.h, startup_stm32f10x_hd.s, system_stm32f10x.c, system_stm32f10x.h | dropped | We keep one shared library instead of copying it; the Makefile names each file |
| 104 | Figure: the template's driver folder contains inc and src | dropped | We keep one shared library instead of copying it; the Makefile names each file |
| 104 | The driver folder is copied unchanged from "STM32 latest firmware library v3.5\Libraries\STM32F10x_StdPeriph_Driver" | dropped | We keep one shared library instead of copying it; the Makefile names each file |
| 104 | src holds the peripheral driver source files, inc the matching header files | moved | 9: folder list |
| 105 | Figure: src holds 23 .c files: misc and stm32f10x_ adc, bkp, can, cec, crc, dac, dbgmcu, dma, exti, flash, fsmc, gpio, i2c, iwdg, pwr, rcc, rtc, sdio, spi, tim, usart, wwdg | dropped | The reader sees them in the folder; the ones we use are named |
| 105 | Figure: inc holds the 23 matching .h files with the same names | dropped | The reader sees them in the folder; the ones we use are named |
| 105 | Figure: the User folder: main.c, stm32f10x.h, stm32f10x_conf.h, stm32f10x_it.c, stm32f10x_it.h | kept | Moving in; the interrupt file waits for 17 |
| 105 | The User files are also copied from the firmware library | kept | Moving in |
| 105 | All needed library files are now copied. Next, open Keil 5 and create a new project; the name is free | kept | Moving in |
| 105 | Warning (red): use an English project name; a Chinese name may cause strange errors | kept | Moving in, friendly tip |
| 105 | The project is named Template and saved directly in the top folder created at the start | kept | Moving in, our name is library-project |
| 106 | Figure (Keil clicks): Project menu, New uVision Project | dropped | Keil settings; we use a Makefile |
| 106 | Figure: Create New Project dialog in the template folder (showing Libraries, Obj, User), file name Template, Save | dropped | Keil settings; we use a Makefile |
| 106 | 10.2.2: choose the CPU by the exact model on your board. The PZ6806L board uses the STM32F103ZET6 | kept | Telling make what to compile, the first word |
| 106 | If the wanted CPU, or any CPU, is missing, the chip pack was not added when installing Keil 5 | dropped | Keil settings; we use a Makefile |
| 106 | Keil 5, unlike Keil 4, does not ship with many MCU models; you add them yourself (see the vendor's Keil 5 installation video) | dropped | Keil settings; we use a Makefile |
| 107 | Figure: Select Device dialog: STM32F1 Series, STM32F103, then STM32F103ZE (three numbered boxes), with the device description | dropped | Keil settings; we use a Makefile |
| 107 | After OK, a window for adding library files online appears | dropped | Keil settings; we use a Makefile |
| 107 | Figure: the Manage Run-Time Environment window | dropped | Keil settings; we use a Makefile |
| 108 | Files are added by hand here, so this window is not needed: just close it | dropped | Keil settings; we use a Makefile |
| 108 | 10.2.3: add files to the project from the template folder; double-clicking a group opens the file chooser | dropped | Keil settings; we use a Makefile |
| 108 | Putting every file into the single default group would be messy and hard to maintain, so create groups by file type | dropped | Our source list is short enough to need no groups |
| 108 | Figure (Keil clicks): the Manage Project Items icon (1), the new group button (2), and the four group names User, Startup, StdPeriph_Driver, CMSIS (3) | dropped | Keil settings; we use a Makefile |
| 108 | Alternative: right-click Target 1 in the project list and choose Manage Project Items | dropped | Keil settings; we use a Makefile |
| 108 | Figure: that right-click menu | dropped | Keil settings; we use a Makefile |
| 108 | Create the groups User, Startup, StdPeriph_Driver and CMSIS | dropped | Keil settings; we use a Makefile |
| 108 | User group: source files from the User folder. Startup group: the STM32 startup file. StdPeriph_Driver group: peripheral driver sources | kept | Telling make what to compile, what each file is for |
| 109 | CMSIS group: CMSIS standard files, such as the initialisation source for system and bus clocks | kept | Telling make what to compile, what each file is for |
| 109 | Figure: project tree with the four empty groups | dropped | Keil settings; we use a Makefile |
| 109 | Next, add files to the groups so the program can be developed | kept | Telling make what to compile |
| 109 | Figure (Keil clicks): Add Files dialog: icon (1), choose group (2), Add Files button (3), pick from folders (4), file type list (5), Add (6). The folder list shows Libraries, Listings, Obj, Objects, User | dropped | Keil settings; we use a Makefile |
| 109 | Note: two extra folders, Objects and Listings, appear because Keil 5 creates them by default for listings, hex and similar. Move them into Obj or delete them | dropped | Keil settings; we use a Makefile |
| 109 | The file type filter defaults to .c files | dropped | Keil settings; we use a Makefile |
| 110 | The startup file is .s, so choose "All files (*.*)" to see it | dropped | We use our own startup file |
| 110 | Figure: full tree. User: main.c, stm32f10x_it.c. Startup: startup_stm32f10x_hd.s. StdPeriph_Driver: stm32f10x_gpio.c, stm32f10x_rcc.c. CMSIS: system_stm32f10x.c, core_cm3.c | kept | Telling make what to compile, our list; core_cm3.c is not needed to build |
| 110 | Only 2 driver sources are added (GPIO and RCC); these two are usually needed by any STM32 program | kept | Telling make what to compile |
| 110 | Add other peripheral sources when the peripheral is used. Adding all of them also works, but compiling is slower | kept | Telling make what to compile |
| 110 | 10.2.4: configuring the "magic wand" options is very important. Wrong settings explain a missing HEX file, or printf printing nothing in later experiments | dropped | Keil settings; we use a Makefile |
| 110 | (1) Target tab: tick "Use MicroLIB", mainly for redirecting printf later, otherwise strange things happen. Leave the rest at defaults | moved | 22: printf |
| 111 | Figure (Keil clicks): Target tab: STM32F103ZE, Xtal 12.0 MHz, latest ARM compiler, Use MicroLIB ticked, IROM1 0x8000000 size 0x80000, IRAM1 0x20000000 size 0x10000 | dropped | Keil settings; we use a Makefile |
| 111 | (2) Output tab: set the output folder to the project's Obj folder; tick Create HEX File if a hex file is wanted | dropped | make always writes main.elf and main.bin next to the code |
| 111 | Figure: Output tab: Select Folder for Objects, Create HEX File ticked, executable named Template | dropped | make always writes main.elf and main.bin next to the code |
| 111 | (3) Listing tab: also set the listing folder to Obj; other settings default | dropped | Keil settings; we use a Makefile |
| 112 | Figure: Listing tab with Select Folder for Listings, paths under .\Obj\ | dropped | Keil settings; we use a Makefile |
| 112 | (4) C/C++ tab: a library template needs macros for processor type and library. Copy into Define: USE_STDPERIPH_DRIVER,STM32F10X_HD | kept | Telling make what to compile, DEFINES |
| 112 | Warning (red): the separator is an English (ASCII) comma | dropped | We write -D for each word, no comma |
| 112 | The library source supports many F1 chips; STM32F10X_HD selects which one. USE_STDPERIPH_DRIVER works on a similar principle; no need to dig deeper | kept | Telling make what to compile, and explained |
| 112 | Figure: C/C++ tab with the Define box filled, Optimization Level 0, One ELF Section per Function, All Warnings | dropped | Keil settings; we use a Makefile |
| 112 | The paths of the files added to the groups must also be included, still on the C/C++ tab | kept | Telling make what to compile, FOLDERS |
| 113 | Figure (Keil clicks): include path dialog: the "..." button (1), new entry (2), browse (3), pick folder (4), confirm (5), OK (6). Repeat for every header path | dropped | Keil settings; we use a Makefile |
| 113 | Figure: finished include paths: .\User, .\Libraries\CMSIS, .\Libraries\STM32F10x_StdPeriph_Driver\inc | kept | Telling make what to compile, FOLDERS, with the library's own folders |
| 113 | (5) ARM debug probe setup: possible only once the probe driver is installed and probe, computer and board are connected | moved | 7: the debugger is optional |
| 113 | Note (red): assumes you bought the vendor's ARM probe | moved | 7: the debugger is optional |
| 113 | The vendor's probe installs its driver automatically. USB goes to the computer, the other end to the board's JTAG port; this also powers the board. After Keil is configured you can download and debug | moved | 7: make flash uses CMSIS-DAP over SWD |
| 114 | Figure (Keil clicks): Debug tab: choose CMSIS-DAP Debugger, then Settings | moved | 7: make flash uses CMSIS-DAP over SWD |
| 114 | If the model is right, the probe ID is detected. Then set SW or JTAG mode and the reset method | moved | 7: make flash uses CMSIS-DAP over SWD |
| 114 | Tip: use SW mode, because some later examples use some of the JTAG pins | dropped | We only use SWD, so there is nothing to choose |
| 114 | Figure: Target Driver Setup, Debug tab: PZ CMSIS-DAP, SWJ ticked, Port SW, Max Clock 1MHz, IDCODE 0x2BA01477, Reset SYSRESETREQ | dropped | Keil settings; we use a Makefile |
| 114 | (6) Chip selection: in Settings, Flash Download tab. The STM32F103ZET6 has 512KB of Flash | moved | 7: make flash knows the chip and restarts it |
| 114 | Reset and Run: if ticked, the program runs automatically after download; if not, press the board's reset key. Usually ticked | moved | 7: make flash knows the chip and restarts it |
| 115 | Figure: Flash Download tab: Erase Sectors, Program, Verify, Reset and Run; algorithm STM32F10x High-density Flash 512k, 08000000H to 0807FFFFH; RAM for algorithm 0x20000000 size 0x1000 | dropped | Keil settings; we use a Makefile |
| 115 | Click OK. main.c contains a lot of code copied from ST's template: delete it all and enter the new program | kept | Moving in, main.c |
| 115 | Code: include stm32f10x.h, int main() with an empty while(1) loop | kept | Moving in, main.c |
| 115 | Build: 0 errors and 0 warnings shows the template is completely correct | kept | Build it |
| 116 | Figure: build toolbar (1) and Build Output (2): Code=484 RO-data=320 RW-data=0 ZI-data=1024, .\Objects\Template.axf, 0 Error(s), 0 Warning(s) | kept | Build it, our sizes instead |
| 116 | The three build buttons: compile a single file, build the modified files, rebuild all files. The middle one is usually used because it is faster | moved | 7: make only rebuilds what changed |
| 116 | The template is done. Tip (red): all later experiments start from it, avoiding the work of recreating it | kept | Build it |
| 116 | 10.3: the startup file was mentioned in the register template chapter and is all assembly | kept | What does ST's startup file look like? |
| 116 | Its job: everything that must happen between reset and the start of main (the startup process) | kept | What does ST's startup file look like? |
| 116 | Job 1: initialise the stack pointer, SP = __initial_sp | kept | What does ST's startup file look like?; first explained in 7 |
| 116 | Job 2: initialise the program counter, PC = Reset_Handler | kept | What does ST's startup file look like?; first explained in 7 |
| 116 | Job 3: initialise the interrupt vector table | kept | What does ST's startup file look like? |
| 117 | Job 4: configure the system clock | kept | Calling SystemInit before main |
| 117 | Then call the C library function __main, which initialises the user stack and leads to the application's main | kept | What does ST's startup file look like? side-by-side view, corrected |
| 117 | 10.3.1: the file looks baffling if you do not know assembly; its directives are explained in order of appearance | kept | What does ST's startup file look like? |
| 117 | EQU: gives a numeric constant a symbolic name, like #define in C. Example: Stack_Size EQU 0x00000400 | kept | What does ST's startup file look like? dictionary |
| 117 | AREA: assembles a new code or data section. Example: STACK, NOINIT (not initialised), READWRITE, ALIGN=3 (2^3 = 8 byte alignment) | kept | What does ST's startup file look like? dictionary |
| 117 | SPACE: reserves memory in bytes. Example: Stack_Mem SPACE Stack_Size | kept | What does ST's startup file look like? dictionary |
| 117 | __initial_sp usually follows it: the end of the stack, meaning the top, because the stack grows from high to low addresses | kept | What does ST's startup file look like? dictionary, and Two neighbors who share the RAM |
| 117 | PRESERVE8: the stack in this file must be 8 byte aligned; write the directive on its own | kept | What does ST's startup file look like? dictionary, corrected |
| 117 | THUMB: the following instructions are compatible with THUMB. Older ARM sets had 16-bit Thumb; Cortex-M uses Thumb-2, described as 32-bit, compatible with 16 and 32-bit instructions, a super version of Thumb | kept | What does ST's startup file look like? dictionary, corrected |
| 117 | EXPORT: declares a global label that other files can use | kept | What does ST's startup file look like? side-by-side view |
| 118 | Example: EXPORT __Vectors | dropped | The example with Reset_Handler is enough |
| 118 | DCD: allocates memory in words, 4 byte aligned, and initialises it. Example: DCD Reset_Handler | kept | What does ST's startup file look like? dictionary |
| 118 | The address for Reset_Handler can be found in the Chinese reference manual, section 9.1.2, interrupt and exception vectors | dropped | The table is for another chip of the family |
| 118 | ";" starts a comment in assembly, like // in C | kept | What does ST's startup file look like? dictionary |
| 118 | Tip: the names of the many interrupt functions used later can all be found in the DCD list | moved | 17: interrupts |
| 118 | Figure: screenshot of the reference manual, section 9.1.2, showing Table 54, the vector table of connectivity line devices (position, priority, name, description, address) | dropped | The table is for another chip of the family |
| 118 | PROC: defines a subroutine, paired with ENDP. Example: the whole Reset_Handler | kept | What does ST's startup file look like? side-by-side view |
| 118 | [WEAK] is a weak definition: a label from another file takes priority, and no error occurs if there is none | kept | What does ST's startup file look like? side-by-side view |
| 118 | Note: WEAK is not an ARM instruction, it belongs to the compiler | dropped | Too fine a point for a beginner |
| 119 | LDR: loads a word from memory into a register. Example: LDR R0, =SystemInit | kept | What does ST's startup file look like? side-by-side view |
| 119 | BLX: jumps to the address in a register, sets the processor state from the register's LSB (printed "LSE"), and saves the next instruction's address in LR | kept | What does ST's startup file look like? side-by-side view, without the lowest bit and LR |
| 119 | BX: jumps to the address given by a register or label, without returning | kept | What does ST's startup file look like? side-by-side view |
| 119 | IMPORT: declares a label from another file, like extern in C. Here SystemInit and __main | kept | What does ST's startup file look like? side-by-side view |
| 119 | This is why the register template needed an empty SystemInit(): without it the build fails | moved | 7: What we changed |
| 119 | To rename main in main.c you would change the name here and in LDR R0, =__main; better not to | dropped | Wrong, see errata |
| 119 | B: jumps to a label. "B ." means a loop: execution stays there | kept | What does ST's startup file look like? dictionary |
| 119 | IF, ELSE, ENDIF: assembly conditional branching, like if else in C | kept | What does ST's startup file look like? dictionary |
| 119 | Code: the IF :DEF:__MICROLIB block: export __initial_sp, __heap_base, __heap_limit; else import __use_two_region_memory and export __user_initial_stackheap | dropped | Concerns only Keil's own C library |
| 120 | END: end of the file | kept | What does ST's startup file look like? dictionary |
| 120 | Tip: for other directives, use Keil 5's built-in help (Help menu) | dropped | Keil's help window; the dictionary covers what is in the file |
| 120 | Figure (Keil clicks): Help, uVision Help, and the ARM Development Tools help window | dropped | Keil's help window; the dictionary covers what is in the file |
| 120 | Example: for AREA, open Search, type it, list topics, pick the entry; its description and syntax appear on the right | dropped | Keil's help window; the dictionary covers what is in the file |
| 121 | Figure (Keil clicks): help search for AREA with the Assembler User Guide entry and its syntax page | dropped | Keil's help window; the dictionary covers what is in the file |
| 121 | 10.3.2: C programmers know "stack and heap"; their sizes are defined at the start of the startup file | kept | Two neighbors who share the RAM |
| 121 | Code: stack 0x400 and heap 0x200, each in a NOINIT READWRITE section with 8 byte alignment, with labels __initial_sp, __heap_base, __heap_limit | kept | Two neighbors who share the RAM |
| 121 | The stack is 1KB. It mainly holds function arguments and local variables, and behaves like the stack data structure | kept | Two neighbors who share the RAM |
| 121 | Warning: the stack cannot be larger than internal RAM | kept | Two neighbors who share the RAM, diagram |
| 121 | If the program uses a lot of RAM and many locals, change Stack_Size in the startup file | kept | Two neighbors who share the RAM |
| 121 | Tip: strange errors that end in a hard fault may mean stack overflow. The stack is the value changed most often | kept | Two neighbors who share the RAM |
| 121 | The heap is 0x200, 512 bytes | kept | Two neighbors who share the RAM |
| 122 | Heap memory is allocated and freed by the programmer; if not freed, the operating system may reclaim it when the program ends | kept | Two neighbors who share the RAM, without the operating system |
| 122 | Heap allocation is similar to a linked list | dropped | A detail of how malloc works inside |
| 122 | Heap and stack grow in opposite directions: heap low to high, stack high to low. Search Baidu if unfamiliar | kept | Two neighbors who share the RAM, diagram |
| 122 | 10.3.3: what happens at reset. Code: the Reset_Handler listing | kept | What does ST's startup file look like? side-by-side view |
| 122 | SystemInit and __main are external labels. __main is a standard C library function that initialises the user stack and finally enters main | kept | What does ST's startup file look like? side-by-side view |
| 122 | Matching functions must be written in other files under these names, or the build fails: SystemInit() is in system_stm32f10x.c and main() is in main.c. This is why the main function is called main | kept | Calling SystemInit before main and Can you spot the bug? |
| 122 | After reset, the reset function first calls SystemInit() to set up the system clock, then enters main() | kept | Calling SystemInit before main |
| 122 | Homework 1: create your own library function template by this method | kept | The whole chapter; Build it says to copy the folder |
