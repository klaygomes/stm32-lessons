# Coverage: chapter 41

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 559 | Chapter 41 is called "SPI FLASH experiment" | kept | The title and the introduction |
| 559 | SPI talks to an external flash (EN25QXX) to read and write data | kept | The title and the introduction |
| 559 | What the program does: check the flash, show a message on the LCD, KEY_UP writes and KEY1 reads, data shown on LCD and serial assistant, DS0 blinks | kept | Dear diary, without the screen; no steady blink, DS0 changes when a line is saved |
| 559 | Reading: the SPI chapter (23) of the Chinese manual, especially registers; for EN25QXX the "W25X16 Chinese manual" | kept | Linked from the tip of SPI |
| 559 | Chapter map: 41.1 SPI, 41.2 setup, 41.3 hardware, 41.4 software, 41.5 results | dropped | Our page has its own contents list |
| 560 | SPI: Serial Peripheral Interface, defined by Motorola on MC68HCxx; used with EEPROM, flash, RTC, ADC, DSPs | kept | Four wires, and nobody waits |
| 560 | High speed, full duplex, synchronous, four pins, saving pins and board space, so many chips have it | kept | Four wires, and nobody waits |
| 560 | Figure: master and slave shift registers joined by MISO, MOSI, SCLK and CS | kept | You can't get something for nothing |
| 560 | Usually four lines, three are enough for one-way transfers | dropped | We always use four |
| 560 | MISO: master in, slave out | kept | Four wires, and nobody waits |
| 560 | MOSI: master out, slave in | kept | Four wires, and nobody waits |
| 560 | SCLK: made by the master and sets the speed; STM32 maximum fPCLK/2; the slower device limits the speed | kept | Four wires, and nobody waits and You can't get something for nothing |
| 560-561 | CS (NSS): slaves share SCK, MOSI, MISO, each has its own chip select, so one master pin per slave | kept | Four wires, and nobody waits |
| 561 | Unlike I2C there is no device address: pull CS low to select, high to end | kept | Four wires, and nobody waits |
| 561 | One bit per clock, both directions at once; MSB or LSB first is not fixed but both sides must agree; MSB usual | kept | You can't get something for nothing |
| 561 | Writing a byte starts a transfer and the two shift registers swap contents; to only write, ignore what comes back; to read, send a dummy byte | kept | You can't get something for nothing |
| 561 | SPI features: simultaneous send and receive, master or slave, programmable clock, transfer complete interrupt flag, write collision and bus contention protection | dropped | We tell what our program uses |
| 561 | Drawback against I2C: no flow control, no acknowledge | kept | Four wires, and nobody waits |
| 561-562 | Four modes from CPOL (idle level low or high) and CPHA (sample on first or second edge); master and device must match | kept | You can't get something for nothing |
| 562 | Figure: timing for CPHA=0 and CPHA=1 | dropped | We explain the one combination that we use |
| 562 | The STM32F1 interface does SPI or I2S, SPI by default; SPI clock up to 18 MHz; DMA | kept | You can't get something for nothing, the speed |
| 562 | Full or half duplex, usually full; master gives the clock; multimaster; simplex with two lines or one bidirectional line; CRC for reliability | dropped | We tell what our program uses |
| 563 | Figure: SPI block diagram with regions 1 to 4 | dropped | We tell what our program uses |
| 563 | Block 1, pins: MOSI, MISO, SCK, NSS; the text says STM32F429 has up to 6 SPIs, pins per datasheet and shown on the schematic | dropped | About a different chip |
| 563 | SPI2 pins: SCK PB13, MISO PB14, MOSI PB15, NSS PB12 | kept | You can't get something for nothing |
| 563 | Usually only SCK, MISO, MOSI are used and any GPIO serves as chip select under software | kept | You can't get something for nothing |
| 563 | SPI1 is on APB2, maximum 36 Mbit/s; SPI2 and SPI3 on APB1, 18 Mbit/s | kept | You can't get something for nothing, for SPI2 |
| 563-564 | Block 2, clock: BR[2:0] in CR1 divides fPCLK; figure of the eight divisors (2 to 256, do not change during communication, not for I2S) | dropped | A detail of the registers, the library takes care of it |
| 564 | fPCLK is the SPI's APB clock; CPOL and CPHA bits choose the four modes | kept | You can't get something for nothing |
| 564 | Block 3, data: shift register fed by transmit and receive buffers; DR writes to one and reads the other; DFF picks 8 or 16 bits, LSBFIRST the order | dropped | A detail of the registers, the library takes care of it |
| 564 | Block 4, control: CR1/CR2 set mode, speed, order, master/slave, directions; SR shows status; also interrupts, DMA requests, NSS | dropped | A detail of the registers, the library takes care of it |
| 564-565 | SPI registers are not covered; see manual section 23.5; the library needs only simple setup; this experiment uses SPI2 as master | kept | Linked from the tip of SPI |
| 565 | Step 1: library files stm32f10x_spi.c and .h; enable SPI and port clocks, set pins to alternate function | kept | You can't get something for nothing, with MISO as an input |
| 565 | Code: GPIOB clock on APB2, SPI2 clock on APB1 | kept | You can't get something for nothing, with MISO as an input |
| 565 | Code: PB13, PB14, PB15 alternate push-pull 50 MHz | kept | You can't get something for nothing, with MISO as an input |
| 565 | Step 2: SPI_Init(SPIx, struct) sets frame size, mode, bit order, through CR1 | kept | You can't get something for nothing |
| 565-566 | Code: SPI_InitTypeDef with its nine members | kept | You can't get something for nothing |
| 566 | Member SPI_Direction: four choices, full duplex used | kept | You can't get something for nothing |
| 566 | Member SPI_Mode: master or slave; the master makes SCK; master used | kept | You can't get something for nothing |
| 566 | Member SPI_DataSize: 8 or 16 bits; 8 used | kept | You can't get something for nothing |
| 566 | Member SPI_CPOL: idle high or low; high used | kept | You can't get something for nothing |
| 566 | Member SPI_CPHA: 1Edge or 2Edge | kept | You can't get something for nothing |
| 566 | Member SPI_NSS: hardware or software; software used | kept | You can't get something for nothing |
| 566-567 | Member BaudRatePrescaler: fPCLK divided by 2, 4, 6, 8, 16, 32, 64, 128, 256; 256 used at init, 36M/256 = 140.625 kHz | kept | You can't get something for nothing |
| 567 | Member SPI_FirstBit: MSB first | kept | You can't get something for nothing |
| 567 | Member SPI_CRCPolynomial: used with CRC; any value above 1 here | dropped | The checksum is not used |
| 567 | Code: example init (CPOL high, 2nd edge, soft NSS, /256, polynomial 7), calling SPI_Init on SPI1 | kept | You can't get something for nothing |
| 567 | Step 3: enable with SPI_Cmd (bit 6 of CR1): SPI_Cmd(SPI2, ENABLE) | kept | You can't get something for nothing |
| 567-568 | Step 4: SPI_I2S_SendData and SPI_I2S_ReceiveData | kept | You can't get something for nothing |
| 568 | Step 5: SPI_I2S_GetFlagStatus with TXE and RXNE; example checks TXE on SPI1; then ready to talk to the EN25Q128 | kept | You can't get something for nothing |
| 568 | 41.3 hardware used: DS0, KEY_UP and KEY1, serial port 1, TFTLCD, SPI, external flash EN25Q128 | kept | Dear diary; no steady blink, DS0 changes when a line is saved |
| 569 | EN25Q128 is a 128 Mbit (16 MB) SPI flash; also EN25Q08/16/32/64; fully compatible with Winbond W25Q128, which is used for the description | kept | What's your name? |
| 569 | 16 MB in 256 blocks of 64 KB, each 16 sectors of 4 KB | dropped | Sectors are enough for our program |
| 569 | The smallest erase is a 4 KB sector, so a 4 KB buffer is needed: the chip needs more than 4 KB of SRAM | kept | Paper and ink |
| 569 | 100,000 erase/write cycles, 20 years retention, 2.7 to 3.6 V | kept | Can you spot the bug?, 100,000 times |
| 569 | Standard, dual and quad SPI, clock up to 80 MHz (160 dual, 320 quad equivalent); datasheet on the disc | dropped | We use the plain way with four wires |
| 569 | Figure: schematic: U2 W25Q128, CS to FLASH_CS, DO to SPI2_MISO, WP to 3.3 V, GND, DI to SPI2_MOSI, CLK to SPI2_SCK, HOLD and VCC to 3.3 V, C4 104 | kept | You can't get something for nothing and What's your name?, in words |
| 569 | Figure: chip pins PB12 (73) FLASH_CS, PB13 (74) SCK, PB14 (75) MISO, PB15 (76) MOSI | kept | You can't get something for nothing and What's your name?, in words |
| 569 | The schematic says W25Q128; EN25QXX and GD25QXX are pin compatible so the name does not matter | kept | What's your name? |
| 569 | Flash is on SPI2; chip select FLASH_CS on PB12, active low | kept | Four wires, and nobody waits and What's your name? |
| 569-570 | In your own design, devices sharing an SPI must take turns, chosen by chip select | kept | Four wires, and nobody waits and What's your name? |
| 570 | DS0 shows the system runs, KEY_UP writes, KEY1 reads, LCD and serial port show the data | kept | Dear diary; no steady blink, DS0 changes when a line is saved |
| 570 | 41.4 program outline: configure SPI2 and the flash, write read and write functions, write main | kept | Dear diary |
| 570 | The text says the chip select is controlled by PG13 | dropped | A slip in the original, it is PB12 |
| 570 | Project 33 (SPI FLASH) adds spi.c and flash.c in APP and stm32f10x_spi.c in the library group; include the header path | kept | Dear diary |
| 570-571 | Code: SPI2_Init: clocks, pins, init struct, enable, send one 0xFF | kept | You can't get something for nothing |
| 571-572 | The first transfer mainly keeps MOSI high and can be removed | dropped | Not needed |
| 572 | Code: SPI2_ReadWriteByte: wait TXE, send, wait RXNE, return the received byte | kept | You can't get something for nothing |
| 572 | Init uses the slowest speed; devices can go faster, so a speed function is provided | dropped | Our chip takes the fastest speed right away |
| 572 | Code: SPI2_SetSpeed: clear CR1 bits 3 to 5, OR in the prescaler, enable | dropped | Our chip takes the fastest speed right away |
| 572 | The argument ranges from SPI_BaudRatePrescaler_2 to _256 | dropped | Our chip takes the fastest speed right away |
| 572-573 | Code: EN25QXX_TYPE variable (default EN25Q128); comments: 4 KB sector, 16 sectors per block, 16 MB with 128 blocks and 4096 sectors | kept | What's your name? and Paper and ink |
| 573 | Code: EN25QXX_Init: PB12 output high; PG7 (NRF24L01 chip select) output high; SPI2 init at /2; read and print the ID | kept | What's your name? |
| 573 | NRF24L01 also uses SPI2, so its chip select must be off to not disturb the flash | kept | Four wires, and nobody waits and Broccoli |
| 573 | Reading the ID at init lets one program work with the whole EN25QXX family | kept | What's your name? |
| 573-574 | The flash is driven by commands from the datasheet; reading the ID is the example | kept | What's your name?, the six that we need |
| 574 | Figure (table): flash commands: write enable 06, disable 04, read status 05, write status 01, read 03, fast read 0B, dual read 3B, page program 02 (up to 256 bytes), block erase D8, sector erase 20, chip erase C7, power down B9, release/ID AB, maker/device ID 90, JEDEC ID 9F | kept | What's your name?, the six that we need |
| 574 | Command 0x90: then dummy bytes; byte 5 returns maker ID, byte 6 device ID; EN25Q128 is said to be C8 and 17, together 0xC817 | kept | What's your name?, with the newer command 0x9F |
| 574 | Steps: CS low, send 0x90, send three bytes, read maker ID, read device ID, CS high | kept | What's your name?, with the newer command 0x9F |
| 574-575 | Code: EN25QXX_ReadID, with comments EF13 to EF17 for W25Q80 to W25Q128 | kept | What's your name?, with the newer command 0x9F |
| 575 | Code: EN25QXX_Read(buffer, 24-bit address, count up to 65535) using EN25X_ReadData | kept | Read from anywhere |
| 575 | The read command macro and others are in flash.h | kept | Read from anywhere |
| 575-576 | Reading may start at any address and the address advances by itself; do not read past the end | kept | Read from anywhere |
| 576-577 | Code: EN25QXX_Write with a 4096-byte global buffer: per sector read, check for 0xFF, erase and merge if needed, write without check, move to the next sector | kept | Paper and ink, the idea; our program appends instead |
| 577 | Explanation of the write method (read, modify, erase, write back, sector by sector); any address and length within capacity | kept | Paper and ink, the idea; our program appends instead |
| 577 | Other helper functions are simple; see the project | dropped | We show every new file |
| 577-579 | Code: main: text "www.prechin.net", init LCD, keys, flash, show titles, loop until the ID equals EN25Q128 printing "Check Failed", then KEY_UP writes and shows, KEY1 reads and shows, DS0 every 200 ms | kept | Dear diary; no steady blink, DS0 changes when a line is saved |
| 579 | Explanation of main | kept | Dear diary |
| 580 | Result: check message, DS0 blinks, KEY_UP writes the string, KEY1 reads it back; figure of the LCD | kept | Dear diary; no steady blink, DS0 changes when a line is saved |
| 580 | Same effect as the I2C experiment: the data survives power off | kept | The introduction and Dear diary |
| 580 | Warning (red): if the check fails, the chip ID may differ because several makers' chips are bought; read the printed ID and put it into the program | kept | What's your name? and Broccoli |
| 581 | Figure: serial assistant showing the ID, and flash.h macros for chip IDs (EF13 to EF17, C816, 1C16 GD25QXX, 2016 XM25QHXX, C216 MXIC, C817) | kept | What's your name? |
| 581 | Homework: prove the flash keeps data: store a value, read it at next power-on and light DS1 if it matches | kept | Your turn, as a diary |
