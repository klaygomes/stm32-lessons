# Coverage: chapter 48

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 701 | Chapter 48 "FATFS file system experiment": raw sector reads and writes are not enough, real use needs a file system | todo | |
| 701 | A file system is how files are organized on a disk; Windows uses FAT; a new unused SD card must be formatted before a PC can use it | todo | |
| 701 | What the program does: find the SD card, mount SD and SPI flash, on first mount format and rename, show the SD capacity, blink DS0 | todo | |
| 701 | Reading: the FAT and FatFs documents on the disc; chapter map 48.1 to 48.5 | todo | |
| 702 | FatFs: free open source FAT module for small embedded systems, standard C, portable to many MCU families | todo | |
| 702 | FAT12, FAT16, FAT32, several media, several files at once, optimized for 8 and 16 bit MCUs | todo | |
| 702 | Features: Windows compatible, portable, small, configurable (up to 10 volumes, code pages, long names, RTOS, sector sizes, read only and minimal builds) | todo | |
| 702-703 | Figure and text: three layers: application (f_open, f_read, f_write, f_close), FatFs (ff.c, ff.h, not modified), low level disk I/O and clock (written by the porter) | todo | |
| 703 | Download from elm-chan.org; R0.12 ("latest") is on the disc and used here; the archive has doc and src folders | todo | |
| 703-704 | Figure and text: doc folder: English and Japanese HTML manuals, images, sample app.c files, index pages | todo | |
| 704 | Figure and text: src/option holds optional files; cc936.c converts GBK and Unicode for Simplified Chinese | todo | |
| 704 | Files: diskio.c and .h (the port), 00history, 00readme, integer.h, ff.c and ff.h (core), ffconf.h (configuration) | todo | |
| 705 | Config: _FS_TINY 0, _FS_READONLY 0, _FS_MINIMIZE 0, _USE_STRFUNC 1 | todo | |
| 705 | Config: _USE_MKFS 1, _USE_FASTSEEK 1, _USE_LABEL 1, _USE_FORWARD ignored | todo | |
| 705 | Config: _CODE_PAGE 936 (add cc936.c) | todo | |
| 705 | Config: _USE_LFN 3 (long names, buffer from ff_memalloc), _MAX_LFN 255 | todo | |
| 705-706 | Config: _LFN_UNICODE 0, _FS_RPATH 0, _VOLUMES 3 (SD, flash, later USB) | todo | |
| 706 | Config: _MAX_SS 512, _MULTI_PARTITION 0, _FS_EXFAT 1; other options in the FatFs documentation | todo | |
| 706-707 | Port step 1: copy the SD project, add a Fatfs folder with the src contents and a fatfs_app folder with fatfs_app.c and .h; figures | todo | |
| 707 | Port step 2: in Keil add a Fatfs group (diskio.c, ff.c, cc936.c, fatfs_app.c) and include paths; figure | todo | |
| 707 | Port step 3: build errors are expected until diskio.c and ffconf.h are edited; six functions to write (figure); include the SD and flash headers | todo | |
| 708 | Code: disk_initialize: SD calls SD_Init; flash calls EN25QXX_Init and sets the sector count to 2048*12; STA_NOINIT on failure | todo | |
| 709 | Code: disk_status: always returns OK, unused | todo | |
| 709-710 | Code: disk_read: reject count 0; SD reads, re-initializing and retrying until it succeeds; flash reads sector by sector; map to RES_OK or RES_ERROR | todo | |
| 710 | The flash erases in 4 KB sectors but is declared as 512 bytes to keep things simple, which multiplies erases | todo | |
| 710 | Warning: do not write to the external flash often or at all if possible, it wears out | todo | |
| 710-711 | First 12 MB of the flash go to FatFs, the rest is reserved for fonts (3.09 MB) and the user | todo | |
| 711 | Code: FLASH_SECTOR_SIZE 512, FLASH_SECTOR_COUNT 2048*12, FLASH_BLOCK_SIZE 8 | todo | |
| 711-712 | Code: disk_write: like disk_read, with retry for SD and EN25QXX_Write for flash | todo | |
| 712-714 | Code: disk_ioctl for SD: sync, sector size 512, block size from CardBlockSize, sector count capacity/512 | todo | |
| 713-714 | Code: disk_ioctl for flash: sync, sector size, block size, sector count; other drives return error | todo | |
| 714 | Code: get_fattime returns 0 (file times unused); bit layout in the comment | todo | |
| 715 | Code: ff_memalloc and ff_memfree call mymalloc and myfree on internal SRAM | todo | |
| 715 | The port is then complete; remaining macros are in the project | todo | |
| 715-716 | List of 33 API functions, f_mount to f_error, with one line each for the first 22 and the rest | todo | |
| 716 | Usage is explained in the FatFs doc folder with examples; f_mount must register a work area before any other call | todo | |
| 716 | Hardware used: DS0, serial port 1, TFTLCD, EN25Q128, TF card; no circuit of its own | todo | |
| 716-717 | Program outline and project 40 | todo | |
| 717 | Code: FATFS_Init: allocate a FATFS per volume, two FIL objects and a 512-byte buffer | todo | |
| 717 | Code: char_upper: lower case to upper case | todo | |
| 717-718 | Code: f_typetell: find the extension, upper case it, look it up in a type table; high nibble class, low nibble subtype, 0xFF unknown | todo | |
| 718-719 | Code: fatfs_getfree: total and free space in KB from f_getfree and the cluster size | todo | |
| 719-720 | Code: fatfs_copy: copy one file with an 8 KB buffer, overwrite option, progress callback that can abort | todo | |
| 721 | Code: fatfs_get_src_dname: last folder name in a path | todo | |
| 721-722 | Code: fatfs_fdsize: folder size, recursive | todo | |
| 722-725 | Code: fatfs_fdcopy: copy a folder recursively, creating folders, with progress callback | todo | |
| 725-726 | Code: fatfs_get_filetype_tnum: count the files of known types in a folder | todo | |
| 726 | Only fatfs_getfree is used here: drive "0:" SD or "1:" flash, total and free in KB | todo | |
| 726-727 | Code: main: init including EN25QXX and the internal memory pool, titles, retry SD_Init until a card is found | todo | |
| 727 | Code: main: FATFS_Init, mount "0:" and "1:" | todo | |
| 727 | Code: main: on FR_NO_FILESYSTEM (0x0D) format the flash with f_mkfs("1:",1,4096), label it PRECHIN, show the outcome | todo | |
| 727-728 | Code: main: wait for fatfs_getfree of the SD card, blinking DS1 on errors; show total and free MB | todo | |
| 728 | Code: main: toggle DS0 every 10 x 10 ms | todo | |
| 728 | Explanation of main (says DS0 blinks at 200 ms) | todo | |
| 728-729 | Result: SD capacity on the LCD, DS0 blinks; without a card "SD Card Error!"; figure of total and free size | todo | |
| 729 | For serial output, set up the terminal as before | todo | |
| 729 | Homework 1: write a file to the SD card, read it and show it on serial or LCD | todo | |
| 729 | Homework 2: get to know the common FatFs API functions | todo | |
