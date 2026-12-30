# Coverage: chapter 45

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 647 | Chapter 45 is called "FSMC external SRAM experiment" | kept | The title |
| 647 | FSMC was met in the TFTLCD chapter; it can also add memory | kept | It just gets an address |
| 647 | The F103ZET6 has 64 KB of SRAM, enough usually, not for algorithms or a GUI; the board adds a 1 MB IS62WV51216 | kept | The introduction |
| 647 | What the program does: test the SRAM capacity, KEY_UP writes and KEY1 reads, DS0 blinks | kept | A megabyte full of prime numbers, with primes instead of buttons |
| 647 | Reading: the FSMC TFTLCD chapter and the IS62WV51216 datasheet on the disc | kept | It just gets an address, linked to 40 |
| 647 | Chapter map: 45.1 chip, 45.2 FSMC setup, 45.3 hardware, 45.4 software, 45.5 results | dropped | Our page has its own contents list |
| 648 | IS62WV51216, made by ISSI: CMOS static RAM, 512K x 16, 1 MB | kept | The introduction |
| 648 | Features: 45 or 55 ns access; 36 mW typical operating and 12 uW typical standby | dropped | We tell the 55 ns; the power does not matter here |
| 648 | Features: TTL compatible, fully static (no refresh, no clock), three-state outputs, high and low byte control | kept | The introduction and It just gets an address |
| 648 | Figure: 44-pin package pinout | dropped | The chip is already on the board |
| 648 | Figure (table): pin functions A0-A18, I/O0-I/O15, CS1 and CS2, OE, WE, LB (I/O0-7), UB (I/O8-15), NC, VDD, GND | kept | It just gets an address |
| 649 | 19 address lines for 512K (1K = 1024), 16 data lines; CS2 active high, CS1 active low; OE read, WE write; UB and LB pick the byte | kept | It just gets an address |
| 649 | The chip is wired to the FSMC; schematic later, datasheet for more | kept | It just gets an address |
| 649 | FSMC Bank1 region 3 drives it | kept | It just gets an address |
| 649 | The LCD used different read and write timings; SRAM read and write times are about equal, so one timing serves both | kept | It just gets an address |
| 649 | FSMC steps were explained in the TFTLCD chapter; functions are in stm32f10x_fsmc.c and .h | kept | It just gets an address and A megabyte full of prime numbers |
| 649 | Code: enable the FSMC clock (AHB) and ports D, E, F, G; pins as alternate function push-pull | kept | It just gets an address |
| 650 | Step 2: mode A, 16 bits, one timing register; FSMC_NORSRAMInit prototype | kept | It just gets an address |
| 650 | Step 3: FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM3, ENABLE) | kept | It just gets an address |
| 650 | Region 3 means HADDR[27:26] = 10, so the memory starts at 0x68000000 | kept | It just gets an address |
| 650 | Hardware used: DS0, KEY_UP and KEY1, serial port 1, TFTLCD, IS62WV51216 | kept | A megabyte full of prime numbers |
| 651 | Figure: schematic U12: address, data, byte, OE, WE, CE nets with pin numbers, R65 10K pull-up on CE, C92 and C93 100 nF | kept | It just gets an address, in words |
| 651 | Wiring: A0-A18 to FSMC_A0-A18, I/O0-15 to FSMC_D0-D15, UB and LB to NBL1 and NBL0, OE to NOE, WE to NWE, CE to NE3; port pins in the board schematic | kept | It just gets an address |
| 651 | Tip: address lines may be wired in any order, data lines must not be shuffled or data is wrong | kept | Sleepy cauliflower, and corrected in What we changed |
| 651 | Role of DS0, the keys, LCD and serial port | kept | The order of the sections |
| 651-652 | Program outline: init region 3, read and write functions, capacity test, main | kept | The order of the sections |
| 652 | Project 37 adds sram.c in APP and stm32f10x_fsmc.c in the library group; add the include path | kept | A megabyte full of prime numbers |
| 652 | The chip select is FSMC_NE3, region 3, so region 3 must be initialized | kept | It just gets an address |
| 652-653 | Code: FSMC_SRAM_Init, clocks and pins: PG10 (NE3), PE0 and PE1 (NBL), PD4 and PD5 (NOE, NWE), data and address pins on ports D, E, F, G | kept | It just gets an address |
| 653 | Code: timing: address setup 0 (comment says 1 HCLK), hold unused in mode A, data setup 8 (9 HCLK), turnaround, clock divide, latency 0, mode A | kept | It just gets an address |
| 653-654 | Code: NORSRAM init: region 3, no address mux, SRAM, 16 bits, no burst, no wait, write enabled, extended mode off, same timing for both; init and enable | kept | It just gets an address |
| 654 | Explanation of the init function | kept | It just gets an address |
| 654-655 | Code: FSMC_SRAM_WriteBuffer and FSMC_SRAM_ReadBuffer move n bytes from an offset | dropped | The compiler does this for our variables |
| 655 | Bank1_SRAM3_ADDR is defined as 0x68000000 in sram.h | kept | It just gets an address |
| 655 | With a 16-bit memory HADDR is shifted right by one; the address still steps by 1 because data is 8-bit and UB and LB pick the byte | kept | It just gets an address, the two wires for the halves |
| 655-656 | Code: ExSRAM_Cap_Test: from 1 KB, write 0xF0 and read it back every 1 KB, count until a mismatch or 1 MB, show and print the KB | kept | A megabyte full of prime numbers, a stricter test |
| 656 | Explanation: 1024 successful steps of 1 KB mean the SRAM is good | kept | A megabyte full of prime numbers, a stricter test |
| 656-658 | Code: main: text "www.prechin.net", init, titles, capacity test, KEY_UP writes at offset 0, KEY1 reads, LCD and serial output, DS0 toggles | kept | A megabyte full of prime numbers |
| 659 | Explanation of main; DS0 blinks every 200 ms | kept | A megabyte full of prime numbers |
| 659 | Result: DS0 blinks, LCD shows 1024 KB, keys write and read | kept | A megabyte full of prime numbers |
| 659 | Figure: photo of the LCD with capacity, Write and Read lines | dropped | Our program needs no screen |
| 659 | Note: data in external SDRAM (a slip for SRAM) is lost at power off | kept | The introduction |
| 659 | Homework: heading present but no task is given | kept | Your turn, with our own tasks |
