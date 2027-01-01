# Coverage: chapter 42

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 582 | Chapter 42 is called "STM32 internal FLASH experiment" | kept | The title and the introduction |
| 582 | Follows the SPI flash chapter: same experiment, now with the chip's own flash, which also keeps data without power | kept | The title and the introduction |
| 582 | What the program does: KEY_UP writes internal flash, KEY1 reads, data shown on LCD and serial assistant, DS0 blinks | kept | Don't wear out the flash and The LED with a memory, as a setting |
| 582 | Chapter map: 42.1 internal flash, 42.2 steps, 42.3 hardware, 42.4 software, 42.5 results | dropped | Our page has its own contents list |
| 583 | Flash size depends on the model, from 16 KB to 1024 KB; the F103ZET6 has 512 KB and is high density | kept | The introduction |
| 583 | Figure (table): high density layout: 256 pages of 2 KB at 0x08000000 to 0x0807FFFF, system memory 2 KB at 0x1FFFF000, option bytes 16 at 0x1FFFF800, flash interface registers from 0x40022000 (ACR, KEYR, OPTKEYR, SR, CR, AR, reserved, OBR, WRPR) | kept | The same flash, bigger pages, without the table |
| 583 | The flash module has three parts: main memory, information block, interface registers | dropped | We only use the main memory |
| 583 | Main memory holds code and constants (const); high density has 2 KB pages, low and medium density 1 KB pages | kept | The same flash, bigger pages |
| 583 | Main memory starts at 0x08000000; with BOOT0 and BOOT1 at GND the chip runs from there | kept | The same flash, bigger pages; the BOOT jumpers are in 2 and 4 |
| 583 | Information block: ST's bootloader for serial download, run with BOOT0 at 3.3 V and BOOT1 at GND | kept | The LED with a memory, Broccoli |
| 583 | Information block: user option bytes set write and read protection; not covered | kept | What we changed |
| 583-584 | Interface registers control reading and writing of the flash | dropped | A detail of the registers, the library takes care of it |
| 584 | The FPEC controller manages programming and erasing; the high voltage is made inside the chip | dropped | A detail of the registers, the library takes care of it |
| 584 | While a write or erase runs, any flash read stalls the bus until it finishes, so no code or data can be read then | kept | Write it down, sleepy cauliflower |
| 584 | Reading goes through the I-Code or D-Code bus; data reads use D-Code | moved | 3: The roads inside |
| 584 | Wait states must be set in FLASH_ACR according to HCLK and supply voltage; below 2.1 V the prefetch buffer must be off | dropped | SystemInit does this, and the numbers in the original are for a different chip |
| 584 | Figure (table): wait states 0 to 7 against HCLK (up to 168 MHz) and four voltage ranges | dropped | SystemInit does this, and the numbers in the original are for a different chip |
| 584 | LATENCY[2:0] sets the wait states; text: after reset the clock is the 16 MHz RC and LATENCY is 0 | dropped | SystemInit does this, and the numbers in the original are for a different chip |
| 584 | Text: at 3.3 V set LATENCY to 3 before switching to 72 MHz, or flash access fails and the program hangs | dropped | SystemInit does this, and the numbers in the original are for a different chip |
| 584-585 | Reading flash is just a pointer: data = *(vu32*)addr; vu16 reads a half word; byte, half word and word sizes | kept | The same flash, bigger pages and Write it down |
| 585 | The FPEC has seven 32-bit registers: KEYR, OPTKEYR, CR, SR, AR, OBR, WRPR | dropped | A detail of the registers, the library takes care of it |
| 585 | Three key values: RDPRT 0x000000A5, KEY1 0x45670123, KEY2 0xCDEF89AB | kept | Write it down, the two that we need |
| 585 | After reset the FPEC is locked; writing KEY1 then KEY2 to FLASH_KEYR unlocks FLASH_CR | kept | Write it down |
| 585 | Programming is always 16 bits: with PG set, a half word write starts it; other sizes cause a bus error | kept | The same flash, bigger pages |
| 585 | While BSY is 1, any read or write of the flash stalls the CPU | kept | Write it down, sleepy cauliflower |
| 585-586 | The target must be erased (0xFFFF) before programming, otherwise PGERR in FLASH_SR warns | kept | The same flash, bigger pages |
| 586 | Figure: programming flowchart (LOCK, unlock, PG, write half word, wait BSY, verify) | dropped | A detail of the registers, the library takes care of it |
| 586 | Six programming steps: unlock, check BSY, set PG, write the half word, wait BSY = 0, read back and verify | dropped | A detail of the registers, the library takes care of it |
| 586 | Two kinds of erase: page erase and mass erase | dropped | Our functions do not need it |
| 586 | Figure: page erase flowchart | dropped | A detail of the registers, the library takes care of it |
| 586-587 | Seven page erase steps: unlock, check BSY, set PER, page address in FLASH_AR, set STRT, wait BSY = 0, verify | dropped | A detail of the registers, the library takes care of it |
| 587 | Only page erase is used; mass erase is not covered | dropped | We never erase the whole chip |
| 587 | Registers are not covered; see the flash programming reference manual on the disc | dropped | We tell what's needed here |
| 587 | The library functions are in stm32f10x_flash.c and .h | kept | The LED with a memory |
| 587 | Code: FLASH_Unlock() (writes the key sequence for you) and FLASH_Lock() after writing | kept | Write it down |
| 587-588 | Code: FLASH_ProgramWord, FLASH_ProgramHalfWord, FLASH_ProgramOptionByteData prototypes | kept | Write it down |
| 588 | A word write is two 16-bit writes (address plus 2); an 8-bit option byte write also uses two addresses; the functions follow the steps above, worth reading | dropped | Our functions do not need it |
| 588 | Code: FLASH_ErasePage, FLASH_EraseAllPages, FLASH_EraseOptionBytes and what each erases | kept | Write it down, only pages |
| 588 | Code: FLASH_GetStatus and the FLASH_Status enum (busy, program error, write protect error, complete, timeout) | dropped | Our functions do not need it |
| 588-589 | Before each operation, wait for the previous one to finish | kept | Write it down |
| 589 | FLASH_WaitForLastOperation(Timeout) returns the status; mostly used inside the library | dropped | Our functions do not need it |
| 589 | The library has no read function, so write one with a pointer | kept | Write it down |
| 589 | Code: STM32_FLASH_ReadHalfWord, address must be a multiple of 2 | kept | Write it down |
| 589 | Hardware used: DS0, KEY_UP and KEY1, serial port 1, TFTLCD, internal flash | kept | The LED with a memory |
| 589-590 | Those circuits were shown before; internal flash needs only software; role of each part | kept | The LED with a memory |
| 590 | Program outline: read function, write function, main; no init needed | kept | The order of the sections |
| 590 | Project 34 adds stm32_flash.c in APP and stm32f10x_flash.c in the library group; add the include path | kept | The LED with a memory |
| 590-591 | Code: STM32_FLASH_Read(address, u16 buffer, count of half words), address advances by 2 | dropped | A pointer is enough |
| 591 | Explanation of its three parameters; the count is in half words | kept | Write it down |
| 591 | Code: STM32_FLASH_ReadHalfWord shown again | kept | Write it down |
| 591-593 | Code: STM32_FLASH_Write: page size 1024 or 2048 by flash size, one page RAM buffer, address range check, unlock, read the page, erase and merge if any target is not 0xFFFF, else write directly, move to the next page, lock | kept | Don't wear out the flash and What we changed |
| 593 | Same idea as the SPI flash write of the previous chapter | kept | Don't wear out the flash and What we changed |
| 593 | Warning: write only to pages outside the program's own code, or the program is destroyed and hangs; usually use the last pages | kept | Don't saw off the branch you're sitting on |
| 593 | Warning: the write address must be a multiple of 2 | kept | The same flash, bigger pages |
| 593-595 | Code: main: save address 0x08070000, string "www.prechin.net", init, LCD titles, KEY_UP writes and shows and prints, KEY1 reads and shows and prints, DS0 toggles | kept | The LED with a memory, as a setting |
| 595 | Explanation of main | kept | The LED with a memory, as a setting |
| 595 | Red warning: the start address must be even and in a page above the code, or an erase may wipe part of the program | kept | Don't saw off the branch you're sitting on |
| 595 | DS0 blinks every 200 ms to show the system runs | kept | The LED with a memory |
| 595 | Result: download, DS0 blinks, KEY_UP shows the written data, KEY1 reads it back; set up the serial assistant to see messages | kept | The LED with a memory |
| 596 | Figure: photo of the LCD with the Write and Read lines | dropped | Our program needs no screen |
| 596 | Warning: be careful with your own flash code, a locked chip is a lot of trouble | kept | The LED with a memory, Broccoli |
| 596 | Homework: redo the previous chapter's homework with internal flash | kept | Your turn |
