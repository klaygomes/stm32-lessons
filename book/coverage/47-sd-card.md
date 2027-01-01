# Coverage: chapter 47

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 671 | Chapter 47 "SDIO SD card experiment": an SD card is a good mass store; the board has a TF card socket; SD cards work over SPI or SDIO, and this uses SDIO | kept | The title and the introduction |
| 671 | What the program does: detect the card at power up, show capacity and type on the TFTLCD, blink DS0 | kept | Is anybody in the slot? |
| 671 | Reading (reference manual SDIO chapter, above all the registers); chapter map 47.1 to 47.5 | kept | Linked from the tip of SDIO |
| 672 | SDIO links the AHB peripheral bus to MMC, SD, SD I/O and CE-ATA devices | kept | A card is a computer, too |
| 672 | Features: MMC 4.2 with 1, 4 or 8 bits (backward compatible), SD memory 2.0, SD I/O 2.0 with 1 or 4 bits, CE-ATA 1.1, up to 48 MHz in 8-bit mode, output enables for external drivers | dropped | Our driver only knows SD cards |
| 672 | Where the specifications are published: the MMCA, SD Association and CE-ATA web sites | dropped | Our driver only knows SD cards |
| 672 | One SD, SDIO or MMC 4.2 card at a time, but several MMC 4.1 or older cards | dropped | Our driver only knows SD cards |
| 672-673 | The bus works by command and response; some operations carry data tokens; SD data moves in blocks, MMC in blocks or streams, CE-ATA in blocks | kept | A card is a computer, too and Sending a command |
| 673 | Figure: "no response" and "no data" operations on the CMD line | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 673 | Figure: multiple block read: command, response, data blocks each with CRC, stop command | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 673 | Figure: multiple block write, with busy periods after blocks and a stop command | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 673 | While the card signals busy (D0 held low) SDIO sends no data; every block operation starts with a command and a response | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 674 | Application commands (ACMD) and general commands (GEN_CMD) | kept | Sending a command, the special questions |
| 674 | CMD55 makes the next command application specific; same numbering as normal commands; if no such ACMD exists it is read as the normal command (examples ACMD13 and CMD7) | kept | Sending a command, the special questions |
| 674 | A command starts an operation: sent to one card (addressed) or all (broadcast), serial on CMD, always 48 bits, half duplex | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 674 | Figure (table): command frame: start 0, transmission 1, 6-bit index, 32-bit argument, CRC7, end 1 | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 674 | A response answers a command on the CMD line: 48-bit short or 136-bit long, both CRC checked | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 674-675 | Note: for responses without CRC (CMD1) the driver must ignore the CRC fail status | kept | Sending a command, CCRCFAIL |
| 675 | Figure (tables): short response (48-bit) and long response (136-bit, CID or CSD) layouts | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 675 | The command register holds the 6-bit index and type, deciding whether a response comes and its length | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 675 | Figure (table): command path flags CMDREND, CCRCFAIL, CMDSENT, CTIMEOUT, CMDACT | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 675 | Four command types: broadcast (bc), broadcast with response (bcr), addressed without data (ac), addressed with data (adtc) | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 676 | SDIO is two parts, AHB interface and SDIO adapter; figure with CK, CMD, D[7:0], HCLK/2, SDIOCLK, interrupt and DMA requests | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 676 | The adapter does the card functions (clock, command, data); the AHB interface accesses its registers and raises interrupt and DMA requests | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 676 | D0 is used by default; the host may widen the bus after initialization; MMC 1, 4 or 8 lines (3.31 and older only 1), SD 1 or 4; data lines are push-pull | kept | Initialising the card, the four wires at the end |
| 676 | CMD modes: open drain for initialization of MMC 3.31 and older, push-pull for command transfer | dropped | Our driver only knows SD cards |
| 676 | SDIO_CK carries one bit per clock on CMD and data; limits: MMC 3.31 0-20 MHz, MMC 4.x 0-48 MHz, SD 0-25 MHz | kept | Sending a command and Initialising the card, the slow and the fast beat |
| 676-677 | Two clocks: adapter SDIOCLK 48 MHz and APB2 PCLK2 ("usually 90 MHz") | dropped | Numbers of a different chip; ours has 72 MHz for both |
| 677 | Condition: PCLK2 frequency at least 3/8 of SDIO_CK | dropped | Numbers of a different chip; ours has 72 MHz for both |
| 677 | The adapter is the bus master with five units: register block, control unit, command path, data path, data FIFO; figure with the PCLK2 and SDIOCLK domains | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 677 | Register block holds all registers and makes the clear signals for static flags (write 1 in the clear register) | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 677-678 | Control unit: power management and clock divider; three power phases (off, power up, on); figure | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 678 | Power management disables bus outputs in power off and power up; SDIO_CK can be divided or bypassed | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 678 | No clock output after reset, during power off or power up, or in power save with an idle bus (8 clocks after idle) | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 678 | Command path sends commands and receives responses; figure with shift register, CRC, timer, flags | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 678-679 | Command path state machine (CPSM): starts on writing the command register with enable set; sets flags, goes idle or waits for the response and checks CRC; figure of states | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 679 | A timer runs in the wait state; on timeout the flag is set and the machine goes idle | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 679-680 | Data path: bus width set in the clock control register: 1, 4 or 8 bits per clock; figure | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 680 | Data path state machine (DPSM): send goes through Wait_S until the FIFO has data; receive waits in Wait_R for a start bit; runs on SDIO_CK, rising edge; figure of six states | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 680 | Data FIFO: 32 words of 32 bits, in the PCLK2 domain, signals resynchronized from SDIOCLK | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 680-681 | SDIO_STA bits TXACT and RXACT (never both 1); FIFO empty and full flags can raise interrupts and DMA requests | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 681 | AHB interface: data path, register decoder and interrupt and DMA logic; interrupt raised by any selected flag, chosen in the mask register | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 681 | Pointer to the reference manual for detail; SDIO is complex, but with the library you only configure it | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 681 | Library: three structs (SDIO_Init, command, data) in stm32f10x_sdio.c and .h, which must be added to the project | kept | Is anybody in the slot? |
| 681-682 | Code: SDIO_InitTypeDef: clock edge, bypass, power save, bus width, hardware flow control, divider | dropped | The library fills in the settings that we do not name |
| 682 | SDIO_Init members: NEGEDGE, BYPASS (normally off), PWRSAV, WIDBUS (4-bit for SD transfers), HWFC_EN against underrun and overrun, CLKDIV | dropped | The library fills in the settings that we do not name |
| 682 | Formula: CK = SDIOCLK / (CLKDIV + 2) | kept | Sending a command |
| 682-683 | Code: SDIO_CmdInitTypeDef: argument, index, response, wait, CPSM | kept | Sending a command |
| 683 | Command struct members: ARG, CMDINDEX, short or long response (RESP1 to RESP4, short uses RESP1), no wait or wait for interrupt or end of transfer, CPSMEN | kept | Sending a command |
| 683 | The data struct is named but never shown; registers are left to the reference manual | kept | Read and write |
| 683 | Initialization is the key step; SDIO here follows SD 2.0: SDSC and SDHC only, no SDXC, so at most 32 GB | kept | Is anybody in the slot?, Broccoli |
| 684 | Figure: SD initialization flowchart (CMD0, CMD8, ACMD41, CCS, CMD2, CMD3) | kept | A card is a computer, too, as a conversation |
| 684 | Four card kinds: SDHC (up to 32 GB), SDSC 2.0 (up to 2 GB), SD 1.x, MMC | kept | A card is a computer, too |
| 684 | Power up (SDIO_POWER = 11), CMD0 software reset, then CMD8: only 2.0 and later cards answer it | kept | A card is a computer, too and Initialising the card |
| 684 | Figure (tables): CMD8 frame and the VHS voltage field | dropped | We tell what you need for a conversation, not the inside of the SDIO |
| 685 | CMD8 argument 0x1AA: host supplies 2.7 to 3.6 V; a supporting card echoes it in R7, otherwise no response | kept | A card is a computer, too and Initialising the card |
| 685 | ACMD41 (after CMD55) checks voltage and carries HCS, the host's SDHC support; figure of its format | kept | A card is a computer, too and Initialising the card |
| 685 | ACMD41's R3 response holds the OCR; figure of the OCR bits | kept | A card is a computer, too and Initialising the card |
| 685 | HCS = 1 for cards that answered CMD8 (an SDHC card with HCS = 0 never becomes ready); HCS = 0 for cards that did not | kept | A card is a computer, too and Initialising the card |
| 685 | OCR: CCS tells SDHC from SDSC on 2.0 cards (ignored for 1.x); the last bit is 1 when power up is done | kept | A card is a computer, too and Initialising the card |
| 686 | MMC has no ACMD41 and ignores CMD55: after CMD0 send CMD1 and check its OCR | dropped | Our driver only knows SD cards |
| 686 | CMD2 returns the CID in a 136-bit R2 (128 useful bits in RESP1 to RESP4); figure of the CID fields | kept | Initialising the card |
| 686 | CMD3: relative card address (RCA, non-zero): an SD card publishes it, the host sets it for MMC (upper 16 bits); it lets several cards share one bus | kept | Initialising the card |
| 686 | CMD9 with the RCA reads the CSD: capacity and sector size; see the SD 2.0 specification on the disc | kept | Initialising the card |
| 686-687 | CMD7 selects the card, then it can be read and written; SD cards are complex but using one needs only a few API functions | kept | Initialising the card |
| 687 | Hardware used: DS0, serial port 1, TFTLCD, a TF card | kept | Is anybody in the slot? |
| 687 | Figure: schematic TF1 socket: D0 to D3, CK, CMD; RP2 and R5 47K pull-ups to 3.3 V on D0 to D3 and CMD, none on the clock; C7 100 nF; card detect pin unconnected | kept | Sending a command |
| 687 | Figure: chip pins: D0-D3 on PC8-PC11, CK on PC12, CMD on PD2 | kept | Sending a command |
| 687 | The board has one TF socket; bring your own card | kept | The introduction |
| 688 | Program outline: init card, block read and write, main | kept | Sending a command and Is anybody in the slot? |
| 688 | Project 39 adds sd_sdio.c in APP and stm32f10x_sdio.c in the library group, plus the include path | kept | Sending a command and Is anybody in the slot? |
| 688-689 | Code: SD_Init: clocks for ports C and D, SDIO and DMA2; PC8-PC12 and PD2 as alternate push-pull at 50 MHz | kept | Sending a command |
| 689 | Code: SD_Init: PD7 as input with pull-up (never used or explained) | dropped | The pin does not lead to the card slot on this board |
| 689 | Code: SD_Init: SDIO_DeInit, SDIO interrupt priority 0/0 | kept | Sending a command and Initialising the card, without interrupts |
| 689 | Code: SD_Init: power on, initialize cards, get card info, select by RCA, enable 4-bit bus (not on MMC) | kept | Sending a command and Initialising the card, without interrupts |
| 689-690 | Code: SD_Init: transfer clock: SDIO_TRANSFER_CLK_DIV+6 for SDSC (comment "6 MHz"), else SDIO_TRANSFER_CLK_DIV (comment "12 MHz") | kept | Sending a command and Initialising the card, without interrupts |
| 690 | Code: SD_Init: choose polling mode (DMA line commented out) | kept | Sending a command and Initialising the card, without interrupts |
| 690 | Explanation of SD_Init; SD_PowerON powers the card and finds its type, and is left to the project source | kept | Initialising the card |
| 690-691 | Code: SD_InitializeCards: check power state; CMD2 and save CID; CMD3 (SD reads the RCA, MMC sets it) | kept | Initialising the card |
| 691-692 | Code: SD_InitializeCards: CMD9 with RCA, save the CSD | kept | Initialising the card |
| 692 | Explanation: initialization is then complete; SD_Init goes on to card info, CMD7 selection, 4-bit width, clock and transfer mode | kept | Initialising the card |
| 692-693 | Code: SD_ReadBlock: clear DCTRL; for SDHC force 512 bytes and convert the byte address to a block number; reset the data path; check card locked | kept | Read and write |
| 693 | Code: SD_ReadBlock: check the block size is a power of two up to 2048, CMD16, configure the data path, CMD17 | kept | Read and write |
| 693-694 | Code: SD_ReadBlock polling: interrupts off, read 8 words at each half-full FIFO with a timeout, check timeout, CRC, overrun and start bit errors, drain the FIFO, interrupts on, clear flags | kept | Read and write |
| 694-695 | Code: SD_ReadBlock DMA branch: configure DMA, enable SDIO interrupts and DMA requests, wait for completion or timeout | dropped | We read without the DMA, and point to 33 |
| 695 | Explanation: CMD16, data length as a power of two, CMD17, then read the FIFO by polling or DMA | kept | Read and write |
| 695 | Note: addr is long long to support cards over 4 GB | kept | Can you spot the bug?, sectors instead of bytes |
| 695 | Warning: in polling mode no interrupt may break the FIFO access, hence INTX_DISABLE and INTX_ENABLE | dropped | Our FIFO is big enough for short interrupts |
| 695-696 | Code: SD_ReadDisk: sector to byte address; unaligned buffers go sector by sector through SDIO_DATA_BUFFER; else single or multiple block read | kept | Read and write, one sector at a time |
| 696 | Code: SD_WriteDisk: the same for writing | kept | Read and write, one sector at a time |
| 696-697 | These two are the low-level functions for FATFS next chapter; they rest on the block read and write functions (write code not shown) | kept | Read and write, one sector at a time |
| 697 | FATFS buffers may not be 4-byte aligned, so an aligned buffer is used in between | kept | Read and write, memcpy takes any address |
| 697 | Code: SD_POLLING_MODE 0 and SD_DMA_MODE 1 in sdio_sdcard.h, only one at a time, polling by default; if reads or writes fail, raise SDIO_TRANSFER_CLK_DIV | kept | Is anybody in the slot?, Broccoli |
| 697-698 | Code: main: init, titles, retry SD_Init every 500 ms showing "SD Card Error!" | kept | Is anybody in the slot? |
| 698-699 | Code: main: report OK and the card type on serial and LCD | kept | Is anybody in the slot? |
| 699 | Code: main: capacity in MB (capacity >> 20); DS0 toggles every 20 x 10 ms | kept | Is anybody in the slot? |
| 699 | Explanation of main | kept | Is anybody in the slot? |
| 699 | Result: with a card, type and capacity shown and DS0 blinks; without one, "SD Card Error!" | kept | Is anybody in the slot? |
| 700 | Figure: photo of the LCD result | dropped | Our program needs no screen |
| 700 | For serial output, set up the terminal as in earlier chapters | moved | 21: Your board says hello |
| 700 | Homework: study SD cards further with the material on the disc | kept | Your turn, with our own tasks |
