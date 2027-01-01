# Coverage: chapter 03

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 27 | Chapter 3 is titled "Introduction to the STM32" | kept | Title and opening |
| 27 | Aim: get to know the STM32 better, to prepare for the study that follows | kept | Title and opening |
| 27 | Chapter map: 3.1 what the STM32 is, 3.2 how STM32 relates to ARM, 3.3 the STM32F103ZET6, 3.4 what the STM32 can do, 3.5 how to study the STM32 | dropped | The sidebar shows the sections |
| 28 | Reading the name literally: "ST" is STMicroelectronics, the name of a company | kept | What's in the name? |
| 28 | "M" is short for Microelectronics and means microcontroller (muddled: the M in STM comes from the company name; ST's datasheet defines the whole prefix "STM32" as an Arm-based 32-bit microcontroller) | kept | What's in the name? |
| 28 | Advice: take care to tell a microcontroller from a microprocessor (the original does not say what the difference is) | kept | What's in the name? |
| 28 | "32" means 32 bit: it is a 32-bit microcontroller | kept | What's in the name? |
| 28 | ARM is a British chip design company. Its biggest success is its 32-bit embedded CPU cores, the ARM series, of which ARM7 and ARM9 are the most used (dated) | kept | Who's ARM? |
| 28 | ARM mainly supplies IP (Intellectual Property) cores: the core structure of a CPU, only the most central part, not a complete processor | kept | Who's ARM? |
| 28 | ARM sells the core to semiconductor companies such as Philips, Samsung, Atmel, even Intel, and many others | kept | Who's ARM? |
| 28 | To compete in the 8-bit market ARM released the Cortex-M series of cores | kept | Who's ARM? |
| 28 | An STM32 is a Cortex-M core packaged together with peripherals and other parts, giving today's very popular 32-bit embedded processor | kept | Who's ARM? |
| 28 | Our board uses the STM32F103, which has an M3 core. Cortex-M3 uses the ARMv7-M architecture | kept | Who's ARM?, without the architecture name |
| 28 | ARMv7 defines three series with clearly separate jobs. "A": high-end operating systems based on virtual memory, and user applications | kept | Who's ARM? |
| 28 | "R" series: real-time systems | kept | Who's ARM? |
| 28 | "M" series: microcontrollers | kept | Who's ARM? |
| 28 | Cortex-M4 uses ARMv7-ME (the usual name is ARMv7E-M), Cortex-M0 uses ARMv6-M, Cortex-A5 and A8 use ARMv7-A, the classic ARM7 family uses ARMv4T | dropped | Architecture names are not needed; What we changed says so |
| 28-29 | Section 3.3 starts with how STM32 parts are classified (table on page 29, captioned "Table 4-2, STM8 and STM32 classification"). Columns: CPU bits, core, series, description | kept | A big family |
| 29 | Table rows, 32-bit, Cortex-M0: STM32F0 entry level; STM32L0 low power (L0 is really Cortex-M0+) | kept | A big family |
| 29 | Table rows, 32-bit, Cortex-M3: STM32F1 basic line, 72 MHz (highlighted in red); STM32F2 high performance; STM32L1 low power | kept | A big family |
| 29 | Table rows, 32-bit, Cortex-M4: STM32F3 mixed signal; STM32F4 high performance, 180 MHz (highlighted; only some F4 parts reach 180 MHz); STM32L4 low power | kept | A big family |
| 29 | Table row, 32-bit, Cortex-M7: STM32F7 high performance | kept | A big family |
| 29 | Table rows, 8-bit, core "enhanced 6502" (ST calls it the STM8 core, its own design): STM8S standard line (highlighted); STM8AF automotive version of the standard line; STM8AL low power automotive; STM8L low power | dropped | 8-bit chips are left out; What we changed says so |
| 29 | Figure (table): part naming rule, using STM32F103RBT6 as the example, split into 7 fields. Field 1 "STM32": 32-bit microcontroller with an ARM Cortex-M core | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Naming field 2 "F": the chip sub-series (ST's datasheet: product type, F = general purpose) | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Naming field 3 "103": enhanced series (ST's name is performance line; the text of the same page calls F1 the basic line) | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Naming field 4 "R", pin count: T 36, C 48, R 64, V 100, Z 144, I 176 pins | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Naming field 5 "B", Flash size: 6 = 32 KB, 8 = 64 KB, B = 128 KB, C = 256 KB, D = 384 KB, E = 512 KB, G = 1 MB | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Naming field 6 "T", package: H = BGA, T = LQFP, U = VFQFPN | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Naming field 7 "6", temperature range: 6 = -40 to 85 C, 7 = -40 to 105 C | kept | Figure fig-chip-name, without 176 pins, which this family does not offer |
| 29 | Figure: ST's colour naming poster for STM8 and STM32, example STM32F051R8T6xxx. Family: STM32 = 32-bit MCUs, STM8 = 8-bit MCUs | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, product type: A automotive, F foundation, L ultra-low power, S standard, T touch sensing, W wireless, xP Fastrom | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, specific features (3 digits, depends on series, list not complete). STM32: 051 entry level; 103 STM32 foundation; 303 103 upgraded with DSP and analog; 407 high performance and DSP with FPU; 152 ultra-low power. STM8 and STM8A: 103 mainstream access line; F52 automotive CAN; L31 automotive low end | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, pin count: D 14; Y 20 (STM8); F 20 (STM32); E 24 and 25; G 28; K 32; T 36; H 40; S 44; C 48 and 49; U 63; R 64 and 66; J 72; M 80; O 90; V 100; Q 132; Z 144; A 169; I 176 and 201 (176+25); B 208; N 216; X 256; automotive: 8 = 48, 9 = 64, A = 80 | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, code size in KB: 0=1, 1=2, 2=4, 3=8, 4=16, 5=24, 6=32, 7=48, 8=64, 9=72, A=96 or 128 (STM8A only), B=128, Z=192, C=256, D=384, E=512, F=768, G=1024, H=1536, I=2048 | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, package: B plastic DIP, D ceramic DIP (both dual in-line), G ceramic QFP, H LFBGA/TFBGA, I UFBGA 0.5 pitch, J UFBGA 0.8 pitch, K UFBGA 0.65 pitch (I, J, K: for new product series only, existing series use H), M plastic SO, P TSSOP, Q plastic QFP, T QFP, U UFQFPN, V VFQFPN, Y WLCSP | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, temperature range in C: 6 and A = -40 to +85; 7 and B = -40 to +105; 3 and C = -40 to +125; D = -40 to +150 | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, firmware royalties: U universal, not for production (sampling and tools); V MP3 decoder; W MP3 codec; J 0.80 mm (as printed); D IS2T Java | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Poster, options: xxx Fastrom code, or xTR tape and reel; Dxx no RTC (STM8L); Dxx BOR off with special bonding + standard boot; Dxx BOR off with I2C boot (special); Sxx BOR off; Ixx BOR on; no letter BOR on + standard boot; or Yxx die revision (Y) | dropped | Codes for other families; ours are in fig-chip-name |
| 29 | Advice: for learning, pick F1 or F4. F1 stands for the basic line: M3 core, 72 MHz. F4 stands for high performance: M4 core, 180 MHz | kept | A big family |
| 29-30 | From F1 to F4 (429 series and above), beyond the different core and higher clock, the obvious upgrades are an LCD controller, a camera interface and SDRAM support (several F4 parts below 429 also have a camera interface) | kept | A big family |
| 30 | In a real project, choose the chip according to what the project needs | kept | A big family |
| 30 | Our board uses the STM32F103ZET6 | kept | What's inside ours? |
| 30 | Figure (photo): the chip, a square flat package with pins on all four sides and a pin 1 dot, marked with the ST logo, "e4", "Z", "STM32F103ZET6", "22GX1 93", the ARM logo, "MLT 22 025" and "06" | moved | 2: the chip is on the board map there |
| 30 | Figure: LQFP144 pinout. Pins 1 to 36 (left side): PE2, PE3, PE4, PE5, PE6, VBAT, PC13-TAMPER-RTC, PC14-OSC32_IN, PC15-OSC32_OUT, PF0, PF1, PF2, PF3, PF4, PF5, VSS_5, VDD_5, PF6, PF7, PF8, PF9, PF10, OSC_IN, OSC_OUT, NRST, PC0, PC1, PC2, PC3, VSSA, VREF-, VREF+, VDDA, PA0-WKUP, PA1, PA2 | dropped | The text sends the reader to the datasheet table; What we changed says so |
| 30 | Pinout, pins 37 to 72 (bottom): PA3, VSS_4, VDD_4, PA4, PA5, PA6, PA7, PC4, PC5, PB0, PB1, PB2, PF11, PF12, VSS_6, VDD_6, PF13, PF14, PF15, PG0, PG1, PE7, PE8, PE9, VSS_7, VDD_7, PE10, PE11, PE12, PE13, PE14, PE15, PB10, PB11, VSS_1, VDD_1 | dropped | The text sends the reader to the datasheet table; What we changed says so |
| 30 | Pinout, pins 73 to 108 (right): PB12, PB13, PB14, PB15, PD8, PD9, PD10, PD11, PD12, PD13, VSS_8, VDD_8, PD14, PD15, PG2, PG3, PG4, PG5, PG6, PG7, PG8, VSS_9, VDD_9, PC6, PC7, PC8, PC9, PA8, PA9, PA10, PA11, PA12, PA13, NC (not connected), VSS_2, VDD_2 | dropped | The text sends the reader to the datasheet table; What we changed says so |
| 30 | Pinout, pins 109 to 144 (top): PA14, PA15, PC10, PC11, PC12, PD0, PD1, PD2, PD3, PD4, PD5, VSS_10, VDD_10, PD6, PD7, PG9, PG10, PG11, PG12, PG13, PG14, VSS_11, VDD_11, PG15, PB3, PB4, PB5, PB6, PB7, BOOT0, PB8, PB9, PE0, PE1, VSS_3, VDD_3 | dropped | The text sends the reader to the datasheet table; What we changed says so |
| 30 | Resources (1), core: 32-bit high performance ARM Cortex-M3 processor | kept | What's inside ours?, corrected |
| 30 | Clock up to 72 MHz; "you can actually overclock a little" (outside ST's specification: 72 MHz is the maximum) | kept | What we changed: we do not recommend running it faster |
| 30 | Single-cycle multiplication and hardware division | kept | What's inside ours?, corrected |
| 30 | (2) I/O: 144 pins, of which 112 are I/O | kept | What's inside ours?, corrected |
| 30 | Most I/O pins tolerate 5 V, except the analog channels (other pins also do not, for example PB5 and PC13 to PC15) | kept | What's inside ours?, corrected |
| 30 | Debugging: SWD and JTAG are supported; SWD needs only 2 data lines (really one data line and one clock line) | kept | What's inside ours? |
| 30 | (3) Memory: 512 KB Flash, 64 KB SRAM | kept | What's inside ours? |
| 30-31 | (4) Clock, reset and power management: 2.0 to 3.6 V supply and I/O voltage | kept | What's inside ours? |
| 31 | Power-on reset, power-down reset and a programmable voltage monitor | kept | What's inside ours? |
| 31 | Powerful clock system: external high speed crystal of 4 to 16 MHz | kept | What's inside ours? |
| 31 | Internal 8 MHz high speed RC oscillator | kept | What's inside ours? |
| 31 | Internal 40 kHz low speed RC oscillator, the watchdog clock (the independent watchdog only) | kept | What's inside ours? |
| 31 | Internal PLL (phase locked loop, frequency multiplier): the system clock is usually the external or internal high speed clock multiplied by the PLL (the internal one is halved first) | kept | What's inside ours? |
| 31 | External low speed 32.768 kHz crystal, mainly the RTC clock source | kept | What's inside ours? |
| 31 | (5) Low power: three modes, Sleep, Stop and Standby | kept | What's inside ours? |
| 31 | A battery can power the RTC and the backup registers | kept | What's inside ours? |
| 31 | (6) ADC: three 12-bit converters, up to 21 external channels | kept | What's inside ours? |
| 31 | Conversion range 0 to 3.6 V (the reference is the supply voltage; the upper limit is really VREF+, at most VDDA) | dropped | Wrong in the original; the ADC chapter covers the range |
| 31 | Internal channels can be used to measure the chip's internal temperature | kept | What's inside ours? |
| 31 | Built-in reference voltage (an internal channel that can be measured, not the converter's reference) | dropped | A detail for the ADC chapter |
| 31 | (7) DAC: two 12-bit converters | kept | What's inside ours? |
| 31 | (8) DMA: 12 channels, 7 on DMA1 and 5 on DMA2 | kept | What's inside ours? |
| 31 | DMA works with these peripherals: timers, ADC, DAC, SDIO, I2S, SPI, I2C and USART | dropped | A list to look up, not to learn here |
| 31 | (9) Timers: up to 11. 4 general purpose, 2 basic, 2 advanced, 1 system timer, 2 watchdog timers | kept | What's inside ours? |
| 31-32 | (10) Communication interfaces: up to 13. 2 I2C, 5 serial ports, 3 SPI, 1 CAN 2.0, 1 USB full speed, 1 SDIO | kept | What's inside ours? |
| 32 | Question: with so many pins, how do we find what each one does? Look it up in the chip datasheet | kept | What's inside ours? |
| 32 | The datasheet is in the course files at \6--芯片资料\开发板芯片数据手册\STM32F103ZET6.pdf (6, chip documents, datasheets for the board's chips) | dropped | We do not have the disc |
| 32 | Figure (screenshot): the datasheet's contents list with "Table 5. High-density STM32F103xx pin definitions" boxed in red under section 3, Pinouts and pin descriptions, and the table itself with the LQFP144 column boxed. Lesson: open this table and read the column for our package | kept | What's inside ours?, described in words |
| 32 | Screenshot, table columns: pin number per package (BGA144, BGA100, WLCSP64, LQFP64, LQFP100, LQFP144), pin name, type, I/O level (FT), main function after reset, alternate functions (default and remap) | kept | What's inside ours?, described in words |
| 32 | Screenshot, rows by LQFP144 pin (type I/O unless noted): 1 PE2 FT, TRACECK/FSMC_A23; 2 PE3 FT, TRACED0/FSMC_A19; 3 PE4 FT, TRACED1/FSMC_A20; 4 PE5 FT, TRACED2/FSMC_A21; 5 PE6 FT, TRACED3/FSMC_A22; 6 VBAT, type S (supply); 7 PC13-TAMPER-RTC, main PC13, TAMPER-RTC; 8 PC14-OSC32_IN, main PC14, OSC32_IN; 9 PC15-OSC32_OUT, main PC15, OSC32_OUT; 10 PF0 FT, FSMC_A0. No remap entries in these rows | kept | What's inside ours?, described in words |
| 32 | Figure: system architecture of the STM32F103. A box "STM32 chip" joined to an outline holding everything. Cortex-M3 core (designed by ARM) joins the bus matrix by three two-way buses I, S and D (the I bus really goes straight to the Flash interface, not through the matrix) | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 32 | Same figure: the bus matrix joins FLASH, peripherals and SRAM; the peripherals block joins GPIO, USART, I2C, SPI and so on. All of this apart from the core is labelled "designed by ST". DMA is not drawn | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 32 | The bus matrix diagram that follows is for the STM32F103 series and does not cover the connectivity line (the original prints "internet type", a typo) | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 33 | Figure: ST's system architecture diagram (RM0008 Figure 1). Masters: Cortex-M3 with ICode, DCode and System buses; DMA1 with channels 1 to 7; DMA2 with channels 1 to 5, each set feeding a selector | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 33 | Same figure: ICode runs straight from the core to the Flash interface, which joins the Flash. DCode, System, DMA1 and DMA2 enter the bus matrix. The matrix leads to the Flash interface, SRAM, FSMC and the AHB system bus | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 33 | Same figure: on the AHB system bus sit SDIO, reset and clock control (RCC), Bridge 1 (to APB2) and Bridge 2 (to APB1) | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 33 | Same figure, APB2: ADC1, ADC2, ADC3, USART1, SPI1, TIM1, TIM8, GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOF, GPIOG, EXTI, AFIO | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 33 | Same figure, APB1: DAC, PWR, BKP, bxCAN, USB, I2C2, I2C1, UART5, UART4, USART3, USART2, SPI3/I2S, SPI2/I2S, IWDG, WWDG, RTC, TIM7, TIM6, TIM5, TIM4, TIM3, TIM2 | kept | Figure fig-chip-roads, simplified, with a link to the full picture |
| 33 | Same figure: DMA request lines run from the APB2 peripherals, the APB1 peripherals and SDIO back to DMA1 and DMA2 (SDIO's goes to DMA2 only) | dropped | A detail for the DMA chapter |
| 33 | In low, medium and high density parts the main system is built from four masters (driving units): the Cortex-M3 DCode bus (D-bus) and System bus (S-bus), and general purpose DMA1 and DMA2 | kept | The buses inside and Figure fig-chip-roads |
| 33 | And four slaves (passive units): internal SRAM, internal Flash, FSMC, and the AHB to APB bridges (AHB2APBx), which connect all APB devices | kept | The buses inside and Figure fig-chip-roads |
| 33 | All are interconnected through a multilayer AHB bus architecture | kept | The buses inside and Figure fig-chip-roads |
| 33 | ICode bus: connects the core's instruction bus to the Flash instruction interface; instruction prefetch happens on it | kept | The buses inside and Figure fig-chip-roads |
| 33-34 | DCode bus: connects the core's DCode bus to the Flash data interface (literal loading and debug access) | kept | The buses inside and Figure fig-chip-roads |
| 34 | System bus: connects the core's system bus (peripheral bus) to the bus matrix, which manages access between the core and DMA | kept | The buses inside and Figure fig-chip-roads |
| 34 | DMA bus: connects the DMA's AHB master interface to the bus matrix, which manages access by the CPU DCode and DMA to SRAM, Flash and peripherals | kept | The buses inside and Figure fig-chip-roads |
| 34 | Bus matrix: arbitrates between the core system bus and the DMA master bus, using a round robin algorithm | kept | The buses inside and Figure fig-chip-roads |
| 34 | In connectivity line parts the matrix has 5 masters (CPU DCode, System bus, Ethernet DMA, DMA1, DMA2) and 3 slaves (Flash interface FLITF, SRAM, AHB2APB bridges) | dropped | About other chips |
| 34 | In other parts it has 4 masters (CPU DCode, System bus, DMA1, DMA2) and 4 slaves (FLITF, SRAM, FSMC, AHB2APB bridges) | kept | The buses inside |
| 34 | AHB peripherals are connected to the system bus through the bus matrix, which allows DMA access | kept | The buses inside |
| 34 | AHB/APB bridges: two of them give synchronous connections between the AHB and the two APB buses | kept | The buses inside, as small bridges |
| 34 | APB1 is limited to 36 MHz; APB2 runs at full speed, up to 72 MHz | kept | The buses inside |
| 34 | For the address map of the peripherals on each bridge, see the memory map chapter of the STM32F1xx reference manual (Chinese edition) | kept | Manual link in The buses inside |
| 34 | After every reset all peripherals except SRAM and FLITF are off | kept | The buses inside, corrected in What we changed |
| 34 | Warning: before using a peripheral you must turn on its clock by setting RCC_AHBENR (incomplete: it is RCC_AHBENR, RCC_APB2ENR or RCC_APB1ENR, depending on the bus) | kept | The buses inside, corrected in What we changed |
| 34 | The STM32F1 clock system is fairly complex and is covered on its own in a later experiment chapter | dropped | We do not point ahead |
| 34 | What the STM32 can be used for depends on its internal resources. It has very many communication interfaces, so it can talk to any module that has the same interface | kept | What can you build with it? |
| 34 | USART examples: ESP8266 Wi-Fi module, GSM module, Bluetooth module, GPS module, fingerprint recognition module, IoT module, serial (UART controlled) display | kept | What can you build with it? |
| 34 | I2C examples: EEPROM, MPU6050 gyroscope, 0.96 inch OLED screen, capacitive touch screen | kept | What can you build with it? |
| 35 | SPI examples: serial Flash, W5500 Ethernet, VS1003/1053 audio module, SPI OLED screen, resistive touch screen | kept | What can you build with it? |
| 35 | AD/DA examples: light sensor module, smoke sensor module, flammable gas sensor module, simple oscilloscope | kept | What can you build with it? |
| 35 | Other interfaces are not listed. In one sentence: the STM32 can do a great many things | kept | What can you build with it? |
| 35 | Everyday products that can be built with STM32: smart wristband, micro quadcopter, self-balancing vehicle, floor sweeping robot, mobile POS terminal (printed "POST"), smart rice cooker, 3D printer, robot, mobile payment scanner, smart home control system | kept | What can you build with it? |
| 35 | Figures (four photos): a smart wristband showing "1928" and a footprints icon; a quadcopter with propeller guards; a two-wheeled balancing car with a circuit board and two geared motors; a round robot vacuum cleaner (DEEBOT) | dropped | Photos of products; the text names them |
| 36 | Figure (photo): a handheld payment terminal (Lakala "Shoukuanbao", model C821E) with keypad, its screen showing a charge of 888.88 yuan and "insert IC card or swipe" | dropped | Photos of products; the text names them |
| 36 | In short, learning the STM32 well is very useful, and among the many STM32 chips the M3 core STM32F103ZET6 is the first choice | kept | A big family: why to start with an F1 |
| 36 | Encouragement: study this course carefully and learning the STM32 is not hard | dropped | The encouragement is in chapter 1, in our own words |
| 36 | Study method (1), basic peripherals: GPIO input and output, external interrupts, timers, serial port. Once you understand these four you have basically got started with an MCU | kept | How to learn this without going crazy |
| 36 | (2) Basic peripheral interfaces: SPI, I2C, WDG (watchdogs), FSMC, ADC/DAC, SDIO and others. How they work is almost the same on every chip; chips just have more or fewer of them | kept | How to learn this without going crazy |
| 36 | (3) Advanced features: RTOS, LwIP, FatFs, emWin, USB and others, and some applications | kept | How to learn this without going crazy |
| 36 | (4) Strengthen your C. C is the foundation of foundations in embedded development; weak C badly limits how fast and how deep you can learn. Embedded experts are all C experts | kept | How to learn this without going crazy |
| 36 | Book advice: Tan Haoqiang's "C Programming, 4th edition" is good for starting and firming up the basics, but it is far from enough on its own | kept | How to learn this without going crazy |
| 36 | Also consult "Pointers on C" (《C与指针》), "The Way of C Pointer Programming" (《C指针编程之道》, title translated) and others | kept | How to learn this without going crazy, one of the two books, which exists in English |
| 36 | These are provided in the course files at "8--STM32相关资料\C语言加油站" (8, STM32 related material, C language booster folder) | dropped | We do not have the disc |
| 36-37 | (5) Write lots of programs yourself. Remember: programming skill comes from practice, not from watching | kept | How to learn this without going crazy |
| 37 | Many beginners follow the code while watching videos, then do not know where to start when writing alone, and make mistakes such as wrong upper or lower case and misspelled keywords | kept | How to learn this without going crazy |
| 37 | (6) When you hit a problem, search online: Baidu or the major forums | kept | How to learn this without going crazy |
| 37 | Forum: Prechin Technology forum, www.prechin.net | moved | 1: that chapter links to PRECHIN |
| 37 | Forum: "ST official forum", www.stmcu.org (did not load when checked; verify the address before printing it) | kept | How to learn this without going crazy, with ST's English community instead |
