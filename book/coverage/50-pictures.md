# Coverage: chapter 50

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 751 | Chapter 50 "Digital photo frame: picture display experiment": the STM32F1 decodes BMP, JPG/JPEG and GIF pictures | kept | The title, the introduction and The show begins |
| 751 | What the program does: check the SD card, check the fonts in external flash, open the PICTURE folder, show each picture and its name | kept | The title, the introduction and The show begins |
| 751 | Keys: KEY_UP and KEY1 step through pictures, KEY0 pauses the slide show; DS0 blinks as a sign of life | kept | The show begins |
| 751 | Reading: the BMP file format document on the disc (picture codec folder) | dropped | We tell what's needed here |
| 751 | Chapter map 50.1 to 50.4: formats, hardware, software, result | dropped | Our page has its own contents list |
| 752 | Three common formats: JPEG and BMP are still pictures, GIF is animated | kept | BMP, the honest one, JPEG, the clever cheater and the sleepy cauliflower |
| 752 | BMP, also called Bitmap or DIB: widely used on Windows, supported by the GDI graphics system; stores pixel data untransformed, so a good source of raw data | kept | BMP, the honest one |
| 752 | Extension .bmp; a bit-mapped layout with a choice of colour depth and (per the text) no other compression | kept | BMP, the honest one |
| 752 | Figure: the four parts of a BMP: file header (14 bytes, BITMAPFILEHEADER), info header (40 bytes, BITMAPINFOHEADER), palette (size by number of colours), pixel data (size by picture dimensions) | kept | BMP, the honest one, the table and the dots |
| 752 | BMP is little endian: figure shows 0x0805 stored as 0x05 then 0x08, so bytes must be swapped into order when read | kept | BMP, the honest one, our chip has the same order |
| 752-753 | File header table: bfType (offset 0, 2 bytes; BM, plus OS/2 variants BA, CI, CP, IC, PT), bfSize (2, 4), bfReserved1 and 2 (6 and 8, 2 each, zero), bfOffBits (0x0A, 4) | kept | BMP, the honest one, in the code |
| 753 | bfOffBits tells where the pixel data starts, because headers and palette vary in length | kept | BMP, the honest one, in the code |
| 753 | Info header table: biSize (0x0E), biWidth (0x12), biHeight (0x16), biPlanes (0x1A, always 1), biBitCount (0x1C: 1, 4, 8, 16, 24, 32) | kept | BMP, the honest one, in the code |
| 753 | biHeight sign: positive means stored bottom-up (most BMPs), negative means top-down | kept | BMP, the honest one |
| 753 | Info header table: biCompression (0x1E): 0 none, 1 RLE8, 2 RLE4, 3 bit fields, 4 JPEG, 5 PNG (last two for printers) | kept | BMP, the honest one, the fields that we check |
| 753 | Info header table: biSizeImage (0x22, may be 0 if uncompressed), pixels per metre X and Y (0x26, 0x2A), biClrUsed (0x2E, 0 = all), biClrImportant (0x32, 0 = all) | kept | BMP, the honest one, the fields that we check |
| 753 | Palette: the table that maps colour indices to colours, for indexed pictures | dropped | Our reader takes pictures with 24 bits |
| 753 | Pixel data: the image itself; the chapter covers only true colour | kept | BMP, the honest one |
| 754 | True colour: each pixel is red, green and blue, 8 bits each in 24-bit | kept | BMP, the honest one |
| 754 | Pixels are stored from the bottom-left corner, left to right, bottom to top | kept | BMP, the honest one |
| 754 | Each row is padded to a multiple of 4 bytes (Windows alignment, for speed) | kept | BMP, the honest one |
| 754 | Display steps: open; read the first 54 bytes of headers; check size and shrink if larger than the LCD, allowing for row padding | kept | Is it a picture at all? |
| 754 | Display steps (cont.): seek to the data offset past header and palette; convert pixels to the LCD's 16-bit colour and draw | kept | Is it a picture at all? |
| 754 | Pointer to the detailed BMP document on the disc; the experiment's focus is showing BMPs | dropped | We tell what's needed here |
| 754 | JPEG: Joint Photographic Experts Group; .jpg or .jpeg; the most common format | kept | JPEG, the clever cheater |
| 754-755 | JPEG is lossy: redundant data is discarded, so it is small but damaged; high compression visibly lowers quality, BMP does not but is large | kept | JPEG, the clever cheater |
| 755 | Quality is adjustable; ratios usually 10:1 to 40:1, higher ratio means lower quality; example of a 1.37 Mb BMP shrunk to 20.3 KB | kept | JPEG, the clever cheater |
| 755 | The text says JPEG compresses mainly high-frequency information and keeps colour well; good for the internet, 24-bit colour, continuous-tone images | kept | JPEG, the clever cheater |
| 755 | Decoding step 1: read the header (version, size, sampling factors, quantization tables, Huffman tables) before the image data | kept | JPEG, the clever cheater, the idea with the patterns; the rest is in TJpgDec |
| 755 | Decoding steps 2 and 3: read one minimum coded unit (MCU), split its colour components, Huffman decode them into 8x8 blocks | kept | JPEG, the clever cheater, the idea with the patterns; the rest is in TJpgDec |
| 755 | Decoding step 4: per block, DC difference decoding, dequantization, inverse zigzag, sign correction, inverse DCT (five steps) | kept | JPEG, the clever cheater, the idea with the patterns; the rest is in TJpgDec |
| 755-756 | Decoding steps 5 and 6: convert YCrCb to RGB per MCU; repeat for all MCUs and place them into the full picture | kept | JPEG, the clever cheater, the idea with the patterns; the rest is in TJpgDec |
| 756 | TjpgDec, a light JPEG library by the FatFs author: as little as 3 KB RAM and 3.5 KB flash; used here; manual on the disc | kept | Let somebody else unpack it |
| 756 | GIF: Graphics Interchange Format by CompuServe; GIF87a (1987), extended as GIF89a (1989) | kept | sleepy cauliflower |
| 756 | GIF is built from blocks and sub-blocks (graphics and control blocks), a data stream between Header and Trailer | kept | sleepy cauliflower, what it can do |
| 756 | LZW compression; a transparent colour can be set; one file can hold many images, shown as a slide show or animation | kept | sleepy cauliflower, what it can do |
| 756 | Three parts: header (signature and version), data stream (control identifiers, image blocks, extensions), trailer byte 0x3B (';') | kept | sleepy cauliflower, what it can do |
| 756 | Pointer to GIF documents on the disc; tip: use the example's API first, study the decoder internals afterwards | kept | Let somebody else unpack it |
| 757 | Hardware used: DS0, KEY_UP, KEY1, KEY0, serial port 1, TFTLCD, SD card, external flash; role of each | kept | The show begins |
| 757 | Restated program goals; only BMP, JPEG, JPG and GIF are decoded | kept | BMP, the honest one and JPEG, the clever cheater |
| 757 | Project 42: new group Picture with bmp.c, tjpgd.c, gif.c and piclib.c (a common wrapper), plus include paths | kept | Let somebody else unpack it |
| 757 | The codec sources are too long to print; open the project; only the key piclib.c functions are explained | dropped | We show every new file |
| 757-758 | Code: globals picinfo and pic_phy; piclib_draw_hline (bounds check, one-row LCD_Fill), since tftlcd.c has none | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 758 | Code: piclib_fill_color: copy a block of colours to the LCD | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 758 | Code: piclib_init: hook the LCD functions (read point for BMP only, draw point, fill and hline for GIF only, fillcolor for TJpgDec only) | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 758 | Code: piclib_init: record the LCD width and height and zero the image size, scale factor, window, offsets and last-drawn position | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 758-759 | Code: piclib_alpha_blend: fast RGB565 blend via 0x07E0F81F spreading, alpha 0 to 32 (more would overflow between components) | dropped | For pictures that you can see through; ours have no such dots |
| 759 | Code: ai_draw_init: scale = smaller of the width and height ratios, capped at 1; centre the picture; store scale times 8192; reset last position to 0xffff | kept | Is it a picture at all?, and in the middle of the screen |
| 759-760 | Code: is_element_ok: draw a pixel only if its position differs from the last one; optionally remember it | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 760-761 | Code: picfile_display: reject a window outside the screen or of zero size; disable fast mode if no fillcolor; store offsets | kept | Give and take, one door for both kinds |
| 760-761 | Code: picfile_display: pick the decoder by file type (stdbmp_decode, jpg_decode with fast flag, gif_decode with window); else format error | kept | Give and take, one door for both kinds |
| 760 | The fast flag speeds up JPEGs no larger than the screen | kept | Give and take |
| 761 | Code: pic_memalloc and pic_memfree: internal SRAM pool through mymalloc and myfree | dropped | Our arrays have a fixed size |
| 761 | piclib has nine functions; the two drawing helpers are only needed if the LCD driver lacks them; _pic_phy holds user-supplied LCD functions, _pic_info drives scaling | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 761-762 | What each function is for: init, alpha blend (small BMPs), centring and scale, pixel filter when shrinking, display entry point, memory | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 761 | f_typetell (in fatfs_app.c) judges the file type from the extension | kept | Is it a picture at all? |
| 762 | Code: piclib.h: _pic_phy struct of five function pointers (read_point, draw_point, fill, draw_hline, fillcolor) | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 762 | Code: piclib.h: _pic_info struct (LCD size, image size, Div_Fac times 8192, window size, offsets, current position) | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 762-763 | Code: piclib.h: prototypes of the public functions | dropped | Our program puts every picture in the middle of the screen, and needs none of this |
| 763 | Code: main: includes and variables (directory, file info, path name, count, index, pause flag, offset table) | kept | The show begins |
| 763-764 | Code: main setup: SysTick 72 MHz, interrupt group 2, LED, USART1 at 115200, LCD, keys, EN25QXX, internal memory pool | kept | The show begins |
| 764 | Code: main: wait for the SD card ("SD Card Error!", blinking LED2), FATFS_Init, mount "0:" (SD) and "1:" (SPI flash) | kept | The show begins |
| 764 | Code: main: wait for the fonts ("Font Error!"), print the title lines | dropped | The names go into the serial window |
| 764-765 | Code: main: open 0:/PICTURE (flashing error if missing), count picture files (error if none) | kept | The show begins |
| 765 | Code: main: allocate the file info, path buffer and an index table of 4 bytes per picture (error if it fails) | kept | The show begins, by going through the folder again |
| 765 | Code: main: first pass over the folder records each picture's directory offset (high nibble of the type says picture) | kept | The show begins, by going through the folder again |
| 765-766 | Code: main: loop: dir_sdi to the current index, read the entry, build the path, clear to black, display full screen in fast mode, print the name | kept | The show begins |
| 766 | Code: main: inner loop every 10 ms: auto advance when the counter passes 250, blink LED1, KEY_UP previous and KEY1 next with wrap-around | kept | The show begins |
| 766 | Code: main: KEY0 toggles pause (counter stops, LED shows it); free the buffers at the end | kept | The show begins |
| 766-767 | Explanation of main; fatfs_get_filetype_tnum (in fatfs_app.c, not printed) counts matching files | kept | The show begins |
| 767 | f_readdir only moves forward, so dir_sdi is used to jump; it is static in FatFs: remove "static" in ff.c and declare it in ff.h (highlighted warning) | dropped | We go through the folder again, so FatFs stays as it is |
| 767 | Paused: DS0 stays on; running: DS0 blinks | kept | The show begins: DS1 is on while it's paused, and nothing blinks |
| 767 | Result: pictures and names on the LCD, "SD Card Error!" without a card; figure: photo of the screen showing a portrait | kept | The show begins, with our own picture |
| 767 | Warning: copy the PICTURE folder from the disc's SD root files to the card, or nothing shows | kept | The show begins |
| 767-768 | KEY_UP or KEY1 changes picture; KEY0 pauses and resumes the automatic show | kept | The show begins |
| 768 | Homework: a simple desktop of touchable icons, for example a buzzer icon that switches the on-board buzzer | dropped | A big project; we have smaller tasks |
