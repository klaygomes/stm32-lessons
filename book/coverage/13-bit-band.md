# Coverage: chapter 13

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 145 | Chapter 13 is called "STM32 bit-band operation" | kept | Title and opening |
| 145 | Aim of the chapter: introduce bit banding on the STM32F1, to make bit operations on the STM32 as simple as on the 51 microcontroller | kept | Title and opening |
| 145 | At the end, a simple LED blink program shows how to do bit operations on the STM32F1 | kept | Title and opening |
| 145 | Reading to refer to: the STM32F10x Reference Manual (Chinese), chapters on memory and bus architecture and on GPIO; The Definitive Guide to the Cortex-M3 (Chinese), chapter 5, on bit banding | kept | Which bits have a bit-band address?, link to the manual; the other book is left out |
| 145 | Chapter map: 13.1 introducing bit banding, 13.2 GPIO bit banding, 13.3 software design, 13.4 what you see | dropped | The sidebar shows the sections |
| 146 | Section 13.1.1: on the 51 microcontroller you did bit operations, naming an I/O pin's bit with the keyword sbit | kept | Opening |
| 146 | The STM32 has no such keyword; it does this by accessing the bit-band alias region instead | kept | Opening |
| 146 | Each bit is expanded into a 32-bit word; accessing that word is accessing the bit | kept | An address for every bit |
| 146 | Example: the BSRR register has 32 bits, so they can be mapped to 32 addresses; accessing those 32 addresses accesses the 32 bits | kept | An address for every bit, diagram, with ODR and IDR |
| 146 | The STM32F1 has two regions that support bit banding: the lowest 1 MB of the SRAM region and the lowest 1 MB of the on-chip peripheral region (APB1, APB2 and AHB peripherals) | kept | Which bits have a bit-band address? |
| 146 | Figure: memory map. Right column, bottom to top: Code 0.5 GB (0x00000000 to 0x1FFFFFFF), SRAM 0.5 GB (0x20000000 to 0x3FFFFFFF), Peripheral 0.5 GB (0x40000000 to 0x5FFFFFFF), External RAM 1.0 GB (from 0x60000000) | moved | 6: the memory map |
| 146 | Figure, SRAM blow-up: 1 MB bit-band region from 0x20000000, 31 MB from 0x20100000 to 0x21FFFFFF, 32 MB bit-band alias from 0x22000000 to 0x23FFFFFF, with an arrow from region to alias | kept | Which bits have a bit-band address?, table |
| 146 | Figure, peripheral blow-up: 1 MB bit-band region from 0x40000000, 31 MB from 0x40100000 to 0x41FFFFFF, 32 MB bit-band alias from 0x42000000 to 0x43FFFFFF, with an arrow from region to alias | kept | Which bits have a bit-band address?, table |
| 146 | The SRAM bit-band region is 0x20000000 to 0x200FFFFF | kept | Which bits have a bit-band address?, table |
| 146 | The peripheral bit-band region is 0x40000000 to 0x400FFFFF, and the chapter says it contains every peripheral register on the APB1, APB2 and AHB buses | kept | Which bits have a bit-band address?, table |
| 146 | The SRAM region also has a 32 MB space, 0x22000000 to 0x23FFFFFF: the alias of the 1 MB SRAM bit-band region | kept | Which bits have a bit-band address?, table |
| 146 | Why 32 MB: each bit becomes a 32-bit word, so 1 MB expands to 32 MB. Accessing the alias accesses each bit in the bit-band region | kept | Which bits have a bit-band address?, table |
| 146 | The peripheral region's 32 MB alias works the same way: 0x42000000 to 0x43FFFFFF | kept | Which bits have a bit-band address?, table |
| 146 | In practice bit banding is mostly used on peripherals, above all GPIO; bit operations in SRAM are rare | kept | Which bits have a bit-band address? |
| 147 | Section 13.1.2, converting between bit-band and alias addresses: each bit maps to one 32-bit word in the alias, so we can use a pointer to the alias address to reach the bit | kept | An address for every bit, text and diagram |
| 147 | Peripheral formula: for bit n (0 to 7) of the byte at address A, AliasAddr = 0x42000000 + (A - 0x40000000)*8*4 + n*4 | kept | An address for every bit, text and diagram |
| 147 | Terms of the formula: 0x42000000 is the start of the peripheral alias; 0x40000000 is the start of the peripheral bit-band region | kept | An address for every bit, text and diagram |
| 147 | (A - 0x40000000) is the number of bytes before the bit; times 8 because a byte has 8 bits; times 4 because each bit expands to 4 bytes; n is the bit's number in the byte at A, also times 4 | kept | An address for every bit, text and diagram |
| 147 | SRAM formula: for bit n (0 to 7) of the byte at A, AliasAddr = 0x22000000 + (A - 0x20000000)*8*4 + n*4 (printed with a doubled "= =") | kept | Which bits have a bit-band address? and Let the compiler do the math |
| 147 | Terms of the SRAM formula: 0x22000000 is the alias start, 0x20000000 the bit-band region start; same reasoning for *8, *4 and n*4 | kept | Which bits have a bit-band address? and Let the compiler do the math |
| 147 | The two formulas are merged into one macro that takes the bit-band address and the bit number as parameters | kept | Let the compiler do the math |
| 147 | Code listing: #define BITBAND(addr, bitnum) ((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) | kept | Let the compiler do the math |
| 147 | addr & 0xF0000000 tells SRAM from peripheral: it extracts the top value, 4 or 2 | kept | Let the compiler do the math |
| 147 | For a peripheral the result is 0x40000000; adding 0x2000000 gives 0x42000000, the peripheral alias start | kept | Let the compiler do the math |
| 148 | For SRAM the result is 0x20000000; adding 0x2000000 gives 0x22000000, the SRAM alias start | kept | Let the compiler do the math |
| 148 | addr & 0x000FFFFF masks off the "top three bits", which amounts to subtracting 0x20000000 or 0x40000000 | kept | Let the compiler do the math |
| 148 | Why masking works: the bit-band regions end at 0x200FFFFF and 0x400FFFFF, so an address minus its start only uses the "low 5" digits | kept | Let the compiler do the math |
| 148 | <<5 is the same as *8*4, and <<2 is the same as *4, as explained before | kept | Let the compiler do the math |
| 148 | The alias addresses are then used through pointers to operate on the matching bits | kept | Let the compiler do the math, the BIT line |
| 148 | Code listing: MEM_ADDR(addr) is *((volatile unsigned long *)(addr)), commented as turning addr into a pointer to unsigned long | kept | Let the compiler do the math, the BIT line |
| 148 | Code listing: BIT_ADDR(addr, bitnum) is MEM_ADDR(BITBAND(addr, bitnum)), commented as turning the alias address into a pointer and getting the data there | kept | Let the compiler do the math, the BIT line |
| 148 | The volatile keyword: tells the compiler the variable may change at any time, so every store or read goes to the variable's address | moved | 6: why volatile matters |
| 148 | Without volatile the compiler may optimise accesses and keep using a value held in a CPU register; if something else updates the variable, the two disagree | moved | 6: why volatile matters |
| 148 | Tip: search Baidu for more about volatile | moved | 6: why volatile matters |
| 148 | Section 13.1.3: you can drive peripherals with library functions, but adding bit operations makes it far more powerful; think how handy bit operations are on the 51 | kept | So is this better than the library? |
| 148 | Advantage 1: controlling GPIO input and output is very simple | kept | So is this better than the library? |
| 148 | Advantage 2: very convenient for serial interface chips (DS1302, 74HC595 and so on); writing their timing with library functions is awkward | kept | So is this better than the library? |
| 148 | Advantage 3: the code is short and easy to read | kept | So is this better than the library? |
| 149 | Section 13.2: of the two bit-band regions the peripheral one is used most; it holds the registers of APB1, APB2 and AHB peripherals | kept | Which bits have a bit-band address? |
| 149 | GPIO is the peripheral most often used with bit banding, to control pin input and output, so the chapter uses the IDR and ODR registers | kept | Which bits have a bit-band address? |
| 149 | From the GPIO register chapter of the reference manual: IDR and ODR are at offsets 8 and 12 from the port's base address, so macros can give their addresses | kept | Let the compiler do the math, the compiler takes the addresses from the struct |
| 149 | Code listing: GPIOx_ODR_Addr for ports A to G as (GPIOx_BASE+12), with the address in a comment: A 0x4001080C, B 0x40010C0C, C 0x4001100C, D 0x4001140C, E 0x4001180C, F 0x40011A0C, G 0x40011E0C | kept | Let the compiler do the math, the compiler takes the addresses from the struct |
| 149 | Code listing: GPIOx_IDR_Addr for ports A to G as (GPIOx_BASE+8): A 0x40010808, B 0x40010C08, C 0x40011008, D 0x40011408, E 0x40011808, F 0x40011A08, G 0x40011E08 | kept | Let the compiler do the math, the compiler takes the addresses from the struct |
| 149 | GPIOx_BASE is also a macro, holding the port's base address, defined by the library | moved | 6: base addresses |
| 149 | With the register addresses known, bit operations can drive GPIO input and output | kept | Names for all the pins |
| 149 | Code listing (pages 149 to 150): PAout(n)/PAin(n) through PGout(n)/PGin(n), each BIT_ADDR of the port's ODR (output) or IDR (input) address | kept | Names for all the pins |
| 149 | Comments in the listing: these work on a single I/O pin only; make sure n is less than 16 | kept | Names for all the pins |
| 150 | All ports of the STM32F1 are now wrapped. To use PB5 as output use PBout(n) with n = 5; as input use PBin(5); other ports are similar | kept | Names for all the pins |
| 150 | Section 13.3: apply the ODR and IDR bit operations to blink the D1 indicator | kept | Blinking in one line |
| 150 | The D1 circuit was covered earlier and is not repeated | moved | 8: How is our LED connected? |
| 150 | Copy the previous chapter's project folder and rename it "LED blink (using bit banding)" | kept | Let the compiler do the math |
| 150 | Create a Public folder in it for common STM32F1 application files, such as this chapter's bit operations; SysTick and serial drivers will go there in later chapters | dropped | One small file, bits.h, does the same; see What we changed |
| 150 | Tip: copy the Public folder into your own STM32F1 project to get bit operations, precise SysTick delays and serial functions | dropped | One small file, bits.h, does the same; see What we changed |
| 150 | Create system.c and system.h in the Public folder and add its header path in Keil 5 (see the video tutorial) | dropped | A .c file with nothing in it is not needed |
| 150 | Only part of the code is shown; the rest is in the example project "6-LED blink experiment (using bit banding)" under the basic experiments folder | dropped | A .c file with nothing in it is not needed |
| 150 | system.c contains no code; it only includes its header, for other source files to call on | dropped | A .c file with nothing in it is not needed |
| 151 | system.h wraps the bit operations on GPIO's IDR and ODR | kept | Let the compiler do the math and Names for all the pins |
| 151 | Code listing (pages 151 to 152): system.h in full: include guard _system_H, include of stm32f10x.h, BITBAND, MEM_ADDR, BIT_ADDR, ODR and IDR addresses for ports A to G, PAout/PAin to PGout/PGin | kept | Let the compiler do the math and Names for all the pins |
| 151 | Comments in system.h: bit banding gives GPIO control like the 51's; for the idea see the CM3 Definitive Guide, chapter 5, pages 87 to 92 | dropped | Another book; we link to the manual |
| 151 | Comments in system.h: single I/O pin only; make sure n is less than 16 | kept | Names for all the pins |
| 152 | system.h includes stm32f10x.h, so main.c can include system.h and get both the device header and the bit operations | kept | Names for all the pins |
| 152 | To control the LEDs this way, led.h must include system.h | kept | Names for all the pins |
| 152 | The board has 2 LEDs; each is given a macro name according to its pin, to make clear which one is being used | kept | Names for all the pins, named LED0 and LED1 |
| 152 | Code listing: #define LED1 PBout(5) (DS0 is on PB5) and #define LED2 PEout(5) (DS1 is on PE5) | kept | Names for all the pins, named LED0 and LED1 |
| 152 | Other pins are not named one by one. To drive PB5 high just write LED1=1, the same way as on the 51 | kept | Names for all the pins, named LED0 and LED1 |
| 152 | main first sets up the LED port clock and pin mode, then keeps inverting PB5 with a bit operation, so the LED blinks | kept | Blinking in one line |
| 152 | The delay function is only approximate; precise delays come in a later chapter | moved | 8 and 11: delay |
| 152 | Code listing (pages 152 to 153): main.c includes system.h and led.h; comment block and delay(u32 i) with while(i--) | moved | 8 and 11: delay |
| 153 | Code listing: main() calls LED_Init(), then loops forever doing LED1=!LED1 and delay(6000000) | kept | Blinking in one line |
| 153 | Section headed 13.3 (13.4 in the chapter map), what you see: download the "6-LED blink experiment (using bit banding)" program to the board and the DS0 indicator in the LED module blinks | kept | Blinking in one line |
| 153 | Homework 1: blink the D2 indicator using bit operations | kept | Your turn |
| 153 | Homework 2: make a running-light effect on the LEDs using bit operations | kept | Your turn |
