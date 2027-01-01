# Coverage: chapter 12

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 133 | Chapter 12 is called "STM32 clock system" | kept | Chapter title |
| 133 | The chapter introduces the clock system and concentrates on the clock tree: once you understand the tree, where every clock comes from and goes is clear | kept | Opening |
| 133 | By going through how clocks are configured, the reader learns to change the system clock frequency | kept | Opening |
| 133 | At the end a simple blinking LED program shows how to set your own system clock | kept | Opening |
| 133 | Reading to refer to: the reset and clock control (RCC) chapter of the STM32F1xx Reference Manual (Chinese) | kept | Follow the clock, link to the manual |
| 133 | Chapter map: 12.1 clock tree, 12.2 clock configuration functions, 12.3 custom system clock, 12.4 result | dropped | The sidebar shows the sections |
| 134 | A clock matters a great deal to a microcontroller: it gives a steady machine cycle so the system can run | kept | Opening |
| 134 | The clock system is like a person's heart: if it goes wrong, the whole system collapses | kept | Opening |
| 134 | STM32 is an advanced microcontroller with many peripherals, and they do not all run at one frequency. The internal watchdog and the RTC need only thirty-something kHz, so there are several clock sources to choose from | kept | Five clocks in one chip |
| 134 | Recap: after reset STM32 first runs SystemInit, which sets the system clock to 72 MHz, then enters main | kept | Opening, link to chapter 10 |
| 134 | The board's STM32F103ZET6 can reach at most 72 MHz (overclocking aside) | kept | Follow the clock and the warning |
| 134 | Questions the clock tree answers: where the system clock value comes from and how the peripheral clocks are divided up. The tree is taken apart and explained piece by piece | kept | Opening |
| 134 | Figure: ST's clock tree (ai14752d, Chinese labels) with red boxes added, numbered 1 to 5 for the clock sources and lettered A to E for the outputs | kept | Follow the clock, as an interactive tree with the parts a beginner needs |
| 134 | Figure, box 1: 8 MHz HSI RC, feeding the SW switch directly and, through /2, the PLLSRC switch | kept | Five clocks in one chip, table, and Follow the clock, diagram |
| 134 | Figure, box 2: 4-16 MHz HSE oscillator on pins OSC_IN and OSC_OUT; it goes to SW, to PLLSRC through the PLLXTPRE switch (straight or /2), and through /128 to the RTC switch | kept | Five clocks in one chip, table, and Follow the clock, diagram |
| 134 | Figure, box 3: 40 kHz LSI RC, to the RTC switch and to the independent watchdog (IWDGCLK) | kept | Five clocks in one chip, table |
| 134 | Figure, box 4: 32.768 kHz LSE oscillator on pins OSC32_IN and OSC32_OUT | kept | Five clocks in one chip, table |
| 134 | Figure, box 5: PLLSRC switch, PLLMUL (x2, x3, x4 ... x16) and its output PLLCLK | kept | Five clocks in one chip, table, and Follow the clock, diagram |
| 134 | Figure, box A: main clock output on pin MCO, choosing PLLCLK/2, HSI, HSE or SYSCLK | kept | Who else is listening? |
| 134 | Figure, box B: RTCCLK to the RTC, chosen by RTCSEL[1:0] from HSE/128, LSE or LSI | kept | Who else is listening? |
| 134 | Figure, box C: USB prescaler /1 or /1.5 from PLLCLK, giving 48 MHz USBCLK to the USB interface | kept | Who else is listening? |
| 134 | Figure, box D: SYSCLK, maximum 72 MHz, chosen by SW from HSI, PLLCLK or HSE, then into the AHB prescaler /1, /2 ... /512 | kept | Follow the clock, without the AHB divider, which stays at 1 |
| 134 | Figure: clock security system (CSS) block watching HSE, connected to the SYSCLK switch | dropped | The security system and I2S are not used in this course |
| 134 | Figure: I2S2CLK and I2S3CLK are taken from SYSCLK, each through a peripheral clock enable gate | dropped | The security system and I2S are not used in this course |
| 134 | Figure, box E: from the AHB output, SDIOCLK and FSMCCLK through enable gates | kept | Who else is listening?, corrected |
| 134 | Figure, box E: HCLK (maximum 72 MHz) to AHB bus, core, memory and DMA; /8 to the Cortex system timer; FCLK, the Cortex free-running clock | kept | Who else is listening? and Follow the clock; the free-running clock is left out |
| 134 | Figure, box E: APB1 prescaler /1, 2, 4, 8, 16, giving PCLK1 (maximum 36 MHz) to APB1 peripherals | kept | Follow the clock, diagram |
| 134 | Figure, box E: timers 2 to 7 get the APB1 clock unchanged if the APB1 prescaler is 1, otherwise x2 | kept | Follow the clock, diagram |
| 134 | Figure, box E: APB2 prescaler /1, 2, 4, 8, 16, giving PCLK2 (maximum 72 MHz) to APB2 peripherals | kept | Follow the clock, diagram |
| 134 | Figure, box E: timers 1 and 8 get the APB2 clock unchanged if the APB2 prescaler is 1, otherwise x2 | kept | Follow the clock, diagram |
| 134 | Figure, box E: ADC prescaler /2, 4, 6, 8 after APB2, giving ADCCLK (maximum 14 MHz) to ADC1, 2, 3 | kept | Who else is listening? |
| 134 | Figure, box E: HCLK/2 through an enable gate to the SDIO AHB interface | dropped | A detail inside the SD card part |
| 134 | Figure legend: HSE = high-speed external, HSI = high-speed internal, LSI = low-speed internal, LSE = low-speed external | kept | Five clocks in one chip |
| 135 | There are 5 important clock sources: LSI, LSE, HSI, HSE, PLL | kept | Five clocks in one chip |
| 135 | By frequency: HSI, HSE and PLL are high speed; LSI and LSE are low speed | kept | Five clocks in one chip |
| 135 | By origin: external sources come from a crystal connected at the chip's crystal pins (HSE and LSE); the others are internal | kept | Five clocks in one chip |
| 135 | (1) HSI is the high-speed internal RC oscillator, 8 MHz. It can be the system clock or the PLL input | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | (2) HSE is the high-speed external clock, on chip pins 23 and 24 | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | HSE accepts an external clock or crystal of 4-16 MHz; the board has an 8 MHz crystal | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | HSE can be the system clock, the PLL input, or go to the RTC after division by 128 | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | (3) LSI is the low-speed internal RC oscillator, about 40 kHz, usable by the independent watchdog and the RTC | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | The independent watchdog can only use LSI | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | (4) LSE is the low-speed external clock, on pins PC14 and PC15 | moved | 8: the crystal pins PC14 and PC15 |
| 135 | A 32.768 kHz crystal is usually connected there for the RTC; the board already has one | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | (5) PLL is a phase-locked loop used to multiply frequency: the board crystal is only 8 MHz while the chip's maximum is 72 MHz | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | PLL input can be HSI/2, HSE or HSE/2; it is multiplied by 2 to 16 to make PLLCLK | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | If the system clock comes from PLLCLK, PLLCLK must not exceed 72 MHz | kept | Five clocks in one chip, table and text; the pins are in chapter 4 |
| 135 | Inside the main PLL there are a multiplier and dividers | kept | Follow the clock, diagram |
| 135 | Figure: cut-out of the clock tree showing HSE oscillator, PLLXTPRE (/2), PLLSRC, PLLMUL, PLLCLK, SW, SYSCLK (max 72 MHz) and CSS | kept | Follow the clock, diagram |
| 136 | The PLL input passes through the PLLMUL multiplier (HSE or HSI multiplied by 2 to 16) to give PLLCLK | kept | Five clocks in one chip and Follow the clock |
| 136 | Again: SYSCLK from PLLCLK must not exceed 72 MHz | kept | Five clocks in one chip and Follow the clock |
| 136 | Tip: overclocking is possible but it destroys system stability and is not worth it | kept | Turn it down yourself, the warning |
| 136 | Worked example: PLL source HSE, the board's 8 MHz crystal, PLLMUL x9, gives PLLCLK 72 MHz | kept | Five clocks in one chip |
| 136 | Summary: HSE into PLL, PLL as SYSCLK, so SYSCLK = 72 MHz, which is what SystemInit sets in the library template | kept | Five clocks in one chip |
| 136 | Transition: how do the sources supply peripherals and the system? The lettered boxes in "figure 11.1.1" are explained in order | dropped | Only a transition |
| 136 | (A) MCO is a clock output pin (PA8). It can output PLL/2, HSI, HSE or the system clock | kept | Who else is listening? |
| 136 | MCO can be used as a clock source for other, external systems | kept | Who else is listening? |
| 136 | (B) RTC clock can be the internal LSI, the external 32.768 kHz LSE, or HSE/128 | kept | Who else is listening? |
| 136 | (C) USB: a full-speed USB module whose serial interface engine needs 48 MHz, taken only from the PLL output, divided by 1.5 or 1 | kept | Who else is listening? |
| 136 | So to use USB the PLL must be enabled and PLLCLK set to 48 or 72 MHz | kept | Who else is listening? |
| 136 | (D) SYSCLK is the clock for the vast majority of the parts; it can come from HSI, HSE or PLLCLK | kept | Follow the clock |
| 136 | We want a high frequency, so PLLCLK is chosen; it comes from HSE or HSI multiplied by the PLL, and the earlier rule gives its value | kept | Follow the clock |
| 136 | (E) All other peripherals get their clock ultimately from SYSCLK, divided by the AHB prescaler | kept | Follow the clock |
| 136 | E1: HCLK, used by the AHB bus, core, memory and DMA | kept | Who else is listening? |
| 136 | E2: divided by 8 to the Cortex system timer (SysTick) | kept | Who else is listening? |
| 136 | E3: sent directly as the Cortex free-running clock FCLK | dropped | Never used directly in our programs |
| 137 | E4: to the APB1 prescaler; one output (PCLK1, maximum 36 MHz) for APB1 peripherals, the other to the timer multiplier (the text says "Timer 1, 2 multiplier") | kept | Follow the clock, corrected |
| 137 | E5: to the APB2 prescaler; one output (PCLK2, maximum 72 MHz) for APB2 peripherals, the other to the Timer 1 multiplier | kept | Follow the clock, corrected |
| 137 | E6: to the ADC prescaler, divided by 2, 4, 6 or 8, for ADC1/2/3; ADC maximum 14 MHz | kept | Who else is listening? |
| 137 | E7: divided by 2 and sent to SDIO | dropped | Wrong for the SD card clock itself, see errata |
| 137 | APB1 carries the low-speed peripherals: power interface, backup interface, CAN, USB, I2C1, I2C2, UART2, UART3 and others | moved | 6: the map of the roads; here, how to look it up |
| 137 | APB2 carries the high-speed peripherals: UART1, SPI1, Timer1, ADC1, ADC2, GPIO and others | moved | 6: the map of the roads; here, how to look it up |
| 137 | Memory aid: 2 > 1, so APB2 is faster than APB1 | kept | Follow the clock |
| 137 | Most clock outputs have an enable control (AHB bus, APB1 peripherals, APB2 peripherals, core clock and so on) | kept | Who else is listening? |
| 137 | Warning: a clock you want to use must be enabled, or the thing will not work | kept | Who else is listening? |
| 137 | Example: the library LED experiment enabled the GPIO clock; without it the LED does not work | kept | Who else is listening? |
| 137 | Recap: after reset SystemInit configures the clocks, then main runs. What does SystemInit do? | kept | What does SystemInit do all day? |
| 137 | How to find it: in the library LED project, open system_stm32f10x.c, or use the jump-to-function method taught earlier | kept | What does SystemInit do all day? |
| 137 | Code listing (pages 137 to 139): SystemInit(). Set HSION; reset SW, HPRE, PPRE1, PPRE2, ADCPRE, MCO | kept | What does SystemInit do all day?, in six steps, corrected |
| 138 | Code listing, continued: reset HSEON, CSSON, PLLON, HSEBYP, PLLSRC, PLLXTPRE, PLLMUL, USBPRE; clear clock interrupts, with branches for connectivity and value line chips; optional external SRAM setup | kept | What does SystemInit do all day?, in six steps, corrected |
| 139 | Code listing, end: call SetSysClock() (also configures flash latency and prefetch), then set the vector table address in SRAM or flash | kept | What does SystemInit do all day?, in six steps, corrected |
| 139 | SystemInit first resets the RCC registers (by conditional compilation) and turns on HSI with the enable bit in CR | kept | What does SystemInit do all day?, in six steps, corrected |
| 139 | After reset HSI is the system clock: the text says to see the RCC->CR description, where the low two bits being 00 selects HSI | kept | What does SystemInit do all day?, in six steps, corrected |
| 139 | So on calling SystemInit, HSI is selected first; after the registers are set it changes to HSE as system clock, then SetSysClock() is called | kept | What does SystemInit do all day?, in six steps, corrected |
| 139 | SetSysClock() sets the system clock frequency according to a macro definition | kept | What does SystemInit do all day?, the list near the top of the file |
| 139 | Code listing: SetSysClock(), choosing SetSysClockToHSE, To24, To36, To48, To56 or To72 | kept | What does SystemInit do all day?, the list near the top of the file |
| 139 | The macro is defined near the top of system_stm32f10x.c; the default is 72 MHz | kept | What does SystemInit do all day?, the list near the top of the file |
| 140 | Code listing: #define SYSCLK_FREQ_72MHz 72000000 | kept | What does SystemInit do all day?, the list near the top of the file |
| 140 | To get 36 MHz, comment that line out and add the 36 MHz definition | kept | What does SystemInit do all day?, the list near the top of the file |
| 140 | Code listing: #define SYSCLK_FREQ_36MHz 36000000 | kept | What does SystemInit do all day?, the list near the top of the file |
| 140 | By default SetSysClockTo72() runs: SYSCLK 72, AHB 72, APB2 72, APB1 36, PLL 72 MHz. Its body is not shown; the reader can open the library | kept | What does SystemInit do all day? |
| 140 | Tip: it does not matter if the internals of SystemInit are not understood, only the resulting values | kept | What does SystemInit do all day? |
| 140 | List to remember: SYSCLK 72 MHz, HCLK = SYSCLK 72, PCLK1 = SYSCLK/2 36, PCLK2 = SYSCLK/1 72, PLL 72 | kept | What does SystemInit do all day? |
| 140 | Recap: a peripheral's clock must be enabled before use. How to do it with the library | kept | Who else is listening? |
| 140 | For register-level clock setup, see the RCC chapter of the STM32F10x Reference Manual (Chinese) | kept | Follow the clock, link to the manual |
| 140 | The library wraps the clock registers in stm32f10x_rcc.c and stm32f10x_rcc.h; the header has many macros and function declarations | kept | What's in `stm32f10x_rcc.c`? |
| 140 | Three kinds of clock function: peripheral clock enable, clock source and multiplier configuration, peripheral reset; plus a few that read the source configuration | kept | What's in `stm32f10x_rcc.c`? |
| 140 | Enable functions cover peripheral clock enable and clock source enable | kept | What's in `stm32f10x_rcc.c`? |
| 140 | Code listing (pages 140 to 141): RCC_AHBPeriphClockCmd, RCC_APB2PeriphClockCmd, RCC_APB1PeriphClockCmd | kept | Who else is listening? and What's in `stm32f10x_rcc.c`? |
| 141 | The 3 functions match STM32's 3 buses (covered in the memory and registers chapter); peripherals hang on AHB and APB, so enabling a peripheral clock is enabling the clock on its bus | kept | Who else is listening? and What's in `stm32f10x_rcc.c`? |
| 141 | Example: GPIO is on APB2, so call RCC_APB2PeriphClockCmd first | kept | Who else is listening? and What's in `stm32f10x_rcc.c`? |
| 141 | Code listing: the RCC_APB2PeriphClockCmd prototype again | dropped | Shown once is enough |
| 141 | How to know which bus a peripheral is on: the reference manual, stm32f10x_rcc.h, or the earlier chapter | kept | Who else is listening?, sleepy cauliflower |
| 141 | The enable function has two parameters: which peripheral (on which bus clock), and ENABLE or DISABLE | moved | 11: Writing `led.c` |
| 141 | Example: for GPIOB pass RCC_APB2Periph_GPIOB and ENABLE | moved | 11: Writing `led.c` |
| 141 | Reading the name: RCC = reset and clock control, APB2 = the bus, Periph = peripheral, GPIOB = the port | moved | 11: Writing `led.c` |
| 141 | For GPIOA only the first argument changes, and the name can be written without looking it up; other peripherals work the same way | moved | 11: Writing `led.c` |
| 141 | Clock source enable functions: only a few important ones of the 5 kinds of source are shown | kept | What's in `stm32f10x_rcc.c`? |
| 141 | Code listing: RCC_HSICmd, RCC_LSICmd, RCC_PLLCmd, RCC_RTCCLKCmd | kept | What's in `stm32f10x_rcc.c`? |
| 141 | Each takes one parameter: ENABLE or DISABLE, for example RCC_PLLCmd enables the PLL | kept | What's in `stm32f10x_rcc.c`? |
| 141 | Source and multiplier configuration functions choose clock sources and set the multiplier; SYSCLK can come from HSE, HSI or PLLCLK | kept | What's in `stm32f10x_rcc.c`? |
| 142 | Code listing: RCC_SYSCLKConfig(RCC_SYSCLKSource_HSE) selects HSE as system clock | dropped | We show the same function with the PLL |
| 142 | APB1 runs at HCLK/2 | kept | What's in `stm32f10x_rcc.c`? |
| 142 | Code listing: RCC_PCLK1Config(RCC_HCLK_Div2) sets the low-speed APB1 clock | kept | What's in `stm32f10x_rcc.c`? |
| 142 | The multiplier functions are mainly for changing the system frequency; the last section demonstrates with a blinking LED | kept | What's in `stm32f10x_rcc.c`? |
| 142 | Code listing: RCC_APB1PeriphResetCmd and RCC_APB2PeriphResetCmd (peripheral reset functions) | kept | What's in `stm32f10x_rcc.c`? |
| 142 | High-density STM32F10x chips have no RCC_AHBPeriphResetCmd | dropped | Our chip does not have it, so we do not mention it |
| 142 | Reset functions are used like the enable functions, but reset the peripheral; the name tells them apart | kept | What's in `stm32f10x_rcc.c`? |
| 142 | The reader can look up the other functions | moved | 9: How to look things up |
| 142 | Changing the PLLMUL factor (2 to 16) changes the system frequency | kept | Five clocks in one chip |
| 142 | Code listing: RCC_PLLConfig(source, multiplier) prototype | kept | Turn it down yourself and Follow the clock, diagram |
| 142 | First parameter is the PLL source; the examples all use HSE: RCC_PLLSource_HSE_Div1 or HSE_Div2 | kept | Turn it down yourself and Follow the clock, diagram |
| 142 | Second parameter is the multiplier, RCC_PLLMul_2 to RCC_PLLMul_16 | kept | Turn it down yourself and Follow the clock, diagram |
| 142 | To make changing the clock easy, a custom function is written in the experiment's main.c | kept | Turn it down yourself |
| 142 | Code listing (pages 142 to 143): RCC_HSE_Config(div, pllm), with a header comment on its inputs | kept | Turn it down yourself |
| 143 | Code listing: RCC_DeInit, turn HSE on, and continue only if RCC_WaitForHSEStartUp returns SUCCESS | kept | Turn it down yourself |
| 143 | Code listing: AHB /1, APB1 /2, APB2 /1 | kept | Turn it down yourself |
| 143 | Code listing: configure the PLL, enable it, wait for PLLRDY | kept | Turn it down yourself |
| 143 | Code listing: select PLLCLK as SYSCLK and wait until RCC_GetSYSCLKSource returns 0x08 | kept | Turn it down yourself |
| 143 | The code comments explain the implementation | kept | Turn it down yourself |
| 143 | Tip: because the factors are parameters, the clock can be changed by changing only the call, not the function body | kept | Turn it down yourself |
| 143 | Code listing: RCC_HSE_Config(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9) gives the default 72 MHz | kept | Turn it down yourself |
| 143 | Code listing: RCC_HSE_Config(RCC_PLLSource_HSE_Div2, RCC_PLLMul_9) gives 36 MHz | kept | Turn it down yourself |
| 143 | Only div changed: HSE can go to PLLSRC directly or after division by 2, so the value is HSE_Div1 or HSE_Div2 | kept | Turn it down yourself |
| 143 | The effect of the new clock is shown by the LED's blink speed | kept | Turn it down yourself |
| 143 | Code listing (pages 143 to 144): main() calls RCC_HSE_Config for 36 MHz, then LED_Init | kept | Turn it down yourself, with measured times |
| 144 | Code listing: loop that lights D1, delay(6000000), turns it off, delay(6000000) | kept | Turn it down yourself, with measured times |
| 144 | Changing div from 1 to 2 gives 36 MHz, half speed, so the LED blinks half as fast | kept | Turn it down yourself, with measured times |
| 144 | Warning (in red): do not set the STM32 system clock above 72 MHz, or it easily crashes | kept | Turn it down yourself, the warning |
| 144 | Result: download the program in "4 experiment programs / 1 basic experiments / 5 STM32 clock system experiment"; LED DS0 on the board blinks noticeably slower | kept | Turn it down yourself, with our own program |
| 144 | Homework 1: change the LED blink speed by changing the system clock | kept | Your turn |
| 144 | Homework 2: try setting the system clock above 72 MHz and see what happens (to try only, not to use afterwards) | dropped | Not safe for the chip, see What we changed |
