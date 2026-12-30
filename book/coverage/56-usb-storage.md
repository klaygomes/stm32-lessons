# Coverage: chapter 56

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 849 | Chapter 56 "USB (slave) card reader experiment": follows the virtual serial port chapter and makes the STM32 USB into a card reader | kept | The introduction and Two disks behind one door |
| 849 | What the program does: detect the SD card and SPI flash, get and show their capacity (or an error), then configure USB so the PC shows two removable disks | kept | The introduction and Two disks behind one door |
| 849 | DS1 shows USB is reading or writing the SD card, also shown on the LCD; DS0 shows the system runs | kept | Work, work, work |
| 849 | Chapter map 56.1 to 56.4: card reader, hardware, software, result | dropped | Our page has its own contents list |
| 850 | The board has an SD card slot and a 16M byte SPI flash; through USB both can be read and written | kept | The introduction and Two disks behind one door |
| 850 | Done by porting the official Mass_Storage example, found under the Keil install (ARM\Examples\ST\STM32F10xUSBLib\Demos\Mass_Storage) | dropped | It belongs to ST's library. We have written our own |
| 850 | The Mass Storage class has two transports: Bulk-Only (BOT) and Control/Bulk/Interrupt (CBI) | kept | Order, bytes, done; the older way is named at the end |
| 850 | Two class requests every device must support: Get_Max_LUN and Mass Storage Reset | kept | "I'm a disk, I swear" |
| 850 | Get_Max_LUN (bmRequestType 10100001b, bRequest 11111110b): number of logical units; value 0 to 15, LUNs start at 0, no CBW to a LUN that does not exist; here Max LUN is 1, meaning two units | kept | "I'm a disk, I swear" |
| 850 | Mass Storage Reset (bmRequestType 00100001b, bRequest 11111111b) resets the device and its interface | kept | "I'm a disk, I swear" |
| 850 | BOT interface descriptor: bInterfaceClass 08h (mass storage), bInterfaceSubClass 06h (text: SCSI Primary Commands-2) | kept | "I'm a disk, I swear" |
| 850 | bInterfaceProtocol 0x00, 0x01, 0x50: the first two use interrupt transfers, 0x50 is bulk only | kept | "I'm a disk, I swear" |
| 850 | BOT needs at least three endpoints: control endpoint 0, Bulk-In (device to host, endpoint 1 here) and Bulk-Out (host to device, endpoint 2 here) | kept | "I'm a disk, I swear" |
| 850 | ST's example reads an SD card (SDIO) and NAND flash as two logical units | dropped | It belongs to ST's library. We have written our own |
| 851 | Changes needed: the SD driver part (text says changed to SPI) and NAND operations replaced by SPI flash operations | kept | Two disks behind one door (see errata.md) |
| 851 | All low-level disk access is in mass_mal.c: change MAL_Init, MAL_Write, MAL_Read and MAL_GetStatus | kept | Two disks behind one door, with our own functions |
| 851 | Hardware used: DS0 and DS1, serial port 1, TFTLCD, USB slave connector, SD card, SPI flash; circuits covered earlier (no pins listed) | kept | Work, work, work |
| 851 | Software section repeats the behaviour and LED roles | kept | Work, work, work |
| 851 | Project is modified from the SDIO SD card experiment; create a USB folder and copy the STM32_USB-FS-Device_Driver library folder | dropped | It belongs to ST's library. We have written our own |
| 852 | Create USB\CONFIG and copy the src and inc files of the Mass_Storage example; some code is modified, see the source | dropped | It belongs to ST's library. We have written our own |
| 852 | Step: add groups USB_CORE and USB_CONFIG and add the driver inc and CONFIG folders to the include paths | dropped | It belongs to ST's library. We have written our own |
| 852 | Code step: main.c includes (memory, key, SDIO SD, flash, mass_mal, USB library, usb_bot and others) | dropped | It belongs to ST's library. We have written our own |
| 852 | Code step: extern Max_Lun (0 means one disk, 1 means two); variables offline_cnt, tct, USB_STA, Divece_STA | kept | Two disks behind one door |
| 852 | Code step: init SysTick 72, priority group 2, LED, USART1 at 115200 | kept | Work, work, work |
| 853 | Code step: init LCD, SPI flash (EN25QXX) and the internal memory pool; show PRECHIN-STM32F1, USB Card Reader TEST, www.prechin.net | dropped | We need no screen |
| 853 | Code step: if SD_Init fails set Max_Lun=0 (one disk only) and show "SD Card Error!" | kept | Two disks behind one door |
| 853 | Code step: SD is logical unit 1: size from SDCardInfo.CardCapacity, block 512 bytes, block count, show the size in MB (comment: cards over 4G need two u32 values) | kept | Two disks behind one door and Who are you, and how big? |
| 853 | Code step: if the flash ID is not EN25Q128 show "EN25QXX Error!" | dropped | We ask for the size only; the chapter about the flash chip checks its name |
| 853 | Code step: SPI flash is logical unit 0: only the first 12M bytes, block 512, show "EN25QXX FLASH Size:12MB" | kept | Two disks behind one door |
| 853 | Code step: wait 1800 ms, disconnect USB, wait 700 ms | kept | Work, work, work; pulling the plug is in the chapter before |
| 854 | Code step: reconnect USB, show "USB Connecting..." | kept | Work, work, work; pulling the plug is in the chapter before |
| 854 | Code step: allocate Data_Buffer (BULK_MAX_PACKET_SIZE x 2 x 4) and Bulk_Data_Buff (one packet) from internal memory | dropped | Our arrays have a fixed size |
| 854 | Code step: USB_Interrupts_Config, Set_USBClock, USB_Init, wait 1800 ms | kept | Work, work, work |
| 854 | Code step: main loop every 1 ms; when USB_STATUS_REG changes clear the line and show "USB Writing..." (bit 0) or "USB Reading..." (bit 1) | kept | Work, work, work, with DS1 |
| 854 | Code step: show or clear "USB Write Err" (bit 2) and "USB Read Err" (bit 3) | kept | Work, work, work, with DS1 |
| 854 | Code step: when bDeviceState changes show "USB Connected" or "USB DisConnected" | kept | Work, work, work, with DS1 |
| 854 | Code step: every 200 loops toggle LED1 to show the system runs | kept | Work, work, work, DS0 |
| 855 | Code step: bit 4 (host polled) clears offline_cnt and sets CONFIGURED; after more than 10 periods without it (about 2 s) set UNCONNECTED; then clear USB_STATUS_REG | dropped | Our driver sees a quiet line after 3 ms |
| 855 | A global USB_STATUS_REG records the USB state so the LCD can show it | dropped | Our driver sees a quiet line after 3 ms |
| 855 | Result: download, insert an SD card, use the USB slave socket (warning: not USB_Usart) and set P9 to USB | kept | Work, work, work |
| 855 | Figure: board photo with the USB Slave socket and P9 jumper caps (PA11 to D-, PA12 to D+) | kept | Work, work, work |
| 855 | Figure: LCD photo: title, SD Card Size 3781MB, EN25QXX FLASH Size 12MB, USB Connected | dropped | We need no screen |
| 856 | The PC finds new hardware and installs the driver by itself (figure) | kept | Work, work, work |
| 856 | Result: DS1 off, DS0 blinking, two disks on the PC (figure: PRECHIN 11.9 MB and a 3.68 GB USB drive) | kept | Work, work, work |
| 856 | Device Manager shows a new USB Mass Storage Device and two disk drives, PRECHIN SD Flash Disk and PRECHIN SPI Flash Disk (figure) | kept | Who are you, and how big? |
| 856 | The PC can read and write the SD card or SPI flash; DS1 lights and the LCD shows the state during access | kept | Work, work, work |
| 856 | Warning: do not write to the SPI flash often, or it is easily worn out | kept | Work, work, work, the warning |
| 856 | Homework heading is present but no task is given | dropped | Nothing to keep; we wrote our own tasks |
