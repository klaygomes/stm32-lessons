# Coverage: chapter 54

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 816 | Chapter 54 "Serial IAP experiment": IAP (in-application programming) is supported by many MCUs, STM32 included; it builds on the internal flash self-programming chapter and uses the serial port | kept | The introduction |
| 816 | What the program does: show a prompt screen, wait for an APP over serial (no checksum, received in one go), then run it | kept | The loader |
| 816 | Keys: KEY0 runs a received SRAM APP; KEY_UP stores a FLASH APP to flash and KEY1 then runs it; KEY2 clears the received APP; DS0 shows the program runs | kept | The loader |
| 816 | Chapter map 54.1 to 54.4: IAP, hardware, software, result | dropped | Our page has its own contents list |
| 817 | IAP definition: the user's own program writes part of user flash while running, so firmware can be updated after release through a communication port | kept | The introduction |
| 817 | Two projects are needed: the first does no normal work, only receives code or data (USB, USART and so on) and updates the second; the second is the real application | kept | The introduction |
| 817 | Both live in user flash; after power-up the first runs: (1) check whether an update is needed, (2) if not go to 4, (3) update, (4) jump to the second | kept | The introduction and the sleepy cauliflower; ours waits for a button |
| 817 | The first program must be flashed by other means (JTAG or ISP); the second can be loaded by the first through IAP or flashed together with it, and updated later through IAP | kept | The loader, it goes in with flash-usb |
| 817 | Names: Bootloader and APP; Bootloader normally sits at the lowest addresses with the APP after it; several APPs are possible with enough flash, only one is discussed | kept | The introduction and Two programs, one chip |
| 817 | The APP can run from flash or from SRAM; the chapter makes one of each | kept | Two programs, one chip |
| 818 | Figure: normal program flow with addresses 0x08000000, 0x08000004 (reset vector), 0x08000004+n (handlers), 0x08000004+N (main), vector entries Reset, NMI, HardFault, and arrows 1 to 5 | kept | Two programs, one chip, as a simulated board |
| 818 | Flash starts at 0x08000000 and programs are normally written there | kept | Two programs, one chip |
| 818 | Cortex-M3 answers interrupts through a vector table; at start the reset vector is taken from it; the text says the table starts at 0x08000004 | kept | Take your vector table with you (see errata.md) |
| 818 | Hardware moves PC to the table on an interrupt and fetches the handler address for that source | kept | Take your vector table with you (see errata.md) |
| 818 | Flow explained: (1) reset vector read at 0x08000004 and reset handler runs, (2) it goes to main, an endless loop, (3) an interrupt sends PC back to the table, (4) the matching handler runs, (5) return to main | kept | Take your vector table with you; the way of an interrupt is in the chapter about interrupts |
| 819 | Figure: flow with IAP, showing two vector tables, the IAP main, the IAP step, the new table at 0x08000004+N+M, new main at 0x08000004+N+M+n, arrows 1 to 6 | kept | The diagram and The jump |
| 819 | After reset the IAP program starts as usual; after writing the new APP (grey area, reset vector at 0x08000004+N+M) it reads the new reset vector, runs the new reset handler and the new main | kept | The diagram and The jump |
| 819 | There are now two vector tables in flash at different places | kept | Take your vector table with you |
| 819 | On an interrupt in the APP the text says PC still goes to the table at 0x08000004, then jumps to the new handler using the vector table offset we set | kept | Take your vector table with you (see errata.md) |
| 820 | Then the handler returns to the APP's main (arrows 5 and 6) | kept | Take your vector table with you |
| 820 | Two requirements: the new program starts at an offset x after the IAP program, and its vector table is moved by the same x | kept | A program that lives somewhere else and Take your vector table with you |
| 820 | Two APPs (FLASH and SRAM); the SRAM case works the same, only the vector table address is in SRAM | kept | A program that lives somewhere else and Take your vector table with you |
| 820 | FLASH APP start address: in any earlier project open Options for Target, Target tab | dropped | We build with a Makefile, not with Keil |
| 820 | Figure: Target tab for FLASH APP: IROM1 0x8010000 size 0x70000, IRAM1 0x20000000 size 0x10000 | dropped | We build with a Makefile, not with Keil |
| 820 | Default IROM1 is 0x08000000 size 0x80000 (512K, the STM32F103ZET6 flash) | kept | A program that lives somewhere else |
| 820 | Set Start 0x08010000 (offset 0x10000, 64K), leaving 0x80000 - 0x10000 = 0x70000 (448K) for the APP | kept | A program that lives somewhere else |
| 821 | 64K is chosen by Bootloader size (about 15K); the APP only has to start after it, at an offset that is a multiple of 0x200 (Cortex-M3 Definitive Guide p. 104); 64K leaves room for Bootloader changes | kept | Two programs, one chip and Take your vector table with you |
| 821 | Figure: Target tab for SRAM APP: IROM1 0x20001000 size 0xC000, IRAM1 0x2000D000 size 0x3000 | dropped | We build with a Makefile, not with Keil |
| 821 | SRAM APP code at 0x20001000 (offset 0x1000), size 0xC000 (48K) | kept | A program that lives somewhere else and A buffer in the RAM |
| 821 | SRAM is 64K, so IRAM1 starts at 0x2000D000 with 0x3000 (12K) | kept | A program that lives somewhere else and A buffer in the RAM |
| 821 | SRAM split: first 4K Bootloader, next 48K APP code, last 12K APP data; may be changed, keeping the offset a multiple of 0x200 (here 0x1000) | kept | A program that lives somewhere else and A buffer in the RAM |
| 822 | SystemInit also sets the vector table; code step: at its end, #ifdef VECT_TAB_SRAM writes SCB->VTOR = SRAM_BASE or VECT_TAB_OFFSET, else FLASH_BASE or VECT_TAB_OFFSET | kept | Take your vector table with you |
| 822 | VTOR register holds the vector table start; VECT_TAB_SRAM is undefined by default, so the flash line runs | kept | Take your vector table with you |
| 822 | Code step, FLASH APP: first line of main is SCB->VTOR = FLASH_BASE or 0x10000 | kept | Take your vector table with you, one line for both |
| 822 | Code step, SRAM APP: first line of main is SCB->VTOR = SRAM_BASE or 0x1000 | kept | Take your vector table with you, one line for both |
| 822 | With both settings the APP can be built, as long as it fits the flash and SRAM sizes set | kept | A program that lives somewhere else |
| 822 | Keil outputs .hex by default; IAP wants .bin (reader is told to look up the difference) | kept | A program that lives somewhere else |
| 822 | fromelf.exe converts .axf to .bin; said to be in Keil's ARM\BIN40 folder; syntax fromelf [options] input_file | dropped | We build with a Makefile, not with Keil; objcopy makes the .bin |
| 822 | Reference document on the vendor disc: STM32 IAP study material, "how MDK generates a bin file" | dropped | We build with a Makefile, not with Keil; objcopy makes the .bin |
| 823 | Keil step: Options for Target, User tab, After Build/Rebuild, tick Run #1: D:\YZ\KEIL5\ARM\ARMCC\bin\fromelf.exe --bin -o .\Obj\Template.bin .\Obj\Template.axf | dropped | We build with a Makefile, not with Keil; objcopy makes the .bin |
| 823 | Figure: User tab with the Run #1 command | dropped | We build with a Makefile, not with Keil; objcopy makes the .bin |
| 823 | Warning: change the fromelf path to your own Keil folder, and the .axf name if different; the .bin appears in Obj next to the .axf | dropped | We build with a Makefile, not with Keil; objcopy makes the .bin |
| 823 | Send the .bin to the MCU to do the upgrade | dropped | We build with a Makefile, not with Keil; objcopy makes the .bin |
| 823 | APP build recap: (1) set start address and size, (2) set vector table offset with SCB->VTOR, (3) run fromelf after build to make .bin | kept | A program that lives somewhere else and Take your vector table with you |
| 824 | The .bin APP is loaded by the Bootloader; open the two APP projects to see the settings | kept | A program that lives somewhere else and Take your vector table with you |
| 824 | Hardware used: DS0, keys KEY_UP, KEY2, KEY1, KEY0, serial port 1, TFTLCD; circuits covered in earlier chapters (no pins or jumpers given) | kept | The loader |
| 824 | Roles: DS0 status; KEY_UP stores the received APP in flash; KEY1 runs the flash APP; KEY0 runs the SRAM APP; KEY2 clears the received flash APP; LCD displays | kept | The loader |
| 824 | Software section repeats the behaviour (no checksum, one-shot reception, key actions, DS0) | kept | The loader |
| 824 | Three programs: Bootloader, FLASH APP (the vendor's touch screen experiment, at 0x08010000), SRAM APP (the FSMC TFTLCD experiment, at 0x20001000) | kept | A program that lives somewhere else, with a smaller program that needs no screen |
| 825 | Bootloader is modified from the internal flash experiment; only the Bootloader code is explained, the two APPs are left to the source | kept | The loader |
| 825 | New IAP group in the project with iap.c and its header (text writes isp.h) | kept | The loader |
| 825 | Code step: iap.c includes, jump2app function pointer, u16 iapbuf[1024] (2K) | kept | The jump |
| 825 | Code step: assembly function MSR_MSP sets the main stack pointer from r0 and returns | kept | The jump |
| 825 | Code step: iap_write_appbin(address, buffer, size): joins bytes into half words, low byte first | kept | Is that really a program?, copy |
| 826 | When 1024 half words are collected, write them with STM32_FLASH_Write and advance the address by 2048; write any remainder at the end | kept | Is that really a program?, copy |
| 826 | Code step: iap_load_app: check the first word is a valid stack top ((value and 0x2FFE0000) equals 0x20000000) | kept | Is that really a program? |
| 826 | The second word is the reset address; set MSP from the first word and jump to the APP | kept | The jump |
| 826 | usart.h changed: USART1_REC_LEN is 55K, the largest APP that can be received; new USART1_RX_CNT counts bytes; USART1_RX_STA no longer used | kept | A buffer in the RAM, with 48 KB |
| 826 | Code step: USART1_RX_BUF placed at fixed address 0x20001000 with __attribute__((at)); RX_STA and RX_CNT declared | kept | A buffer in the RAM, with 48 KB |
| 827 | Code step: USART1 interrupt stores each received byte while the count is below the limit | kept | A buffer in the RAM, with 48 KB |
| 827 | The buffer address equals the SRAM APP start address; all data goes into the buffer and is counted | kept | A buffer in the RAM |
| 827 | Code step: main includes; variables t, key, oldcount, applenth, clearflag | kept | The loader |
| 827 | Code step: init SysTick 72, priority group 2, LED, USART1 at 115200, TFTLCD, keys | kept | The loader |
| 828 | Code step: LCD text PRECHIN STM32F1, www.prechin.net, IAP Test and the four key hints, red, then blue font | kept | The loader, in the serial window |
| 828 | Code step: reception is finished when the count has not changed for one loop (about 10 ms); save length, reset count, print "user program received" and the length in bytes | kept | A buffer in the RAM, we wait 200 ms |
| 828 | Code step: every 30 loops (about 300 ms) toggle LED1 and count down clearflag; at zero clear the status line | dropped | DS1 says that a letter is there; there is no line to clear |
| 828 | Code step: KEY_UP with data: print "updating firmware", show "Copying APP2FLASH..." | kept | The loader, move |
| 828 | Check that the word at 0x20001004 is 0x08xxxxxx before flashing | kept | The loader, move |
| 829 | If valid, write to FLASH_APP1_ADDR and show "Copy APP Successed!!"; else "Illegal FLASH APP!"; with no data show "No APP!"; clear the line after 7 x 300 ms | kept | The loader, move |
| 829 | Code step: KEY2 with data: print "firmware cleared", show "APP Erase Successed!" and set length to 0 (nothing in flash is erased); else "No APP!" | kept | The loader (see errata.md) |
| 829 | Code step: KEY1: check the reset vector at FLASH_APP1_ADDR+4 is 0x08xxxxxx, then iap_load_app, else "Illegal FLASH APP!" | kept | The loader |
| 830 | Code step: KEY0: check the word at 0x20001004 is 0x20xxxxxx, then iap_load_app(0x20001000), else "Illegal SRAM APP!" | kept | The loader |
| 830 | A Bootloader should be as small as possible, so unused .c files were removed | kept | The loader, without printf, less than 7 KB |
| 830 | Figure: project tree (User, Startup, StdPeriph_Driver, CMSIS, APP: led, tftlcd, key, stm32_flash; Public: system, SysTick, usart; IAP: iap.c) and build size Code=7396 RO=7480 RW=52 ZI=62412 | kept | The loader, without printf, less than 7 KB |
| 831 | The Bootloader is still about 15K, mostly LCD driver and printf; both could be removed, kept here for the demonstration | kept | The loader, without printf, less than 7 KB |
| 831 | Two example APP projects are supplied in the experiment folder | kept | A program that lives somewhere else |
| 831 | Warning: FLASH APP must start at 0x08010000 and SRAM APP at 0x20001000 | kept | Two programs, one chip |
| 831 | Result after download: LCD shows the title and the four key hints (photo) | kept | You've got mail, in the serial window |
| 831 | Send a FLASH or SRAM APP over serial | kept | You've got mail, with cat or copy |
| 831 | Figure and step: in the serial tool (SSCOM) set file sending to continuous, no delay between 256-byte blocks | kept | You've got mail, with cat or copy |
| 832 | Figure: SSCOM window; a 32604-byte Template.bin sent at 115200 (about 2 s), board replies received and length 32604 bytes | kept | You've got mail, with cat or copy |
| 832 | Steps: find the USB serial port number (COM3 here, CH340), open it at 115200, open the .bin, send file | kept | You've got mail, with cat or copy |
| 832 | Warning: the file dialog shows only .txt by default, choose all files | dropped | We do not use that program |
| 832 | After reception run with KEY0 or KEY1 (FLASH APP must first be stored with KEY_UP) | kept | You've got mail |
| 832 | Homework heading is present but no task is given | dropped | Nothing to keep; we wrote our own tasks |
