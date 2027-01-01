# Coverage: chapter 06

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 55 | Chapter 6 is about memory and registers: get a clearer picture of both, and learn to access STM32 register contents from C | kept | Opening |
| 55 | Where to read more: the chip datasheet (STM32F103ZET6.pdf) and the "memory and bus architecture" section of the STM32F1xx reference manual | kept | Links to ST's manual in the text and tips |
| 55 | Why it matters: seeing how C wraps the low level registers prepares the reader for programming with the library functions later | kept | One struct for all the ports |
| 55 | Chapter map: 6.1 memory mapping, 6.2 what registers and register mapping are, 6.3 how to access STM32 register contents | dropped | The sidebar shows the sections |
| 56 | Program memory, data memory, registers and I/O ports all sit in one linear 4 GB address space | kept | Everything has an address |
| 56 | These are the parts on the slave (driven) side of the buses from the earlier chapter, and they are what our programs operate on | dropped | The bus diagram belongs to the chip chapter |
| 56 | Memory has no address of its own: the chip maker or the user assigns it, and assigning addresses is called memory mapping | kept | Everything has an address |
| 56 | Giving memory a second address is called remapping | kept | Everything has an address |
| 56 | Figure: datasheet Figure 9, memory map. The 4 GB as eight 512 MB blocks, expanded into Code (alias area, Flash, system memory, option bytes, reserved), SRAM (64 KB, bit-band aliased), every peripheral's address range, and the FSMC banks and registers | kept | Figure fig-memory-map |
| 56 | Tip: a clearer copy of the memory map is in the chip datasheet, page 38 | dropped | The interactive map replaces it |
| 57 | ARM splits the 4 GB evenly into 8 blocks of 512 MB each, and each block has its own purpose | kept | Everything has an address |
| 57 | A block is very large and chip makers put their own peripherals inside it. More memory and peripherals cost more, so the STM32 uses only part of each block | kept | Everything has an address |
| 57 | Figure (table): Block 0 "SRAM (FLASH)" 0x0000 0000 to 0x1FFF FFFF; Block 1 SRAM 0x2000 0000 to 0x3FFF FFFF; Block 2 on-chip peripherals 0x4000 0000 to 0x5FFF FFFF | kept | Figure fig-memory-map, with the limits corrected |
| 57 | Same table: Block 3 FSMC bank1 and bank2 0x6000 0000 to 0x7FFF FFFF; Block 4 FSMC bank3 and bank4 0x8000 0000 to 0x9FFF FFFF | kept | Figure fig-memory-map, with the limits corrected |
| 57 | Same table: Block 5 FSMC registers 0xA000 0000 to "0xCFFF FFFF"; Block 6 not used "0xD000 0000" to 0xDFFF FFFF; Block 7 Cortex-M3 internal peripherals 0xE000 0000 to 0xFFFF FFFF (the Block 5 and 6 limits are wrong, see the memory map figure) | kept | Figure fig-memory-map, with the limits corrected |
| 57 | Blocks 0, 1 and 2 matter most to us: they hold the internal Flash, the RAM and the on-chip peripherals | kept | Everything has an address |
| 57 | Block 0 is mainly for on-chip Flash | kept | Everything has an address |
| 57 | STM32F103 Flash is at most 512 KB (wrong for XL-density parts, up to 1 MB); our STM32F103ZET6 has 512 KB | kept | Everything has an address, corrected in What we changed |
| 57 | Bigger on-chip Flash or SRAM raises the chip cost, so it is usually not very large; 512 KB is enough for common applications | kept | Everything has an address |
| 57 | 0x0000 0000 to 0x0007 FFFF: alias of Flash, system memory or SRAM, depending on the BOOT pins | kept | Figure fig-memory-map, corrected in What we changed: RAM has no mirror |
| 57 | 0x0008 0000 to 0x07FF FFFF: reserved | kept | Figure fig-memory-map says Reserved |
| 57 | 0x0800 0000 to 0x0807 FFFF: on-chip Flash (512 KB), where the programs we write are stored | kept | Figure fig-memory-map |
| 57 | 0x0808 0000 to 0x1FFF EFFF: reserved | kept | Figure fig-memory-map says Reserved |
| 58 | 0x1FFF F000 to 0x1FFF F7FF: system memory, holding the ISP bootloader ST programmed at the factory; the user cannot change it | kept | Everything has an address |
| 58 | The system memory bootloader is what serial port downloading uses | kept | Everything has an address |
| 58 | 0x1FFF F800 to 0x1FFF F80F: option bytes, which set read and write protection, BOR level (the F103 has none), software or hardware watchdog, and reset on standby or stop mode | kept | Figure fig-memory-map, without the option this chip does not have |
| 58 | Tip: if the chip gets locked by accident, boot from RAM to change the matching option bits | dropped | We could not confirm it in ST's manual |
| 58 | 0x1FFF F810 to 0x1FFF FFFF: reserved | kept | Figure fig-memory-map says Reserved |
| 58 | Block 1 is for on-chip SRAM; the STM32F103ZET6 has 64 KB | kept | Everything has an address |
| 58 | 0x2000 0000 to 0x2000 FFFF: SRAM, 64 KB | kept | Everything has an address |
| 58 | 0x2001 0000 to 0x3FFF FFFF: reserved | kept | Figure fig-memory-map says Reserved |
| 58 | Block 2 is for on-chip peripherals, split by bus speed into AHB and APB, with APB split again into APB1 and APB2 | kept | Everything has an address |
| 58 | 0x4000 0000 to 0x4000 77FF: APB1 peripherals; 0x4000 7800 to 0x4000 FFFF: reserved | kept | Figure fig-memory-map |
| 58 | 0x4001 0000 to 0x4001 3FFF: APB2 peripherals; 0x4001 4000 to 0x4001 7FFF: reserved | kept | Figure fig-memory-map |
| 58 | 0x4001 8000 to 0x4002 33FF: AHB peripherals | kept | Figure fig-memory-map |
| 58 | "0x4002 4400" to 0x5FFF FFFF: reserved (the start should be 0x4002 3400) | kept | Figure fig-memory-map |
| 58 | Blocks 3, 4 and 5 are the FSMC expansion area, for external memory such as SRAM, NOR Flash and NAND Flash | kept | Figure fig-memory-map |
| 58 | Hook: readers met registers often on the 51 microcontroller, but how many can say what a register is? Read the chapter with that question, and by the end you can say what a register and register mapping are | kept | Opening |
| 59 | Block 2 is the area designed for on-chip peripherals (recap) | kept | So, what is a register? |
| 59 | The Cortex-M3 is 32-bit, so memory here is organised in units of four bytes; each unit has a function, and controlling the unit controls the peripheral | kept | So, what is a register? |
| 59 | Each unit has an address, and we reach the unit through that address | kept | So, what is a register? |
| 59 | There are many complex peripherals, so writing raw addresses for every operation is tedious and error prone | kept | So, what is a register? |
| 59 | So we give each unit a name (alias) based on its function: that is a register. We then operate on it with C pointers | kept | So, what is a register? |
| 59 | Definition: register mapping is giving a name to a memory unit that has a specific function and an already assigned address | kept | So, what is a register? |
| 59 | Example: the unit at 0x4001 0C10 is the GPIOB bit set/reset function, so we name it GPIOB_BSRR; how to find that out is explained later | kept | So, what is a register? |
| 59 | Registers are memory units with specific functions, so accessing them means operating on memory, which C pointers can do | kept | So, what is a register? |
| 59 | Running question: how do we make GPIOB pin 5 output a low level in C? | kept | Talking to it in C |
| 59 | On-chip peripherals are said to be on "four" buses (only three are listed): APB1 carries the low speed peripherals, APB2 and AHB the high speed ones | kept | Everything has an address, as three buses |
| 59 | A bus base address is the lowest address of the bus, and is also the address of the first peripheral on it | kept | Finding the address |
| 59 | APB1 has the lowest address, so on-chip peripherals start there; it is also called the peripheral base address | kept | Finding the address |
| 60 | In the memory map, Block 2 has "4" large parts (the table shows 3), each with a start address called its base address; the distance from a base address is the offset | kept | Finding the address |
| 60 | Figure (table): bus base address and offset from the peripheral base: APB1 0x4000 0000, 0x0; APB2 0x4001 0000, 0x0001 0000; AHB 0x4001 8000, 0x0001 8000 | kept | Finding the address and fig-memory-map, with the AHB base corrected |
| 60 | APB1's offset is 0, so its base is also the base of peripheral Block 2 | kept | Figure fig-address and Figure fig-memory-map |
| 60 | Each peripheral on a bus has its own address range; the first (lowest) address is its base address, also called its boundary address | kept | Figure fig-address and Figure fig-memory-map |
| 60 | Where to look: peripheral boundary addresses are on page 28 of the Chinese reference manual. GPIO is the example and other peripherals work the same way | kept | Manual link in Everything has an address |
| 60 | Figure (table): GPIOA to GPIOG base addresses 0x4001 0800, 0C00, 1000, 1400, 1800, 1C00, 2000, with offsets from APB2 of 0x0800 to 0x2000 in steps of 0x400 | kept | Figure fig-address |
| 60 | All GPIO ports are on APB2 and are high speed peripherals; APB2 base is 0x4001 0000, so GPIOA's offset is "800" (means 0x800) | kept | Figure fig-address |
| 60 | A peripheral's registers lie inside that peripheral's address range | kept | Figure fig-address |
| 60 | GPIO means general purpose input output; software controls its inputs and outputs | moved | 8: that chapter introduces GPIO |
| 60 | GPIO has several registers, each with its own function, each 32 bits (4 bytes), laid out in order from the peripheral base address | kept | Finding the address |
| 60 | A register's position is described by its offset from the peripheral base address | kept | Finding the address |
| 61 | Figure (table): GPIOB registers, address and offset: CRL 0x4001 0C00 (0x00), CRH (0x04), IDR (0x08), ODR (0x0C), BSRR (0x10), BRR (0x14), LCKR 0x4001 0C18 (0x18) | kept | Figure fig-address |
| 61 | We use GPIOB_BSRR to learn how to read a register description in the reference manual; other registers are in their peripheral's chapter | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | How to find it: open the reference manual, go to the GPIO chapter, then the GPIO register descriptions, then the register wanted | kept | The link opens the right page |
| 61 | Figure: screenshot of the Chinese manual with red boxes: 1 to 3 the bookmark path (GPIO chapter, register section, BSRR), 4 the title, 5 the offset 0x10, 6 the bit numbers, 7 the access letters, 8 the bit descriptions | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | Reading step 1: the title gives the register name; in GPIOx_BSRR, x is the port, "A to E" (A to G on this chip), so every port has this register | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | Reading step 2: the offset is relative to the port base: GPIOB_BSRR = 0x4001 0C00 + 0x10 = 0x4001 0C10, and likewise for other ports | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | Reading step 3: the bit table shows bit numbers 0 to 31, because the register is 32 bits | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | Access letters: w is write only, r is read only, rw is read and write | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | BSRR is write only: reading it is not guaranteed to return its real contents | kept | Figure fig-register-page and Reading a page of the manual |
| 61 | Read only bits usually report a peripheral's status: hardware changes them and we read them to learn its state | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | Reading step 4: the bit description is the most important part, explaining what every bit does | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | BSRR has two kinds of bits, BRy and BSy, where y is the pin number 0 to 15; BR0 and BS0 control pin 0, BR1 and BS1 pin 1 (PB0, PB1 when x is B) | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | BRy: writing 0 does nothing to ODRy; writing 1 resets ODRy | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | Reset means make the bit 0, set means make it 1 | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | ODR bits belong to another register: 1 drives the pin high, 0 drives it low (see GPIOx_ODR) | moved | 8: that chapter explains ODR |
| 62 | So writing 1 to BR0 drives pin 0 low, while writing 0 to BR0 leaves ODR0 and the pin unchanged | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | To drive the pin high, write 1 to BS0: BSy does the opposite of BRy | kept | Figure fig-register-page and Reading a page of the manual |
| 62 | Memory mapping, registers and register mapping were all groundwork for wrapping registers in C, shown through a worked example | kept | Opening |
| 62 | Example 1: make GPIOB pin 5 output low. Find which bus GPIOB is on, get its base from the bus base plus offset, then get its register addresses from that base | kept | Finding the address |
| 62 | Step (1), wrapping bus and peripheral base addresses: define the registers with C macros | kept | Giving things names |
| 62 | Code: #define PERIPH_BASE ((unsigned int)0x40000000), the peripheral base, which is the base of Block 2 | kept | Giving things names |
| 62 | Code: #define APB2PERIPH_BASE (PERIPH_BASE + 0x00010000): APB1 is the first bus in Block 2, and APB2 is that base plus an offset | kept | Giving things names |
| 63 | Code: #define GPIOB_BASE (APB2PERIPH_BASE + 0x0C00): GPIOB is on APB2, so add the port's offset | kept | Giving things names |
| 63 | Code: GPIOB_CRL, CRH, IDR, ODR, BSRR, BRR, LCKR each defined as *(unsigned int*)(GPIOB_BASE + 0x00 to 0x18); CRL is the first register, so it sits at GPIOB_BASE | kept | Giving things names defines three, and One struct for all the ports lists all seven |
| 63 | Code: with the addresses known, read and write through pointers. PB5 low: *(unsigned int *)GPIOB_BSRR = (0x01<<(16+5)); (bug: the macro already dereferences) | kept | Giving things names, corrected |
| 63 | Code: PB5 high: *(unsigned int *)GPIOB_BSRR = (0x01<<5); (same bug) | kept | Giving things names, corrected |
| 63 | Warning: the compiler sees the address as just a number, so it must be cast to (unsigned int *); then a leading * accesses the contents at that address | kept | Talking to it in C |
| 64 | Figure: the manual's GPIOx_BSRR description again: offset 0x10, reset value 0x0000 0000, BR15 to BR0 and BS15 to BS0 all write only, accessed as a word which it calls 16 bits (a word is 32), and BSy wins if both BSy and BRy are set | kept | Figure fig-register-page; word access is dropped, since our code always writes 32 bits |
| 64 | Note from the author: register reading has now been explained twice and will not be explained again | dropped | A remark, not a teaching point |
| 64 | Bits 16 to 31 are BR0 to BR15 and drive pins 0 to 15 low; writing 1 acts, writing 0 does nothing | kept | Talking to it in C, and the bit explorer |
| 64 | Why 0x01<<(16+5): BR5 is bit 5 (counting from 0) of the upper half; 16 picks the upper half, 5 the bit inside it, and we shift a 1 to that position | kept | Talking to it in C, and the bit explorer |
| 64 | Tip: if it is not clear, work it out on paper; driving PB5 high works the same way | kept | The bit explorer works it out |
| 64 | Code: reading also uses *: unsigned int temp; temp = *(unsigned int *)GPIOB_IDR; (same double dereference bug) | kept | Talking to it in C, corrected |
| 64 | The register data is saved in temp; a variable must be declared before it is used | kept | Talking to it in C, corrected |
| 64 | Step (2), wrapping the registers: one set of macros per port would be far too much, since GPIOA, GPIOB and the rest have the same registers at different addresses, so use a C struct | kept | One struct for all the ports |
| 64 | Code: typedef unsigned int uint32_t; and typedef unsigned short int uint16_t; (unsigned 32 and 16 bit types) | dropped | We write unsigned int, so there is nothing extra to learn |
| 65 | Code: typedef struct { CRL, CRH, IDR, ODR, BSRR, BRR as uint32_t; LCKR as uint16_t (should be 32 bit) } GPIO_TypeDef; with each register's name and offset in comments (0x00 to 0x18) | kept | One struct for all the ports, corrected |
| 65 | The struct has 7 members named after the registers. C stores members one after another: a 32 bit member takes 4 bytes, a 16 bit member 2 bytes | kept | One struct for all the ports |
| 65 | If the struct starts at 0x4001 0C00 (CRL), CRH is at 0x4001 0C00 + 0x04, because CRL takes 4 bytes; the others follow as the comments show | kept | One struct for all the ports |
| 65 | These offsets match the GPIO register offsets one for one, so setting the start address fixes every member and registers can be accessed as struct members | kept | One struct for all the ports |
| 65 | Code: GPIO_TypeDef * GPIOx; GPIOx = GPIOB_BASE; GPIOx->BSRR = (1<<(16+5)); declare a struct pointer, point it at GPIOB, write BSRR with -> (the assignment needs a cast) | kept | One struct for all the ports |
| 65 | Simpler still: define macros that are GPIO_TypeDef pointers to each port's base address, and use them directly | kept | One struct for all the ports |
| 65 | Code: #define GPIOA ((GPIO_TypeDef *) GPIOA_BASE), and the same for GPIOB to GPIOG | kept | One struct for all the ports |
| 65 | Code: final form, PB5 low: GPIOB->BSRR = (1<<(16+5)); | kept | One struct for all the ports |
| 66 | GPIO was only the example: other peripherals are wrapped the same way | kept | One struct for all the ports |
| 66 | Later experiments use ST's firmware library, which already wraps every peripheral, so we only call it; this analysis was to show how C wraps registers | kept | One struct for all the ports |
