# Coverage: chapter 08

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 77 | Controlling the high and low level of an I/O pin is the simplest peripheral on any microcontroller | kept | Opening |
| 77 | Goal: light an LED on the board by writing STM32 registers, on top of the register template created earlier | kept | Opening |
| 77 | Where to read more: reference manual chapter on GPIO and AFIO, especially for the registers | kept | Manual links in the tips and in Let's write it |
| 77 | What the reader will learn: how to make a GPIO output high and low | kept | Opening |
| 77 | Chapter map: 8.1 GPIO introduction, 8.2 hardware, 8.3 software, 8.4 result | dropped | The sidebar shows the sections |
| 78 | GPIO means general purpose input output: ports whose input and output are controlled by software | kept | Meet the pins |
| 78 | GPIO pins connect to external devices for communication, control and data collection | kept | Meet the pins |
| 78 | The simplest use is lighting an LED by driving a pin high or low | kept | Meet the pins |
| 78 | GPIO can also be an input, for example reading whether a button is pressed from the pin level | kept | Meet the pins |
| 78 | The board's chip is the STM32F103ZET6 | kept | Meet the pins |
| 78 | The chip has 144 pins | kept | Meet the pins |
| 78 | Figure: LQFP144 pinout, all 144 pins numbered and named around the package | dropped | Too dense for beginners; the text says how to look a pin up |
| 78 | Not every pin is a GPIO; pins fall into several groups | kept | Meet the pins |
| 78 | Power pins: VDD, VSS, VREF+, VREF-, VSSA, VDDA | kept | Meet the pins |
| 78 | Crystal pins: PC14, PC15, OSC_IN, OSC_OUT | kept | Meet the pins |
| 78 | Crystal pins can also be used as ordinary pins | kept | Meet the pins |
| 79 | Reset pin: NRST, with no other use | kept | Meet the pins |
| 79 | Download pins: PA13, PA14, PA15, PB3, PB4 are for JTAG or SW download | kept | Meet the pins |
| 79 | Download pins can also serve as ordinary or special function pins; the datasheet lists the extra functions | kept | Meet the pins |
| 79 | The STM32 serial port pins can also be used for downloading | moved | 4: that chapter covers downloading and boot modes |
| 79 | BOOT pins: BOOT0 and PB2 (BOOT1) | kept | Meet the pins |
| 79 | PB2 can also be used as an ordinary pin | kept | Meet the pins |
| 79 | The levels of BOOT0 and BOOT1 choose the boot mode at startup | kept | Meet the pins |
| 79 | GPIO pins: PA, PB, PC, PD and so on, and they are most of the chip's pins | kept | Meet the pins |
| 79 | Each port has 16 pins, for example PA0 to PA15 | kept | Meet the pins |
| 79 | To find a pin's functions, read the datasheet, chapter 3, Table 5 | kept | Meet the pins |
| 79 | Tip: the datasheet is on the disc at `6--chip data\board chip datasheet\STM32F103ZET6.pdf` | dropped | We do not have the disc |
| 79 | Figure: part of datasheet Table 5 (pin definitions): package pin numbers, name, type, I/O level (FT), main function after reset, default and remap alternate functions, rows PE2 to PE6, VBAT, PC13 to PC15 | dropped | The text points to the table; only FT matters here |
| 80 | Figure: legend of Table 5. Pin types S, I, I/O. I/O structures FT (5 V tolerant), FTf (FT and FM+), TTa (3.3 V, wired to ADC), TC (standard 3.3 V), B (BOOT0), RST (reset with weak pull-up) | dropped | The text points to the table; only FT matters here |
| 80 | Note inside the legend figure: unless a note says otherwise, all I/Os are floating inputs during and after reset | kept | What's inside a pin? |
| 80 | From the table you get pin name, type, tolerated voltage and alternate functions | kept | Meet the pins |
| 80 | Tip: the board schematic already labels every pin function, so read the schematic instead of looking each pin up | kept | Meet the pins |
| 80 | Figure: GPIO internal structure with eight numbered parts: 1 protection diodes, 2 switchable pull-up and pull-down, 3 P-MOS and N-MOS pair, 4 output data register, 5 alternate function output, 6 input data register, 7 alternate function input, 8 analog input. Also shows the bit set/clear register, TTL Schmitt trigger, output control, selector, and the input and output driver blocks | kept | Figure fig-pin-inside, simplified: the diodes are in the text, BSRR is in Let's write it |
| 80 | Understanding this diagram makes all the GPIO modes clear | kept | What's inside a pin? |
| 80 | The I/O port at the right edge is the physical pin; everything else is inside the chip | kept | What's inside a pin? |
| 81 | Two protection diodes guard against too high or too low voltage on the pin | kept | What's inside a pin? |
| 81 | Above VDD_FT or VDD the upper diode conducts and absorbs the high voltage | dropped | The tip is that they catch wrong voltages; the diode details are not needed yet |
| 81 | Below VSS the lower diode conducts, so abnormal voltage does not burn the chip | dropped | The tip is that they catch wrong voltages; the diode details are not needed yet |
| 81 | Warning: the diodes do not make the pin able to do anything. A motor wired directly will not turn or will burn the chip | kept | What's inside a pin?, warning box |
| 81 | High power loads need a power driver and isolation circuit | kept | What's inside a pin?, warning box |
| 81 | STM32 pins are for control, not for driving loads | kept | What's inside a pin?, warning box |
| 81 | Pull-up and pull-down each have a switch that sets the pin's default level | kept | What's inside a pin? |
| 81 | Pull-up on: default high. Pull-down on: default low. This removes the undefined state | kept | What's inside a pin? |
| 81 | Both switches off is floating mode: the pin voltage is undefined | kept | What's inside a pin? |
| 81 | A multimeter on a floating pin reads only one point something volts, and it keeps changing | kept | What's inside a pin? |
| 81 | Tip: normally configure pull-up or pull-down so the pin has a default state | kept | What's inside a pin? |
| 81 | Pull-up, pull-down and floating are configured in GPIOx_CRL and GPIOx_CRH (see reference manual) | kept | Figure fig-pin-inside, with live code |
| 81 | The internal pull-up is weak and gives little current | kept | What's inside a pin? |
| 81 | For a larger current, add an external pull-up resistor | kept | What's inside a pin? |
| 81 | After the diodes the path splits: input side on top, output side below | kept | What's inside a pin? |
| 81 | The P-MOS and N-MOS pair gives two output types: push-pull and open-drain | kept | What's inside a pin? |
| 81 | Push-pull is named after how the two transistors work | kept | What's inside a pin? |
| 81 | Push-pull, unit input high: P-MOS on, N-MOS off, output high (3.3 V) | kept | What's inside a pin? |
| 81 | Push-pull, unit input low: P-MOS off, N-MOS on, output low (0 V) | kept | What's inside a pin? |
| 81 | The two transistors take turns, one for sink current and one for source current (the original's definitions look swapped) | kept | Said as pushing up and pulling down |
| 81 | Push-pull has much better load capacity and switching speed than the ordinary way | kept | What's inside a pin? |
| 82 | Figure: push-pull equivalent circuit, two bipolar transistors in series from VDD to GND, bases tied to IN, OUT taken from the middle | dropped | fig-pin-inside shows the same two transistors at work |
| 82 | Open-drain: the P-MOS is always off, whatever the input | kept | What's inside a pin? |
| 82 | Open-drain, input low: N-MOS on, output low | kept | What's inside a pin? |
| 82 | Open-drain, input high: N-MOS off, pin is neither high nor low, called high impedance | kept | What's inside a pin? |
| 82 | To output high in open-drain, an external pull-up resistor is required and provides the high level | kept | What's inside a pin? |
| 82 | Figure: open-drain equivalent circuit, one bipolar transistor to GND, IN on its base, resistor R8 from VDD to OUT | dropped | fig-pin-inside shows it |
| 82 | Wired-AND: with many open-drain pins joined, any one pin low pulls the whole line low | kept | What's inside a pin? |
| 82 | Only when all pins are high impedance does the pull-up's VDD set the line level | kept | What's inside a pin? |
| 82 | Pull-up to 3.3 V gives 3.3 V out; pull-up to 5 V gives 5 V out | kept | What's inside a pin? |
| 82 | How to get 5 V from a pin: open-drain mode plus external pull-up to 5 V | kept | What's inside a pin? |
| 82 | Warning: this needs a 5 V tolerant pin | kept | What's inside a pin? |
| 82-83 | Open-drain is used on buses that need wired-AND, such as I2C and SMBus | kept | What's inside a pin? |
| 83 | Open-drain is also used where voltage levels do not match, such as the 5 V case | kept | What's inside a pin? |
| 83 | Push-pull is used for 0 to 3.3 V outputs that switch fast | kept | What's inside a pin? |
| 83 | Tip: choose push-pull unless open-drain is really required | kept | What's inside a pin? |
| 83 | Push-pull or open-drain is set in GPIOx_CRL and GPIOx_CRH (see reference manual, GPIO and AFIO chapter) | kept | Figure fig-pin-inside, with live code |
| 83 | The output data register GPIOx_ODR feeds the transistor pair, so changing it changes the pin level | kept | What's inside a pin? |
| 83 | The set/reset register GPIOx_BSRR changes the output by changing ODR | kept | Let's write it |
| 83 | Pins have a second function: another peripheral's output joins the data register path into the transistor pair | kept | What's inside a pin? |
| 83 | The trapezoid in the diagram selects alternate function or ordinary I/O | kept | What's inside a pin? |
| 83 | Example: configure a pin as USART alternate function to send data; the serial peripheral controls the pin | kept | What's inside a pin? |
| 83 | Input data register: the signal comes from the pin through the pull resistors and Schmitt trigger | kept | What's inside a pin? |
| 83 | The Schmitt trigger turns the analog signal into a digital 0 or 1, stored in the input data register | kept | What's inside a pin? |
| 83 | Read GPIOx_IDR to know the pin level | kept | What's inside a pin? |
| 83 | Alternate function input: the pin signal goes to another on-chip peripheral, which reads it | kept | What's inside a pin? |
| 83 | Example: USART receive pin configured as alternate function to receive remote data | kept | What's inside a pin?, corrected: the manual says a receiving pin is set as an input |
| 84 | Analog input: used when the pin is an ADC channel; the signal does not pass the Schmitt trigger | kept | What's inside a pin? |
| 84 | Why: after the Schmitt trigger only 0 and 1 are left, and the ADC needs the original analog signal | kept | What's inside a pin? |
| 84 | Analog output: with the DAC, the analog signal leaves the pin directly, not through the transistor pair | kept | What's inside a pin? |
| 84 | The internal structure decides which modes GPIO can be configured in | kept | Figure fig-pin-inside |
| 84 | Input modes: analog, pull-up, pull-down, floating | kept | Figure fig-pin-inside |
| 84 | In input mode the Schmitt trigger is on, output is disabled, and GPIOx_IDR reads the pin | kept | What's inside a pin? |
| 84 | Pull-up and pull-down inputs: the resistor decides the default level | kept | What's inside a pin? |
| 84 | Floating input: level undefined, set fully by the outside signal; the original says it can be used for buttons | kept | What's inside a pin? and What we changed |
| 84 | Analog input is used for ADC sampling | kept | What's inside a pin? |
| 84 | Output push-pull: both transistors work, ODR sets high or low | kept | What's inside a pin? |
| 84 | Output open-drain: only the N-MOS works, ODR gives high impedance or low | kept | What's inside a pin? |
| 84 | Output speed can be set: the original lists 2, 25 and 50 MHz (looks wrong, F1 has 2, 10, 50) | kept | Let's write it, corrected |
| 84 | Output speed is the highest rate at which the pin can switch between high and low | kept | Let's write it, corrected |
| 84 | Higher speed uses more power; if power is not critical, set the maximum | kept | Let's write it, corrected |
| 84 | In output mode the Schmitt trigger is on, so IDR still reads the real pin state | kept | What's inside a pin? |
| 84 | Alternate function mode (push-pull or open-drain): output enabled, speed configurable | kept | Figure fig-pin-inside and text |
| 84 | In alternate function mode the output comes from a peripheral and GPIOx_ODR has no effect | kept | Figure fig-pin-inside and text |
| 84 | In alternate function mode input still works through IDR, but usually the peripheral's own registers are used to get the data | dropped | Not needed until the serial port chapter |
| 85 | Analog mode: transistor pair off, Schmitt trigger off, pull-up and pull-down disabled (they have no effect) | kept | What's inside a pin? |
| 85 | In analog mode other peripherals input and output through the analog channel | kept | What's inside a pin? |
| 85 | Writing different values to GPIO registers changes the mode | kept | Figure fig-pin-inside |
| 85 | Reminder: always check the reference manual register description for details | kept | Manual links |
| 85 | GPIOx_CRL and GPIOx_CRH set both mode and output speed | kept | Let's write it |
| 85 | CRL controls the low eight pins of a port, CRH the high eight | kept | Let's write it |
| 85 | Figure: LED schematic: VCC3.3 through R12 1K to DS0 to net LED0, and through R14 1K to DS1 to net LED1 | kept | Figure fig-led-circuit |
| 85 | Figure: chip schematic strip showing net LED0 on PB5 (pin 135, also I2C1_SMBAI, SPI3_MOSI, I2S3_SD) | kept | How is our LED connected? |
| 85 | Figure: chip schematic strip showing net LED1 on PE5 (pin 4, also TRACED2, FSMC_A21) | kept | How is our LED connected? |
| 85 | Reading schematics: the same net label means connected (recap) | kept | How is our LED connected? |
| 85 | DS0 cathode is on PB5 and DS1 cathode is on PE5 | kept | How is our LED connected? |
| 85 | PB5 low turns DS0 on | kept | How is our LED connected? |
| 85 | PB5 high turns DS0 off | kept | How is our LED connected? |
| 85 | The other LEDs are controlled the same way | kept | How is our LED connected? |
| 85 | Tip: on another board, change the pin and level in the program; the principle is the same | kept | How is our LED connected? |
| 85 | This chapter's task: light DS0 by driving PB5 low | kept | Let's write it |
| 85-86 | Step: copy the register project template made in the earlier chapter and write the program on it | kept | Let's write it |
| 86 | The template has three files: startup_stm32f10x_hd.s, main.c, stm32f10x.h | moved | 7: that chapter builds the project files |
| 86 | main.c and stm32f10x.h are still empty; only the startup file has content | moved | 7: that chapter builds the project files |
| 86 | The startup file is written in assembly; it runs first at power-up and builds the environment for C | kept | Now make it blink |
| 86 | Its instructions are Cortex-M3 instructions; see the instruction set chapter of the Cortex-M3 Definitive Guide (Chinese edition) | moved | 10: that chapter explains the startup file line by line |
| 86 | The startup file is supplied by ST; you modify it if needed and do not rewrite it | moved | 10: that chapter explains the startup file line by line |
| 86 | It can be found in the KEIL5 install folder or the ST library; add it to the project | moved | 10: that chapter explains the startup file line by line |
| 86 | Different chips and compilers use different startup files, with the same function | moved | 10: that chapter explains the startup file line by line |
| 86 | Startup job: initialise the stack pointer SP | moved | 10: that chapter explains the startup file line by line |
| 86 | Startup job: initialise the program counter PC | moved | 10: that chapter explains the startup file line by line |
| 86 | Startup job: set heap and stack sizes | moved | 10: that chapter explains the startup file line by line |
| 86 | Startup job: set the entry address of the interrupt vector table | moved | 10: that chapter explains the startup file line by line |
| 86 | Startup job: configure external SRAM as data memory (user configured; ordinary boards may have none) | moved | 10: that chapter explains the startup file line by line |
| 86 | Startup job: call SystemInit() to configure the system clock | kept | Now make it blink |
| 86 | Startup job: set the C library branch entry __main, which ends up calling main | kept | Now make it blink |
| 86 | The last two jobs are the ones to understand | moved | 10: that chapter explains the startup file line by line |
| 86 | Tip: use the editor search (Ctrl+F) to find the reset code in the file | moved | 10: that chapter explains the startup file line by line |
| 87 | Figure: startup file lines 148 to 158, the Reset_Handler routine (PROC, EXPORT [WEAK], IMPORT __main and SystemInit, LDR, BLX, LDR, BX, ENDP) | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 148 is a comment; `;` in assembly is like `//` in C | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 149 defines the routine Reset_Handler; PROC is like defining a C function | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 150 EXPORT makes Reset_Handler callable from other modules, like a C declaration | moved | 10: that chapter explains the startup file line by line |
| 87 | [WEAK] is a weak definition: a same-named function elsewhere wins at link time, otherwise this one is used without error | moved | 10: that chapter explains the startup file line by line |
| 87 | Tip: if WEAK is unclear, ignore it | moved | 10: that chapter explains the startup file line by line |
| 87 | Lines 151 and 152 IMPORT say __main and SystemInit are in other files, found at link time | moved | 10: that chapter explains the startup file line by line |
| 87 | We must write SystemInit ourselves | dropped | Our own startup file does not call it |
| 87 | SystemInit normally sets the chip clocks (AHB, APB and other buses) so the chip runs stably | kept | Now make it blink |
| 87 | Warning: do not confuse __main with main | moved | 10: that chapter explains the startup file line by line |
| 87 | __main is not ours: it is created at build time, sets up stack, heap and environment, then jumps to our main | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 153 loads the SystemInit address into R0 | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 154 jumps to R0 and runs SystemInit | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 155 loads the __main address into R0 | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 156 jumps to R0 and runs __main, after which main is entered | moved | 10: that chapter explains the startup file line by line |
| 87 | Line 157 ends the routine | moved | 10: that chapter explains the startup file line by line |
| 88 | Summary: define SystemInit to set the clock; at power-up SystemInit runs, then our main | kept | Now make it blink |
| 88 | To use registers from C they must be wrapped; this code goes in stm32f10x.h | kept | Let's write it |
| 88 | Code step: PERIPH_BASE = 0x40000000 | kept | Let's write it, registers.h |
| 88 | Code step: APB2PERIPH_BASE = PERIPH_BASE + 0x10000 | kept | Let's write it, registers.h |
| 88 | Code step: GPIOB_BASE = APB2PERIPH_BASE + 0x0C00 | kept | Let's write it, registers.h |
| 88 | Code step: GPIOB registers CRL 0x00, CRH 0x04, IDR 0x08, ODR 0x0C, BSRR 0x10, BRR 0x14, LCKR 0x18 | kept | registers.h has CRL and BSRR, and Your turn adds ODR; CRH, IDR, BRR, and LCKR are not used here |
| 88 | Code step: AHBPERIPH_BASE = PERIPH_BASE + 0x20000 | kept | Let's write it, registers.h |
| 88 | Code step: RCC_BASE = AHBPERIPH_BASE + 0x1000 | kept | Let's write it, registers.h |
| 88 | Code step: RCC_APB2ENR at RCC_BASE + 0x18 | kept | Let's write it, registers.h |
| 88 | GPIO sits on the APB2 bus: Block2 peripheral base plus APB2 offset gives the APB2 base | kept | Let's write it |
| 88 | GPIOB offset gives the GPIOB base; each register offset gives the register address | kept | Let's write it |
| 88 | Casting an address to `unsigned int*` and dereferencing it with `*` reads or writes the register | moved | 6: that chapter teaches it; registers.h uses it |
| 88-89 | Warning (common mistake): every peripheral needs its clock enabled, or it will not work even if the port is set up correctly | kept | Let's write it |
| 89 | RCC base address: the datasheet "4 Memory mapping" section shows RCC is on the AHB bus | kept | Let's write it |
| 89 | Reference manual "6.3.7 APB2 peripheral clock enable register (RCC_APB2ENR)" gives the port clock bit | kept | Manual link for RCC_APB2ENR |
| 89 | The original says to enable the GPIOC clock (wrong: it must be GPIOB) | kept | What we changed |
| 89 | Figure (code listing): first main.c with five numbered steps | kept | Let's write it |
| 89 | Code step 1: include stm32f10x.h | kept | Let's write it |
| 89 | Code step 2: an empty SystemInit function | dropped | Our own startup file does not call SystemInit |
| 89 | Code step 3: `RCC_APB2ENR \|= 1<<3;` | kept | Let's write it |
| 89 | Code step 4: `GPIOB_CRL &= ~(0x0F<<(4*5));` then `GPIOB_CRL \|= (3<<4*5);` | kept | Let's write it |
| 89 | Code step 5: `GPIOB_BSRR=(1<<(16+5));` then an empty `while(1)` loop | kept | Let's write it |
| 89 | The header only defines registers; any file using them must include it or compiling fails | moved | 7: that chapter explains the project files |
| 89 | The program enters SystemInit first; without that function the build reports an error | dropped | Our own startup file does not call it |
| 89 | Our SystemInit does nothing | dropped | Our own startup file does not call it |
| 89-90 | PB5 needs the GPIOB clock enabled to output low | kept | Let's write it |
| 90 | Bit 3 of RCC_APB2ENR enables the GPIOB clock: 1 on, 0 off, hence 1 shifted left by 3 | kept | Let's write it |
| 90 | Step 4 sets PB5 as general purpose push-pull output, chosen in the CRx registers | kept | Let's write it |
| 90 | CRL is for the low 8 pins and CRH for the high 8 (repeated) | kept | Let's write it |
| 90 | Tip: without a special need, outputs normally use push-pull | kept | Let's write it |
| 90 | In CRx every 4 bits control one pin | kept | Let's write it |
| 90 | BSRR upper 16 bits reset: a 1 drives that pin low, a 0 does nothing | kept | Let's write it |
| 90 | BSRR lower 16 bits set: a 1 drives that pin high, a 0 does nothing | kept | Let's write it |
| 90 | So driving PB5 low means 1 shifted left by 16+5 | kept | Let's write it |
| 90 | To blink, output low and high in a loop | kept | Now make it blink |
| 90 | A delay after each level is needed so the eye can see it, so we write a delay function | kept | Now make it blink |
| 90 | Figure (code listing, pages 90-91): blinking main.c with function header comment blocks | kept | Now make it blink |
| 90 | Code step: `typedef unsigned int u32;` | dropped | We write unsigned int, so there is nothing extra to learn |
| 91 | Code step: `void delay(u32 i) { while(i--); }` | kept | Now make it blink |
| 91 | Code step: main keeps the clock and CRL setup and the first BSRR reset before the loop | kept | Now make it blink |
| 91 | Code step: loop does BSRR=1<<(16+5), delay(0xFFFFF), BSRR=1<<5, delay(0xFFFFF) | kept | Now make it blink |
| 91 | The only additions are the delay function and the high output | kept | Now make it blink |
| 91 | The low 16 bits of BSRR produce the high output | kept | Now make it blink |
| 91 | The delay works by keeping the CPU busy in a while loop | kept | Now make it blink |
| 91 | Warning: the delay is not accurate; precise delays come later, and the exact length does not matter here | kept | Now make it blink |
| 91 | u32 is a typedef for unsigned int; 32 refers to its size (4 bytes) | dropped | We do not use u32 |
| 91 | The largest value of i is 0xFFFFFFFF | dropped | We do not use u32 |
| 91 | Tip: change the argument to blink faster or slower | kept | Before you run it, take a guess |
| 91 | Step: compile the program | kept | Try it on the board |
| 92 | Figure: Keil build output: Code=228, RO-data=320, RW-data=0, ZI-data=1024, hex file created, 0 errors, 0 warnings, 1 second | kept | Try it on the board, with our own tools |
| 92 | Expected result of the build: no errors and no warnings | kept | Try it on the board, with our own tools |
| 92 | Flash used is 548 bytes (228+320) | kept | Try it on the board, with our own tools |
| 92 | SRAM used is 1024 bytes (1024+0) | kept | Try it on the board, with our own tools |
| 92 | Code: flash taken by the program | kept | Try it on the board, with our own tools |
| 92 | RO-data: read only data, constants, stored in flash | kept | Try it on the board, with our own tools |
| 92 | RW-data: initialised variables, stored in SRAM | kept | Try it on the board, with our own tools |
| 92 | ZI-data: zero initialised (uninitialised) variables, stored in SRAM | kept | Try it on the board, with our own tools |
| 92 | Warning: program size is not the .hex file size but Code plus RO-data | kept | Try it on the board, with our own tools |
| 92 | Step: burn the .hex file into the chip, or download with an ARM debugger | kept | Try it on the board |
| 92 | The ARM debugger needs setup in KEIL5; see the register template chapter | dropped | We flash over USB; the debugger gets its own lesson |
| 92 | Expected result: the DS0 LED on the board blinks | kept | Try it on the board |
| 92 | Homework 1: using the reference manual GPIO registers, set the pin speed to 50 MHz | dropped | The program already does this, as the chapter says |
| 92 | Homework 2: blink DS1 | kept | Your turn |
| 92 | Homework 3: light DS0 and DS1 using GPIOx_ODR | kept | Your turn |
| 92 | Homework 4: make DS0 and DS1 light alternately, like a running light | kept | Your turn |
| 92 | Homework 4 hint: choose the delay carefully; too short and the eye sees nothing | kept | Your turn |
