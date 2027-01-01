# Coverage: chapter 48

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 701 | Chapter 48 "FATFS file system experiment": raw sector reads and writes are not enough, real use needs a file system | kept | The title, the introduction and Every book needs a table of contents |
| 701 | A file system is how files are organized on a disk; Windows uses FAT; a new unused SD card must be formatted before a PC can use it | kept | The title, the introduction and Every book needs a table of contents |
| 701 | What the program does: find the SD card, mount SD and SPI flash, on first mount format and rename, show the SD capacity, blink DS0 | kept | Dear diary, once more |
| 701 | Reading: the FAT and FatFs documents on the disc; chapter map 48.1 to 48.5 | dropped | We tell what's needed here |
| 702 | FatFs: free open source FAT module for small embedded systems, standard C, portable to many MCU families | kept | Let somebody else do it |
| 702 | FAT12, FAT16, FAT32, several media, several files at once, optimized for 8 and 16 bit MCUs | kept | Let somebody else do it, the features that matter to a beginner |
| 702 | Features: Windows compatible, portable, small, configurable (up to 10 volumes, code pages, long names, RTOS, sector sizes, read only and minimal builds) | kept | Let somebody else do it, the features that matter to a beginner |
| 702-703 | Figure and text: three layers: application (f_open, f_read, f_write, f_close), FatFs (ff.c, ff.h, not modified), low level disk I/O and clock (written by the porter) | kept | Let somebody else do it |
| 703 | Download from elm-chan.org; R0.12 ("latest") is on the disc and used here; the archive has doc and src folders | kept | Get it, with the current version |
| 703-704 | Figure and text: doc folder: English and Japanese HTML manuals, images, sample app.c files, index pages | dropped | The documentation is on the same page as the download |
| 704 | Figure and text: src/option holds optional files; cc936.c converts GBK and Unicode for Simplified Chinese | dropped | Chinese file names are not needed in an English course |
| 704 | Files: diskio.c and .h (the port), 00history, 00readme, integer.h, ff.c and ff.h (core), ffconf.h (configuration) | kept | Get it |
| 705 | Config: _FS_TINY 0, _FS_READONLY 0, _FS_MINIMIZE 0, _USE_STRFUNC 1 | kept | Get it, the lines that we change |
| 705 | Config: _USE_MKFS 1, _USE_FASTSEEK 1, _USE_LABEL 1, _USE_FORWARD ignored | kept | Get it, the lines that we change |
| 705 | Config: _CODE_PAGE 936 (add cc936.c) | kept | Get it, with the page for English |
| 705 | Config: _USE_LFN 3 (long names, buffer from ff_memalloc), _MAX_LFN 255 | kept | Get it |
| 705-706 | Config: _LFN_UNICODE 0, _FS_RPATH 0, _VOLUMES 3 (SD, flash, later USB) | kept | Get it, the lines that we change |
| 706 | Config: _MAX_SS 512, _MULTI_PARTITION 0, _FS_EXFAT 1; other options in the FatFs documentation | kept | Get it, the lines that we change |
| 706-707 | Port step 1: copy the SD project, add a Fatfs folder with the src contents and a fatfs_app folder with fatfs_app.c and .h; figures | kept | Get it |
| 707 | Port step 2: in Keil add a Fatfs group (diskio.c, ff.c, cc936.c, fatfs_app.c) and include paths; figure | kept | Get it |
| 707 | Port step 3: build errors are expected until diskio.c and ffconf.h are edited; six functions to write (figure); include the SD and flash headers | kept | The five disk functions |
| 708 | Code: disk_initialize: SD calls SD_Init; flash calls EN25QXX_Init and sets the sector count to 2048*12; STA_NOINIT on failure | kept | The five disk functions |
| 709 | Code: disk_status: always returns OK, unused | kept | The five disk functions |
| 709-710 | Code: disk_read: reject count 0; SD reads, re-initializing and retrying until it succeeds; flash reads sector by sector; map to RES_OK or RES_ERROR | kept | The five disk functions |
| 710 | The flash erases in 4 KB sectors but is declared as 512 bytes to keep things simple, which multiplies erases | kept | The five disk functions |
| 710 | Warning: do not write to the external flash often or at all if possible, it wears out | kept | The five disk functions |
| 710-711 | First 12 MB of the flash go to FatFs, the rest is reserved for fonts (3.09 MB) and the user | kept | The five disk functions |
| 711 | Code: FLASH_SECTOR_SIZE 512, FLASH_SECTOR_COUNT 2048*12, FLASH_BLOCK_SIZE 8 | kept | The five disk functions |
| 711-712 | Code: disk_write: like disk_read, with retry for SD and EN25QXX_Write for flash | kept | The five disk functions |
| 712-714 | Code: disk_ioctl for SD: sync, sector size 512, block size from CardBlockSize, sector count capacity/512 | kept | The five disk functions |
| 713-714 | Code: disk_ioctl for flash: sync, sector size, block size, sector count; other drives return error | kept | The five disk functions |
| 714 | Code: get_fattime returns 0 (file times unused); bit layout in the comment | kept | Get it and Your turn |
| 715 | Code: ff_memalloc and ff_memfree call mymalloc and myfree on internal SRAM | dropped | Our settings do not need it |
| 715 | The port is then complete; remaining macros are in the project | kept | The five disk functions |
| 715-716 | List of 33 API functions, f_mount to f_error, with one line each for the first 22 and the rest | kept | Dear diary, once more, the ones that we use |
| 716 | Usage is explained in the FatFs doc folder with examples; f_mount must register a work area before any other call | kept | Dear diary, once more |
| 716 | Hardware used: DS0, serial port 1, TFTLCD, EN25Q128, TF card; no circuit of its own | kept | Get it and Dear diary, once more |
| 716-717 | Program outline and project 40 | kept | Dear diary, once more |
| 717 | Code: FATFS_Init: allocate a FATFS per volume, two FIL objects and a 512-byte buffer | kept | Dear diary, once more |
| 717 | Code: char_upper: lower case to upper case | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 717-718 | Code: f_typetell: find the extension, upper case it, look it up in a type table; high nibble class, low nibble subtype, 0xFF unknown | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 718-719 | Code: fatfs_getfree: total and free space in KB from f_getfree and the cluster size | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 719-720 | Code: fatfs_copy: copy one file with an 8 KB buffer, overwrite option, progress callback that can abort | kept | Dear diary, once more, a simpler one |
| 721 | Code: fatfs_get_src_dname: last folder name in a path | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 721-722 | Code: fatfs_fdsize: folder size, recursive | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 722-725 | Code: fatfs_fdcopy: copy a folder recursively, creating folders, with progress callback | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 725-726 | Code: fatfs_get_filetype_tnum: count the files of known types in a folder | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 726 | Only fatfs_getfree is used here: drive "0:" SD or "1:" flash, total and free in KB | dropped | Helpers for the later programs of the original; we write what we need when we need it |
| 726-727 | Code: main: init including EN25QXX and the internal memory pool, titles, retry SD_Init until a card is found | kept | Dear diary, once more |
| 727 | Code: main: FATFS_Init, mount "0:" and "1:" | kept | Dear diary, once more |
| 727 | Code: main: on FR_NO_FILESYSTEM (0x0D) format the flash with f_mkfs("1:",1,4096), label it PRECHIN, show the outcome | kept | Dear diary, once more |
| 727-728 | Code: main: wait for fatfs_getfree of the SD card, blinking DS1 on errors; show total and free MB | dropped | We write a file instead of showing the free room |
| 728 | Code: main: toggle DS0 every 10 x 10 ms | dropped | We write a file instead of showing the free room |
| 728 | Explanation of main (says DS0 blinks at 200 ms) | dropped | We write a file instead of showing the free room |
| 728-729 | Result: SD capacity on the LCD, DS0 blinks; without a card "SD Card Error!"; figure of total and free size | dropped | We write a file instead of showing the free room |
| 729 | For serial output, set up the terminal as before | moved | 21: Your board says hello |
| 729 | Homework 1: write a file to the SD card, read it and show it on serial or LCD | kept | Dear diary, once more |
| 729 | Homework 2: get to know the common FatFs API functions | kept | Your turn |
