# Coverage: chapter 40

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 497 | Chapter 40 is called "FSMC TFTLCD display experiment" | kept | The title |
| 497 | With 51 microcontrollers the 8080 timing was made with IO pins; here the STM32F1 FSMC (flexible static memory controller) drives a TFT LCD showing 16-bit true colour | kept | Pretend it's memory |
| 497 | What the program does: show ASCII and Chinese characters on the LCD while D1 (the LED) blinks | kept | The big moment, with a picture instead of Chinese characters |
| 497 | Reading: the FSMC chapter (19) of the Chinese reference manual, especially registers; the video course helps | kept | Linked from the tip of FSMC |
| 497 | Chapter map: 40.1 TFTLCD and FSMC, 40.2 FSMC setup, 40.3 hardware, 40.4 software, 40.5 results | dropped | Our page has its own contents list |
| 498 | TFT-LCD: thin film transistor liquid crystal display; a transistor per pixel gives independent control, faster response and accurate colour, hence "true colour" | kept | 153,600 tiny lamps |
| 498 | Panel interfaces come with 8, 9, 16 or 18 data lines; 6800 and 8080 modes exist and TFT colour screens usually use 8080 parallel | dropped | Our screen has one kind of connection |
| 498 | 8080 timing is close to that of LCD1602 or LCD12864; five control lines plus 8, 9, 16 or 18 data lines | dropped | Our screen has one kind of connection |
| 498 | Figure (table): RST, CS, RS, RD, WR and data lines with their levels | kept | Pretend it's memory |
| 498-499 | Figure: 8080 write and read timing diagram | kept | Pretend it's memory |
| 499 | Write: after WR goes low the panel reads the bus; with IO pins, put the data first then toggle WR | kept | Pretend it's memory |
| 499 | Read: after RD goes low the panel puts data on the bus | kept | Pretend it's memory |
| 499 | No need to imitate 8080 with IO pins as with the 51: the chip has FMC (the text says STM32F767) | kept | Pretend it's memory |
| 499 | Module sizes from 2.0 to 7 inch with different resolutions (3.5 inch 320x480, 4.5 inch 480x854); datasheets on the disc | kept | Who are you? and Plug it in |
| 499 | Driver chip families: HX83xx, ILI93xx, R615xx, LG45xx, NT355xx; the model is printed top left or on the back; all modules have touch | kept | Who are you? and Plug it in |
| 499 | The chapter's example: 3.5 inch module with HX8357D, 320x480, 16-bit 8080, touch | dropped | The reader has their own screen; we tell what matters |
| 499-500 | Figure: photos of the module front and back (marked TFT3.5-HX8357D) | dropped | The reader has their own screen; we tell what matters |
| 500 | Figure: module schematic: panel connector, 2x17 header, XPT2046 touch chip (two footprints), C3 0.1 uF, R2 and R4 50 kohm | dropped | The reader has their own screen; we tell what matters |
| 500 | The module uses a 2x17 pin header, 2.54 mm; 16-bit bus because 8-bit would be less than half as fast, though some panels are 8-bit; touch explained in a later chapter | dropped | Our screen has one kind of connection |
| 500-501 | Module signals: CS, WR, RD, RS (0 command, 1 data), DB[15:0], RST | kept | Pretend it's memory |
| 501 | The module's RST is wired to the chip's reset, saving a pin; 20 IO pins are needed (not counting touch) | kept | Plug it in, 20 pins |
| 501 | Display step 1: set up the pins that connect to the module (using FSMC) | kept | Plug it in |
| 501 | Step 2: initialise the module: reset (press the board's reset key), then an init sequence (pixel format, direction, gamma) supplied by the maker; values are in the English datasheet, translation tools help | kept | Who are you? |
| 501 | Step 3: to show something: set coordinates, send write GRAM command, write GRAM; a function wraps this for characters and numbers | kept | A window, and then color after color |
| 502 | FSMC exists on STM32F103 chips with 100 pins or more, including the ZET6 | kept | The tip of FSMC |
| 502 | FSMC connects synchronous and asynchronous memories and 16-bit PC cards: SRAM, ROM, PSRAM, NOR and NAND flash, directly | kept | Pretend it's memory |
| 502 | Figure: FSMC block diagram with regions 1 to 3 and all signal names | dropped | We tell what it does, not the drawing of its inside |
| 502-503 | Block 1, clock: HCLK, so the AHB clock for FSMC must be enabled | kept | Plug it in |
| 503 | Block 2, AHB interface: the CPU and other masters reach the memory through it; configured by registers | kept | Pretend it's memory |
| 503 | Block 3, external devices: NOR/PSRAM and NAND/PC card share address and data lines with separate chip selects | kept | Pretend it's memory |
| 503 | The LCD is treated as SRAM on the NOR/PSRAM controller | kept | Pretend it's memory |
| 503 | Figure (table): FSMC signals: CLK, A[25:0], D[15:0], NE[x], NOE, NWE, NL, NWAIT, NBL[1:0] | kept | Pretend it's memory |
| 503 | SRAM and LCD signals match; the only difference is that the LCD has RS and no address lines | kept | Pretend it's memory |
| 503-504 | RS works like an address line: on A0, writing address 0 is a command and address 1 is data; this board puts RS on A10 | kept | Pretend it's memory |
| 504 | FSMC sees four banks of 256 MB (1 GB); figure of the bank map with memory types | dropped | A detail that our settings do not need |
| 504 | Bank 1: up to 4 NOR/PSRAM with 4 chip selects; banks 2 and 3: NAND; bank 4: PC card; memory type chosen in registers | dropped | A detail that our settings do not need |
| 504-505 | Figure (table): controller, bank, address range, devices and configuration registers | dropped | A detail that our settings do not need |
| 505 | Bank 1 is split into 4 regions of 64 MB with their own registers; 28 HADDR lines; HADDR[25:0] is the external address, the top two bits pick the region | dropped | A detail that our settings do not need |
| 505 | Figure (table): regions 1 to 4, NE1 to NE4, address ranges, HADDR[27:26] | dropped | A detail that our settings do not need |
| 505 | This experiment uses region 4, starting at 0x6C000000 | kept | Pretend it's memory |
| 505 | HADDR is a byte address: with 8-bit memory HADDR[25:0] goes to FSMC_A[25:0]; with 16-bit HADDR[25:1] goes to A[24:0] (shifted by one), which matters for A10; figure (table); A[0] still connects to memory A[0] | kept | Pretend it's memory |
| 506 | HADDR[27:26] needs no handling: using NE3 means 10 and you set region 3's registers | dropped | A detail that our settings do not need |
| 506 | Each region is set with FSMC_BCRx, FSMC_BTRx and FSMC_BWTRx, to suit slow or fast memory | kept | Plug it in |
| 506 | Synchronous burst access: FSMC_CLK is HCLK divided (CLKDIV 2 to 16) and a data latency (DATLAT) | dropped | A detail that our settings do not need |
| 506 | Asynchronous access: ADDSET, DATAST and ADDHLD times; four asynchronous timing models | kept | Plug it in |
| 506 | Figure (table): modes 1, A, 2/B, C, D and synchronous, with their timing parameters | dropped | A detail that our settings do not need |
| 506 | Pick the model and compute the times from the memory datasheet | dropped | A detail that our settings do not need |
| 506-507 | This experiment uses asynchronous mode A; figure of the mode A read timing | dropped | A detail that our settings do not need |
| 507 | Mode A allows separate read and write timing: LCD reads are slow and writes fast, so it is set once without reconfiguring | kept | Plug it in |
| 507 | Figure: mode A write timing (DATAST+1 data phase) | dropped | A detail that our settings do not need |
| 507-508 | ADDSET and DATAST for read and write are set in different registers; for registers see the manual (the text cites the STM32F7 FMC chapter) | dropped | A detail that our settings do not need |
| 508 | Keil headers group the registers: BCR1..4 and BTR1..4 form BTCR[8] (index pairs listed); BWTR1..4 are BWTR[0, 2, 4, 6], odd ones unused | dropped | A detail that our settings do not need |
| 508 | FSMC is complex; skip if unclear, the library needs only simple setup | kept | Linked from the tip of FSMC |
| 508-509 | Step 1: library files stm32f10x_fsmc.c and .h; three init functions FSMC_NORSRAMInit, NANDInit, PCCARDInit; NOR and SRAM share the first | kept | Plug it in and The big moment |
| 509 | Code: FSMC_NORSRAMInitTypeDef with 13 plain members and two timing pointers | kept | Plug it in |
| 509-510 | Members FSMC_Bank (Bank1 NORSRAM4), DataAddressMux (disabled, only A10 is used), MemoryType (SRAM), MemoryDataWidth (16 bit), WriteOperation (enabled) | kept | Plug it in |
| 510 | Member ExtendedMode: separate read and write timing and modes; modes A to D differ mainly with multiplexing | kept | Plug it in |
| 510 | Member BurstAccessMode (disabled, asynchronous) | kept | Plug it in |
| 510 | Members WaitSignalPolarity, WrapMode, WaitSignalActive, WaitSignal, WriteBurst matter only in burst mode | dropped | A detail that our settings do not need |
| 510-511 | Members ReadWriteTimingStruct and WriteTimingStruct fill BTRx and BWTRx | kept | Plug it in |
| 511 | Code: FSMC_NORSRAMTimingInitTypeDef with 7 members | kept | Plug it in |
| 511 | Text: times come from HCLK through CLKDivision; AccessMode matters only in extended mode; read and write times differ here | dropped | A detail that our settings do not need |
| 511 | Timings follow the ILI9481 datasheet; start with larger values and shrink towards the minimum; timing affects the picture | kept | Plug it in |
| 511-513 | Code: full FSMC setup example: clock, read timing (ADDSET 1, ADDHLD 0, DATAST 0x0F), write timing (ADDSET 0x15, ADDHLD 0x15, DATAST 0x05), init struct for region 4 | kept | Plug it in, with times that fit into their fields |
| 513 | Step 3: enable with FSMC_NORSRAMCmd (also NANDCmd, PCCARDCmd) | kept | Plug it in, with times that fit into their fields |
| 513 | 40.3 hardware used: DS0, serial port 1, FSMC, TFTLCD module | kept | The big moment |
| 513 | Figure: LCD connector pinout (34 pins): 5 V, GND, LCD_BL, touch signals, RESET, NWE, NE4, A10, NOE, D0 to D15, 3.3 V, GND | kept | Plug it in and Pretend it's memory |
| 514 | Figure: chip pin strips showing the FSMC pins on ports D, E, G and LCD_BL on PB0 | kept | Plug it in and Pretend it's memory |
| 514 | Wiring: data on FSMC_D0 to D15, CS on PG12 (NE4), RS on PG0 (A10), WR on PD5 (NWE), RD on PD4 (NOE), backlight on PB0 | kept | Plug it in and Pretend it's memory |
| 514 | Note: the current screen does not bring out the backlight pin; it is reserved | kept | Plug it in |
| 514 | The touch pins (T_SCK, T_MOSI and so on) are covered in the touch chapter | moved | 43: Touch screen |
| 514 | Just plug the module into the board's LCD socket; figure of the socket on the board | kept | Plug it in |
| 514 | DS0 shows the system runs; the LCD ID is printed over serial port 1 | kept | The big moment |
| 514-515 | The program shows ASCII, Chinese characters and a picture and blinks DS0, using FSMC bank 1 region 4 | kept | The big moment |
| 515 | Program outline: GPIO and FSMC init, LCD init sequence, display functions, main | kept | The big moment |
| 515 | Project 32 (FSMC TFTLCD) adds tftlcd.c (many drivers) in APP and stm32f10x_fsmc.c in the library group; include the header path | kept | The big moment |
| 515-516 | Code: TFTLCD_GPIO_Init: clocks for B, D, E, G; PD0, 1, 4, 5, 8, 9, 10, 14, 15, PE7 to 15, PG0 and 12 as alternate push-pull 50 MHz; PB0 as output, set high for the backlight | kept | Plug it in |
| 516-518 | Code: TFTLCD_FSMC_Init (same setup as above plus FSMC_NORSRAMCmd) | kept | Plug it in |
| 518 | Read and write speeds differ, so they get separate timing structs | kept | Plug it in |
| 518 | The LCD also needs the maker's init sequence, written to its command registers | kept | Who are you? |
| 518-519 | Code: TFTLCD_Init: GPIO, FSMC, 50 ms delay, then one conditional block per driver chip | kept | Who are you? |
| 519-520 | Code: ILI9481 reads its ID with command 0xD3 and four data reads, then the ID is printed | kept | Who are you? |
| 520-524 | Code: ILI9481 init sequence (commands FF, B0, B3, C0, C1, C4, C6, C8, 35, 44, D0, D1, D2, 2A, 2B, 36, C0, 3A, 11, 29, 2C with delays) | kept | Who are you?, as a list in the code |
| 524 | Init ends by setting the direction and clearing to white | kept | The big moment |
| 524-527 | Code: LCD_WriteCmd and LCD_WriteData: conditional per driver; for ILI9481 one store to TFTLCD->LCD_CMD or LCD_DATA | kept | Plug it in |
| 527-528 | Code: LCD_WriteCmdData and LCD_WriteData_Color | kept | Plug it in |
| 528 | Code: TFTLCD_TypeDef {LCD_CMD, LCD_DATA}; TFTLCD_BASE = 0x6C000000 \| 0x7FE cast to a pointer | kept | Pretend it's memory |
| 528-529 | The base depends on the wiring; 0x7FE explained in binary: shifted it leaves A10 = 0, and two bytes further A10 = 1 | kept | Pretend it's memory |
| 529 | LCD_CMD is at 0x6C0007FE (RS=0) and LCD_DATA at 0x6C000800 (RS=1) | kept | Pretend it's memory |
| 529 | Writing and reading a command or data is a plain assignment; FSMC handles CS, WR, RD and pin direction | kept | Pretend it's memory |
| 529 | Code: _tftlcd_data struct (width, height, id, dir) and the global tftlcd_data | dropped | We have one size, written in lcd.h |
| 529 | The struct lets one driver support several sizes and rotation; learn to use structs like this | dropped | We have one size, written in lcd.h |
| 529-530 | Conditional compilation (#ifdef) supports many screen drivers | kept | What we changed: ours asks the screen |
| 530 | The chapter's driver is ILI9481; open its macro in tftlcd.h and close the others to suit your screen; new screens are added the same way | kept | What we changed: ours asks the screen |
| 530 | Code: macro list of 14 drivers: HX8357D, HX8352C, ILI9341, ILI9327, ILI9486, R61509V, R61509VN, R61509V3, ST7793, NT35510, HX8357DN, ILI9325, SSD1963, ILI9481 | kept | What we changed: ours asks the screen |
| 530-533 | Code: LCD_Display_Dir(dir): for ILI9481 command 0x36 with 0x00 (portrait 320x480) or 0x60 (landscape 480x320) | kept | Your turn |
| 533 | Rotation only needs the direction register and swapping width and height | kept | Your turn |
| 533 | TFTLCD_DIR macro in tftlcd.h picks portrait (0, default) or landscape (1) | kept | Your turn |
| 533-534 | LCD_Clear takes a colour; colours are macros in tftlcd.h; it sets the window and writes width x height pixels | kept | Boxes, lines and circles |
| 534-535 | Code: LCD_Set_Window(sx, sy, width, height): for ILI9481 commands 0x2A, 0x2B, 0x2C | kept | A window, and then color after color |
| 535 | 0x2A and 0x2B set X and Y, 0x2C writes to GRAM; found in the datasheet | kept | A window, and then color after color |
| 535 | Warning (red): init uses printf for the ID, so main must set up the serial port or the program hangs; otherwise comment out printf | dropped | Our driver does not print anything |
| 536 | Code: LCD_Clear | kept | Boxes, lines and circles, a box as big as the screen |
| 536-537 | Code: LCD_Fill (one colour in a rectangle) and LCD_Color_Fill (from an array) | kept | Boxes, lines and circles and And now a real picture |
| 537 | Code: LCD_DrawPoint (in FRONT_COLOR) and LCD_DrawFRONT_COLOR (given colour) | kept | Boxes, lines and circles |
| 538-539 | Code: LCD_DrawLine and LCD_DrawLine_Color | kept | Boxes, lines and circles |
| 539-540 | Code: LCD_DrowSign (cross mark) | dropped | Two short lines do the same |
| 540-541 | Code: LCD_DrawRectangle and LCD_Draw_Circle (Bresenham) | kept | Boxes, lines and circles |
| 541-542 | Code: LCD_ShowChar(x, y, num, size 12/16/24, mode overlay or not) | kept | How do you draw a letter? |
| 542-543 | Code: LCD_Pow, LCD_ShowNum (leading zeros blank), LCD_ShowxNum (fill and overlay flags) | dropped | printf into a text does the same, see Can you spot the bug? |
| 543 | Code: LCD_ShowString (wraps inside a given area) | dropped | Our text is one line with a color behind it |
| 544-545 | Code: LCD_ShowFontHZ: looks up 32x29 glyphs by their two code bytes in CnChar32x29 and draws them | dropped | Chinese characters are not needed in an English course |
| 545 | Code: LCD_ShowPicture (pairs of bytes, low first) | kept | And now a real picture |
| 545-546 | List of the driver's API functions with comments, including LCD_ReadPoint | kept | Boxes, lines and circles; reading a pixel back (LCD_ReadPoint) is dropped, we only write |
| 546 | Most functions are built on drawing points; LCD_ShowChar is the worked example | kept | Boxes, lines and circles |
| 546-547 | Code: LCD_ShowChar again (calls LCD_DrawPoint_Color) | kept | How do you draw a letter? |
| 547 | Parameters explained: position, character, size 12/16/24, mode 0 plain or 1 overlay (over pictures); three font arrays asc2_1206, 1608, 2412 | dropped | Our text is one line with a color behind it |
| 547 | To show characters you need dot-matrix data; the ASCII set has 95 characters from space, listed | kept | How do you draw a letter? |
| 547 | PCtoLCD2002 (on the disc) extracts glyphs for any character, font and size, in several orders, and has a drawing mode for icons | kept | How do you draw a letter?, with our own tool on the page |
| 548 | Figure: PCtoLCD2002 window, choosing character mode | kept | How do you draw a letter?, with our own tool on the page |
| 548 | Settings: "positive code (阴码), column by column, forward order, C51 format"; figures of the menu and option dialog | kept | How do you draw a letter?, with our own tool on the page |
| 548-549 | Order: from the first column, 8 dots down per byte, padded, first dot is the most significant bit; figure | kept | How do you draw a letter?, with our own tool on the page |
| 549 | ASCII sizes 12x6, 16x8, 24x12, 32x16 (Chinese 12, 16, 24, 32; characters half as wide) stored in font.h; 12, 16 and 36 bytes per character | kept | How do you draw a letter?, with our own tool on the page |
| 549 | Chinese characters: a second tool (文字取模) on the disc | dropped | Chinese characters are not needed in an English course |
| 550 | Choose font and size (SimSun 22); figure | dropped | Chinese characters are not needed in an English course |
| 550 | Choose horizontal extraction under other options; figure | dropped | Chinese characters are not needed in an English course |
| 550-551 | Type the character, press Ctrl+Enter, pick C51 format; figures | dropped | Chinese characters are not needed in an English course |
| 551 | Save the data in CnChar32x29 in font.h, preceded by the character itself; figure of the data for 普 | dropped | Chinese characters are not needed in an English course |
| 551 | Other characters are done the same way; see the source | dropped | Chinese characters are not needed in an English course |
| 552 | Note (red): if the glyph is not 16x16 despite correct settings, your system lacks a font; try another PC and copy the font | dropped | Chinese characters are not needed in an English course |
| 552 | Picture display: Image2Lcd 2.9 (cracked copy) on the disc; figure | kept | And now a real picture, with our own tool on the page |
| 552 | Image step 1: open a .BMP picture; figure | kept | And now a real picture, with our own tool on the page |
| 553 | Image step 2: set output type, scan mode, grey depth, maximum width and height equal to the picture's size (check its properties); leave the rest default; figures | kept | And now a real picture, with our own tool on the page |
| 554 | Image step 4: save as picture.h in the tftlcd folder; figures (there is no step 3 in the text) | kept | And now a real picture, with our own tool on the page |
| 555 | Figure: the generated gImage_picture array | kept | And now a real picture, with our own tool on the page |
| 555 | Include picture.h and call LCD_ShowPicture(10,60,56,56,gImage_picture); width and height must match the extraction or it displays wrongly | kept | And now a real picture, with our own tool on the page |
| 555-557 | Code: main: init, black text, "Hello World!" in 12, 16, 24, Chinese 普中科技, website, fill, read a pixel back and fill with it, print the colour, show a 200x112 picture, blink every 200 ms | kept | The big moment; reading a pixel back is dropped |
| 557 | Explanation of main: default portrait with white background | kept | The big moment |
| 557 | Result: D1 blinks; plug in the module, press reset, text appears; figure of the screen | kept | The big moment |
| 557-558 | Make sure the driver selected in tftlcd.h matches the one printed on the screen, for example ILI9481; figure of the macro | kept | Who are you? |
| 558 | Homework: show ASCII or Chinese in other sizes (use the extraction tool and change the driver) | kept | How do you draw a letter? |
| 558 | Homework: move earlier experiments to the LCD instead of printf | kept | Your turn |
