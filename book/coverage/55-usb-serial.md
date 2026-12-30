# Coverage: chapter 55

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 833 | Chapter 55 "USB (slave) virtual serial port experiment": all STM32F1 chips have USB (as written); on the STM32F103 it can only be a device, not a host, which is enough for general use | kept | The introduction and Say hello |
| 833 | Goal: make a virtual serial port over the chip's USB and exchange data with the PC, behaving like the USART experiment | kept | The introduction and Say hello |
| 833 | DS0 blinks to show the system runs; DS1 shows the USB connection state | kept | The introduction and Say hello |
| 833 | Chapter map 55.1 to 55.4: USB, hardware, software, result | dropped | Our page has its own contents list |
| 834 | USB means Universal Serial Bus, an external bus standard for connecting PCs and peripherals, with plug and play and hot plugging | kept | The introduction |
| 834 | Proposed at the end of 1994 by Intel, Compaq, IBM, Microsoft and others | dropped | History that nobody needs here; the speed is in Somebody is at the door |
| 834 | Versions 1.0, 1.1, 2.0, 3.0; 1.1 and 2.0 most used, 3.0 spreading; the STM32F103 USB follows USB 2.0 | dropped | History that nobody needs here; the speed is in Somebody is at the door |
| 834 | Four wires: VCC, GND, D+, D-; the data pair is differential | kept | Somebody is at the door |
| 834 | The host has 15K pull-downs on D+ and D-, so both are low with nothing attached | kept | Somebody is at the door |
| 834 | A device pulls one line up with 1.5K: D+ for "high speed", D- for low speed, so the host detects the device and its speed | kept | Somebody is at the door (see errata.md) |
| 834 | STM32F103 has a USB device controller; PC and MCU exchange data through a dedicated packet buffer that the USB peripheral accesses directly | kept | The small room next door |
| 834 | Buffer size depends on the endpoints used and their packet sizes; each endpoint can use up to 512 bytes (dedicated 512 bytes shared with CAN); up to 16 one-way or 8 two-way endpoints | kept | The small room next door (see errata.md) |
| 834 | The USB module detects tokens, handles data and handshake packets; the hardware does the framing including CRC generation and check | kept | Mailboxes |
| 834 | Each endpoint has a buffer descriptor block: buffer address, size and number of bytes to send | kept | The small room next door |
| 834 | On a valid token the transfer happens through an internal 16-bit register and the dedicated buffer; a handshake follows, then an endpoint interrupt handled by reading status registers or using separate interrupts | kept | The strangest register in the chip |
| 835 | Interrupt mapping to three NVIC lines; USB low priority (channel 20): all USB events (correct transfer, reset and so on), firmware must find the source | kept | Something has happened! |
| 835 | USB high priority (channel 19): only correct transfer of isochronous and double-buffered bulk, for top speed | dropped | We use neither of them |
| 835 | USB wakeup (channel 42): wakeup from suspend | dropped | We use neither of them |
| 835 | Figure: USB device block diagram (transceiver DP/DM, S.I.E., suspend timer, packet buffer interface and memory, arbiter, endpoint, control and interrupt registers, APB1 wrapper, 48 MHz and PCLK1 domains, interrupt mapper) | dropped | The parts that matter to us are explained |
| 835 | Further reading: chapter 21 of the Chinese reference manual | dropped | We link to the pages of the manual |
| 835 | Writing a USB driver is complex; recommended book on playing with USB by the author "Computer Quanquan" | dropped | We link to the pages of the manual |
| 836 | Writing one from scratch would take a beginner a year or two; ST's full USB library avoids that | kept | The small room next door |
| 836 | Download link on stmcu.org (STSW-STM32121); copies on the vendor disc: STSW-STM32121.zip (source) and CD00158241.pdf (tutorial) | dropped | It belongs to ST's library. We have written our own driver |
| 836 | Figure: the package's 8 example projects (Audio_Speaker, Composite_Example, Custom_HID, Device_Firmware_Upgrade, JoyStickMouse, Mass_Storage, Virtual_COM_Port, VirtualComport_Loopback) | dropped | It belongs to ST's library. We have written our own driver |
| 836 | CD00158241 (UM0424) explains the library; ST examples are worth reading; this chapter ports Virtual_COM_Port | dropped | It belongs to ST's library. We have written our own driver |
| 836 | Hardware used: DS0 and DS1, serial port 1, TFTLCD | kept | Say hello |
| 837 | Hardware used: USB slave connector | kept | Say hello |
| 837 | Figure: USB slave schematic: USB1 pins VBUS, D-, D+, GND, shell; D+ and D- through 10 ohm resistors R2 and R3; 1.5K R1 from 3.3 V to D+ | kept | Somebody is at the door and Pull the plug, please |
| 837 | Figure: CAN schematic with the TJA1040 and the P9 header (6 CAN_RX, 5 CAN_TX, 4 PA11, 3 PA12, 2 USB_D-, 1 USB_D+) | kept | Say hello, the caps on P9 |
| 837 | USB and CAN share pins (text writes PA9 and PA10), so D+ and D- reach the MCU through header P9 | kept | Say hello and Something has happened! (see errata.md) |
| 837 | Jumpers: to use USB short P9 pins 2-4 and 1-3; PA11 is USB_D-, PA12 is USB_D+ | kept | Say hello and Something has happened! (see errata.md) |
| 837 | DS0 status, DS1 USB connection, TFTLCD shows connection info, the USB connector does the serial-like communication | kept | Say hello |
| 837 | Software section repeats the goal and LED roles | kept | Say hello |
| 838 | Project is modified from the FSMC TFTLCD experiment; code ported from ST's Virtual_COM_Port example | dropped | It belongs to ST's library. We have written our own driver |
| 838 | Figure: ST example project tree with the USB-related files circled | dropped | It belongs to ST's library. We have written our own driver |
| 838 | Step: create a USB folder in the project and copy the STM32_USB-FS-Device_Driver library folder into it | dropped | It belongs to ST's library. We have written our own driver |
| 838 | Step: create USB\CONFIG and copy six .c files from the example src: hw_config, usb_desc, usb_endp, usb_istr, usb_prop, usb_pwr | dropped | It belongs to ST's library. We have written our own driver |
| 839 | Step: copy seven headers: hw_config.h, platform_config.h, usb_conf.h, usb_desc.h, usb_istr.h, usb_prop.h, usb_pwr.h | dropped | It belongs to ST's library. We have written our own driver |
| 839 | Figure: the CONFIG folder contents | dropped | It belongs to ST's library. We have written our own driver |
| 839 | Step: add new project groups for the code; figure shows USB_CORE (core, init, int, mem, regs, sil) and USB_CONFIG (hw_config, desc, endp, istr, prop, pwr) | dropped | It belongs to ST's library. We have written our own driver |
| 840 | Only the CONFIG files need changes; the core files normally do not | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_regs.c: low-level access to the USB control registers | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_init.c: one function, USB_Init, which ties together the controller setup done in other files | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_int.c: CTR_LP (low priority) and CTR_HP (high priority) handlers | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_mem.c: handles the PMA (packet memory area, the buffer for USB/CAN) with PMAToUserBufferCopy and UserToPMABufferCopy for the two directions | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_core.c (typed usb_croe.c): the USB 2.0 protocol | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_sil.c: simplified endpoint read and write; these core files are called, not edited | dropped | It belongs to ST's library. We have written our own driver |
| 840 | hw_config.c: hardware setup (USB clock, interrupts, low power) | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_desc.c: Virtual COM descriptors | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_endp.c: non-control transfers, correct-transfer callbacks | dropped | It belongs to ST's library. We have written our own driver |
| 840 | usb_pwr.c: power management; usb_istr.c: interrupt handling; usb_prop.c: Virtual COM events such as init and reset | dropped | It belongs to ST's library. We have written our own driver |
| 840 | ST's example uses stm32_it.c for the USB interrupts: USB_LP_CAN1_RX0_IRQHandler calls USB_Istr | kept | Something has happened! |
| 841 | USBWakeUp_IRQHandler only clears the flag; here both handlers are moved into hw_config.c, so stm32_it.c is not used | dropped | It belongs to ST's library. We have written our own driver |
| 841 | For details see CD00158241.pdf; some of the copied files were modified | dropped | It belongs to ST's library. We have written our own driver |
| 841 | Step: add groups USB_CORE (driver src) and USB_CONFIG, and add the driver inc and CONFIG folders to the include paths | dropped | It belongs to ST's library. We have written our own driver |
| 841 | Code step: main.c includes (usb_lib.h, hw_config.h, usb_pwr.h and the usual ones) and variables t, len, times, usbstatus | kept | Say hello |
| 841 | Code step: init SysTick 72, priority group 2, LED, USART1 at 115200 | kept | Say hello |
| 842 | Code step: init LCD and show PRECHIN-STM32F1, www.prechin.net, USB Virtual USART TEST, USB Connecting... | dropped | We need no screen |
| 842 | Code step: wait 1800 ms, USB_Port_Set(0) to disconnect, wait 700 ms, USB_Port_Set(1) to reconnect | kept | Pull the plug, please |
| 842 | Code step: Set_USBClock, USB_Interrupts_Config, USB_Init | kept | Pull the plug, please |
| 842 | Code step: when bDeviceState changes: if CONFIGURED show "USB Connected" in blue and LED1=0 (DS1 on), else "USB disConnected" in red and LED1=1 (off) | kept | Say hello, with DS1 |
| 842 | Code step: when bit 15 of USB_USART_RX_STA is set, take the length from bits 0 to 13, print the length, echo the bytes, clear the status | kept | Say hello |
| 843 | Code step: otherwise every 200 loops print "enter data, end with Enter", every 30 loops toggle LED1, delay 10 ms | dropped | Ours waits quietly |
| 843 | Three setup calls: USB_Interrupts_Config sets the wakeup and low-priority interrupts; Set_USBClock makes 48 MHz from 72 MHz (divide by 1.5); USB_Init calls Virtual_Com_Port_init and powers the USB part | kept | Pull the plug, please |
| 843 | PA11 and PA12 are not configured: once USB is powered (PDWN bit of USB_CNTR cleared) they belong to USB only; setting PDWN gives them back | dropped | Our driver never needs the pins back |
| 843 | USB_Port_Set disables and enables the connection; doing this at reset makes the PC detect the device again without unplugging (text says "USB mouse"); code is in hw_config.c, not printed | kept | Pull the plug, please |
| 843 | Code step: USB_USART_SendData puts a byte in the transmit FIFO and wraps the write pointer at USB_USART_TXFIFO_SIZE | dropped | We put the text directly into the mailbox |
| 844 | Code step: FIFO structure in hw_config.h: buffer, writeptr, readptr; extern uu_txfifo | dropped | We put the text directly into the mailbox |
| 844 | All outgoing data goes into the FIFO first; SendData writes it, EP1_IN_Callback (usb_endp.c) reads it | dropped | We put the text directly into the mailbox |
| 844 | Code step: EP1_IN_Callback: return if empty; length up to the write pointer or the end of the array; limit to VIRTUAL_COM_PORT_DATA_SIZE (64); advance and wrap the read pointer | kept | "I'm a serial port, I swear", Serial_Send |
| 845 | Code step: copy to the endpoint 1 transmit area, set the count, mark it valid | kept | "I'm a serial port, I swear", Serial_Send |
| 845 | The callback is run from the USB interrupt code; each send is at most 64 bytes | kept | "I'm a serial port, I swear", Serial_Send |
| 845 | Code step: reception uses endpoint 3: EP3_OUT_Callback reads the data and length, passes them on, re-enables reception | kept | Something has happened!, USB_Receive |
| 845 | Code step: USB_To_USART_Send_Data loops over the bytes; bit 14 means 0x0D seen; 0x0A after it sets bit 15, anything else restarts | kept | Say hello, add_to_line |
| 846 | Without 0x0D, store the byte and count it; restart if the count passes USB_USART_REC_LEN - 1 | kept | Say hello, add_to_line |
| 846 | Same method as the USART interrupt in the serial chapter; this function plays the role of USART1_IRQHandler | kept | Say hello, add_to_line |
| 846 | Result setup: first install ST's virtual COM port driver, VCP_V1.4.0_Setup.exe on the vendor disc | kept | Say hello; no driver needed today |
| 846 | Download the program, plug the cable into USB_Slave (warning: not USB_Usart) and set P9 to USB | kept | Say hello |
| 846 | Figure: board photo showing the USB Slave socket and jumper caps on P9 between PA11 and D-, PA12 and D+ | kept | Say hello |
| 846 | The PC finds new hardware and installs the driver by itself | kept | Say hello |
| 847 | If it fails (warning mark in Device Manager, figure): Windows 7 manual install: update driver, browse to C:\Program Files (x86)\STMicroelectronics\Software\Virtual comport driver\WIN7 | dropped | Only for Windows 7 |
| 847 | Figure and result: a new port appears, COM15 here, named STMicroelectronics Virtual COM Port or "USB serial device" | kept | Say hello |
| 847 | DS1 stays on and the LCD shows "USB Connected" | kept | Say hello |
| 848 | Figure: LCD photo with the title and USB Connected | dropped | We need no screen |
| 848 | Step: open a serial tool, pick the virtual port; any baud rate works | kept | "I'm a serial port, I swear", any speed works |
| 848 | Figure: SSCOM showing the repeated prompt and a sent "www.prechin.net" reported as length 15 and echoed (screenshot port COM9) | kept | Say hello |
| 848 | Warning: tick "add CR/LF" in the serial tool; data comes back unchanged, same as the USART experiment | kept | Say hello |
| 848 | Conclusion: the PC and the board can now exchange data directly over USB | kept | Say hello |
| 848 | Homework heading is present but no task is given | dropped | Nothing to keep; we wrote our own tasks |
