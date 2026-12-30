# Errors found in the original

| PDF page | Original | Correction | Evidence |
|---|---|---|---|
| 63-64 | `*(unsigned int *)GPIOB_BSRR = ...` | `GPIOB_BSRR = ...` | The macro on page 63 already dereferences the address |
| 65 | `LCKR` is `uint16_t` | `uint32_t` | GPIO registers are 32 bits wide, as page 60 says |
| 84 | Output speeds are 2, 25, 50 MHz | 2, 10, 50 MHz | STM32F1 `MODE` bits; confirm the page in ST RM0008 |
| 89 | Enable the GPIOC clock | Enable the GPIOB clock | The code on the same page sets bit 3, GPIOB |
| 79 | Download pins can also be ordinary pins | True, but the debug port must be released first in `AFIO_MAPR` | RM0008, AFIO chapter |
| 81 | Source and sink current are described the other way round | Sourcing pushes current out of the pin, sinking takes it in | Standard definitions |
| 81-82 | The text says MOS transistors, the figures draw bipolar ones | The pin uses a P-MOS and an N-MOS | GPIO structure figure on page 80 |
| 84 | The Schmitt trigger is on in all input modes | It is off in analog mode | Page 85, and RM0008 |
| 88 | Register macros have no `volatile` | Add `volatile` | The compiler may otherwise drop register accesses |
| 92 | Flash use is Code plus RO-data | The starting values of RW-data are stored in flash too | They are copied to RAM at startup |
| 91 | `delay` uses a plain counter | Use a `volatile` counter | An optimizing compiler may remove the loop |
| 92 | Homework: set the pin to 50 MHz | Already done by the example | The value 3 written to `CRL` selects 50 MHz |
| 216 | DS0 is on PB6 | PB5 | Schematic on page 85, and tested on the Z500 |
| 221 | `TIM3_CH1_PWM_Init` | `TIM3_CH2_PWM_Init` | Code on page 220 |
| 222-223 | Auto-reload is 499 | 500, so the period is 501 ticks | The code passes 500 unchanged |
| 222-223 | CCR2 must not go above 499 | It may: above ARR the output stays active | RM0008, PWM mode |
| 222 | Too high a frequency causes visible flicker | Too low a frequency does | Slow switching is what the eye can see |
| 83 | A USART receive pin is set as an alternate function | It is set as an input | RM0008, section 9.1.4 |
| 42 | The board has two MiniUSB ports | They are micro-USB | Checked on the owner's Z500; page 43 also says a phone cable fits |
| 57 | STM32F103 chips have at most 512 KB of flash | Up to 1 MB in the largest ones | RM0008, page 54 |
| 57 | Block 5 and block 6 have the wrong limits | Block 6 starts at 0xC0000000 | Eight equal blocks of 512 MB |
| 58 | Option bytes set the BOR level | This chip has no such option | RM0008, section 3.3.3 |
| 58 | The last reserved range starts at 0x40024400 | 0x40023400 | RM0008, page 50 |
| 59-60 | Peripherals sit on four buses | Three: APB1, APB2, and AHB | The original's own table on page 60 |
| 61 | GPIO ports go from A to E | A to G | RM0008, page 173 |
| 65 | `GPIOx = GPIOB_BASE;` | It needs a cast to `GPIO_TypeDef *` | C rules for pointers |
| 57 | RAM can appear at address 0 | Only flash or the bootloader can; RAM is at 0x20000000 | RM0008, section 3.4 |
| 60 | The AHB bus starts at 0x40018000 | Only SDIO is there; ST counts the others from 0x40020000 | RM0008, page 50 |
| 16 | The Cortex-M3 Definitive Guide is an official ST manual | It is a separate book by Joseph Yiu | Its cover |
| 19 | Part 23 is a Mini USB port | Micro-USB | Checked on the owner's Z500 |
| 20 | Connect "the USB connector", without saying which | USB2, the one next to the power switch | Download circuit on page 43 |
| 21 | Replace Windows system drivers or turn off signature checks | Do not: it makes the computer less safe | General security practice |
| 28 | The M in STM32 means both Microelectronics and microcontroller | It comes from the company name | STMicroelectronics |
| 30 | The chip can be overclocked a little | 72 MHz is ST's limit | Datasheet DS5792, operating conditions |
| 30 | Most pins tolerate 5 V, with only the analog ones as exceptions | Others do not either, such as PB5 and PC13 | Datasheet DS5792, pin table |
| 30 | SWD needs two data lines | One data line and one clock line | RM0008, chapter 31 |
| 31 | The ADC measures from 0 to 3.6 V | From VREF- to VREF+ | RM0008, chapter 11 |
| 32 | The instruction bus goes through the bus matrix | It goes straight to the flash interface | RM0008, section 3.1 |
| 34 | RCC_AHBENR turns on every peripheral | Each bus has its own register | RM0008, section 3.1 |
| 39 | A crystal needs capacitors against inductance at start-up | They are the load it needs to swing at the right speed | RM0008, section 7.2.1 |
| 41 | The board uses manual reset only | R19 and C32 also give a reset at power-on | Schematic on the same page |
| 41-42 | The chip runs from 1.8 to 3.3 V | From 2.0 to 3.6 V | RM0008, section 5.1, and page 31 |
| 45 | RTS alone is enough for automatic loading | DTR must also pulse reset, because the BOOT pins are only read at a reset | RM0008, section 3.4, and tested on the Z500 |
| 47 | Without a license, Keil builds only 2 KB | The limit of its free edition is 32 KB, as far as we know; not checked, and not used in the course | Second reader |
| 73 | The crystal is set to 12 MHz | It is 8 MHz on the Z500 | Schematic on page 40 |
| 74-75 | Some pictures show settings of an STM32F4 | The board has an STM32F103 | IDCODE and options in the pictures |
| 75 | Reset and Run works through the reset pin of the JTAG connector | The picture shows a reset by software | Same page |
| 95 | CMSIS fixes the name `GPIO_SetBits` | CMSIS fixes `SystemInit`, but driver names like `GPIO_SetBits` are ST's own | The CMSIS part of the library has no such function; it is in ST's driver folder |
| 96 | The folder is called `STM32F10x_StdPeriph_Templates` | `STM32F10x_StdPeriph_Template` | The library itself, and page 97 |
| 96 | The figure shows `core_m3.h` and `system_stm32.h`, and says ARM provides both | `core_cm3.h` by ARM, `system_stm32f10x.h` by ST | The library itself, and page 97 |
| 97 | `system_stm32f10x.c` declares `SystemInit()` | It defines it; the header declares it | The library itself |
| 101 | `GPIO_RestBits` | `GPIO_ResetBits` | `stm32f10x_gpio.c` |
| 111 | The crystal is set to 12 MHz | It is 8 MHz, and the library counts on that | Schematic on page 40, `HSE_VALUE` in `stm32f10x.h` |
| 113-114 | Some pictures show an STM32F4 | The board has an STM32F103 | IDCODE and options in the pictures |
| 116 | The startup code sets the stack pointer and the program counter | The processor loads both from the vector table by itself | Same as our chapter 7; the reset code has no such lines |
| 117, 122 | `__main` sets up the user stack, and is a standard C function | It also copies starting values and clears memory, and it belongs to ARM's tools | ARM compiler documentation, from memory |
| 117 | `PRESERVE8` aligns the stack | It only declares that the code keeps the alignment | ARM assembler documentation, from memory |
| 117 | Thumb-2 instructions are 32 bits wide | They are a mix of 16 and 32 bits | The two-byte `b.n` in our own build |
| 118 | Table 54 is the vector table | That one is for connectivity line chips; ours has its own table | RM0008, vector table section |
| 119 | `BLX` looks at the `LSE` | At the LSB, the lowest bit | ARM instruction set |
| 119 | To rename `main`, change `__main` in the startup file | `__main` is a different function, which then calls `main` | Same page: main is never named there |
| 126 | The pins become outputs first and are set high afterwards | Set them high first, or the LEDs light for an instant | ODR is 0 after a reset, and low means on |
| 127 | The header is called `stm32f1xx.h` | `stm32f10x.h` | The library itself |
| 128-129 | The pictures show an STM32F4 project | The board has an STM32F103 | `GPIO_PuPd` does not exist in this library |
| 129 | `DSIABLE` | `DISABLE` | `stm32f10x.h` |
| 131 | The LED is switched on inside the loop | The code does it before the loop | Listing on the same page |
| 136 | The PLL can take HSI | Only half of HSI, so at most 64 MHz | RM0008 figure 8, and page 135 of the original |
| 136 | SysTick runs on an eighth of HCLK | On HCLK or on an eighth of it | RM0008 section 7.2 |
| 137 | The APB1 output feeds "Timer 1, 2" | Timers 2 to 7. Timers 1 and 8 are on APB2 | RM0008 figure 8 |
| 137 | SDIO gets half of HCLK | Its clock is HCLK. Only its bus interface gets half | RM0008 figure 8 |
| 139 | The two bits that choose the system clock are in `RCC->CR` | They are in `RCC->CFGR` | RM0008 section 7.3.2 |
| 139 | `SystemInit` changes to HSE, and then calls `SetSysClock` | `SetSysClock` starts HSE and changes to the PLL | `system_stm32f10x.c` |
| 143 | The comments call PCLK1 and PCLK2 AHB clocks | APB clocks | The function names on the same page |
| 146, 149 | The first 1 MB of the peripheral area holds every register on the three buses | Nearly every one. The part for external memory (FSMC) sits elsewhere | RM0008 memory map |
| 148 | The mask clears the top three bits and keeps five | Three hex digits (12 bits) and five hex digits (20 bits) | `0x000FFFFF` |
| 149, 151 | ODR and IDR of port F are at `0x40011A0C` and `0x40011A08`, of port G at `0x40011E0C` and `0x40011E08` | `0x40011C0C` and `0x40011C08`, `0x4001200C` and `0x40012008` | RM0008 memory map; only the comments are wrong |
| 155 | The library has no function to set up SysTick | `SysTick_CLKSourceConfig` in `misc.c`, which page 157 uses, and `SysTick_Config` in `core_cm3.h` | The library itself |
| 156 | VAL uses bits 0 to 24 | Bits 0 to 23 | The table on the same page |
| 156 | CALIB can be written, and holds the count for 10 ms | It can only be read, and on this chip it holds the count for 1 ms at 9 MHz | `core_cm3.h`, RM0008 section 10.1.1 |
| 158-159 | LOAD gets the number of beats | One less, because the zero counts too | `SysTick_Config` in `core_cm3.h` |
| 158 | `delay_us` can wait up to 798915 microseconds | 1864135 at 72 MHz; the comment is for a faster chip | 9 beats for each microsecond, 24 bits |
| 160 | SysTick runs on the system clock | On an eighth of it | `SysTick_Init` on page 157 |
| 162 | A piezo buzzer needs a signal, a magnetic one only needs power | That is the difference between passive and active. Both kinds exist in both versions | The same page describes a piezo buzzer that runs on plain power |
| 163 | The pin supplies less than 1 mA | About 2.6 mA | (3.3 V - 0.7 V) / 1K, from the schematic on the same page |
| 163 | 25 mA and 30 mA are close, so some people would connect the buzzer directly | 30 mA is over the limit | Same page |
| 168 | Pressing the button separates the legs that were connected | They stay connected; pressing joins the two pairs | How such a button is built; the picture on the same page shows the pairs |
| 173 | With plain `if`s, all buttons get the same priority | The first one still wins, because each branch returns | `KEY_Scan` on page 172 |
| 174 | The LED changes every 200 ms | Mostly. The counter is 8 bits wide, so after 240 it wraps to 0 early | `u8 i` on page 173 |
| 180 | The grouping is set with `HAL_NVIC_SetPriorityGrouping()` | `NVIC_PriorityGroupConfig()` in this library | The listing on the same page |
| 181 | A misspelled interrupt name in the form means that the interrupt never comes | It does not even compile. The silent mistake is a misspelled handler | We tried the handler on the board |
| 181 | `TAMP_STAMP_IRQn` | `TAMPER_IRQn` | `stm32f10x.h`, version 3.5.0 |
| 185, 187 | EXTI has 20 lines | 19 on this chip. The 20th only exists on chips with Ethernet | RM0008 section 10.2 |
| 187 | The clock of EXTI has to be switched on | EXTI has no switch. It is AFIO that needs its clock | RM0008 section 10.2.5, and page 188 of the original |
| 193 | One press causes one interrupt | It can cause several, because the button bounces | Page 168 of the original |
| 194 | `delay_ms` can be used in the handler against bouncing | It stops the SysTick that the main program is waiting for, and with our delay the program hangs | Tried on the board |
| 197 | The prescaler divides by 1 to 65535 | By 1 to 65536 | Page 200 of the original, RM0008 section 15.2 |
| 201-202 | Input capture can react to both edges at once | On this chip to one or the other | `stm32f10x_tim.h`, RM0008 `TIMx_CCER` |
| 206 | The main program lets DS1 blink | DS0 | Pages 196 and 210 |
| 207 | The heading says TIM3 | The code is for TIM4 | Same page |
| 209-210 | A reload value of 1000 gives 1000 ticks, so 500 ms | 1001 ticks, 500.5 ms. The formula needs `per + 1` | RM0008 section 15.3.2 |
| 229 | Pins 2, 3, and 5 are TXD, RXD, and SGND | On a nine-pin connector, pin 2 is RXD and pin 3 is TXD | The table on the same page |
| 230 | 15200 is a common baud rate | 115200 | Page 235 |
| 234 | RXNEIE is in `USART_CR2` | In `USART_CR1` | RM0008 section 27.6.4 |
| 236, 243 | The comment for PA10 says "analog input" | It is a floating input, as in the code | `GPIO_Mode_IN_FLOATING` on the same line |
| 241 | The USB port is connected through P5 | P4 | Schematic on page 240 |
| 245 | The interrupt function sends each letter back | It only collects them; `main` sends them back | Listings on pages 244 and 246 |
| 247 | To use the second port, change USART1 to USART2 | The clock (APB1), the pins (PA2, PA3), and the interrupt have to change too | Pages 233 and 235 |
| 250 | The picture shows the settings for an STM32F407 | The board has an STM32F103 | The name of the chip in the window |
| 252 | The light changes every 200 ms | Every 500 ms, plus the time for printing | `i%50` and `delay_ms(10)` in the listing |
| 255 | The clock is `40/ 4*2^PRE` | `40 / (4*2^PRE)`, with brackets | The examples on page 256 |
| 255 | The prescaler register has 8 bits | 3 bits | RM0008 section 19.4.2 |
| 256-257 | 800 and a divider of 64 give 1280 ms | 1281.6 ms, because the zero counts too. In practice the clock is far less precise than that | RM0008 table 96; we measured about 1250 ms |
| 258 | DS0 goes off after the reset | DS1 | Page 261 |
| 261 | It resets after 1000 ms | After about 1280 ms | Same page, higher up |
| 262 | The largest number to load is 4096 | 4095 | The counter has 12 bits |
| 264 | The chip resets when the counter reaches 0x40 | One step later, when it goes to 0x3F | Page 265, RM0008 section 20.3 |
| 266 | The table of times is for 54 MHz | The numbers in it are for 36 MHz | RM0008 table 98 |
| 266 | The time until the window opens should be a little longer than the work you watch | A little shorter, or the food comes too early | Our program: 29.1 ms, and the work takes 40 |
| 267 | A counter above the window causes a reset | Only feeding it while it is there | RM0008 section 20.3 |
| 269 | Without `WWDG_ClearFlag()`, the interrupt never comes | It would come at once, because of an old flag | RM0008 section 20.4 |
| 271 | DS1 lights up after a reset | DS0 | The listing on the same page |
| 274, 284 | One round of the counter is 65,535 ticks | 65,536 | It counts from 0 to 65,535 |
| 276 | Falling edge is `TIM_ICPolarity_Rising` | `TIM_ICPolarity_Falling` | Listing on page 282 |
| 281-283 | After a pulse of more than about four seconds, the program is ready for the next one | It still waits for a falling edge, so the next number is wrong | Listing on page 281 |
| 291 | To empty the pad, PA0 is set to low | It has to be PA1. It works anyway, because PA1 is low after a reset | `GPIO_ResetBits(GPIOA,GPIO_Pin_0)` in the listing |
| 293 | The swap in the sorting is `buf[j]=buf[j]` | `buf[i]=buf[j]` | Otherwise a number is overwritten |
| 296 | A prescaler of 6 gives 12 MHz | It divides by 7, so 10.3 MHz | RM0008 section 15.4.11 |
| 297 | Every touch prints the measured value | That line is commented out in the listing | Page 295 |
| 300 | In stop mode, all peripherals stop | The independent watchdog and the calendar keep running | RM0008 section 5.3.4 |
| 301 | The interrupts `ALRAIE`, `ALRBIE`, `WUTIE`, and `TSIE` have to be switched off | They do not exist on this chip | RM0008 chapter 18 |
| 301 | The chip waits for the interrupt of the wake-up pin | Waking up from standby is a reset, not an interrupt | RM0008 section 5.3.5 |
| 305 | In the picture, the last message has no line break, although it is in the program | The chip falls asleep before the last letter is out | Waiting for `TC` solves it, tried on the board |
| 305 | The debugger cannot load a program because the clocks of the peripherals are off | Because the processor has no clock | RM0008 section 5.3.5 |
| 307 | The ADCs can work in triple mode | Only in dual mode on this chip | RM0008 section 11.9 |
| 309 | The outside channels are IN0 to IN5 | IN0 to IN15 | The table on page 310 |
| 311 | `EXTEN` and `JEXTEN` choose the edge of the trigger | They do not exist on this chip | RM0008 section 11.12.3 |
| 313 | Injected channels can ask for DMA, too | Only the regular ones | RM0008 section 11.8 |
| 314 | The mode for the pin is `GPIO_Mode_AN` | `GPIO_Mode_AIN` | `stm32f10x_gpio.h`, and the listing on page 319 |
| 317 | The knob is on channel 5 | On channel 1 | Page 318, and the schematic |
| 319-320 | The setup starts a conversion that nobody reads | So each reading gives the result of the one before | RM0008, the EOC flag |
| 322 | The largest number is 4096 | 4095; there are 4096 different numbers | 12 bits |
| 325 | The switch for the temperature sensor is in ADC_CCR | It is TSVREFE, bit 23 of ADC_CR2 | RM0008, 11.12.3 |
| 325 | T = (Vsense - V25) / slope + 25 | T = (V25 - Vsense) / slope + 25 | RM0008, 11.10, and the program on page 329 |
| 325 | The internal sensor is accurate to about 1.5 degrees | V25 can be 1.34 to 1.52 V, which is about 21 degrees in both directions | ST datasheet DS5319, temperature sensor characteristics |
| 328 | A conversion is started during setup and never read | The first average contains a value of another channel | RM0008, 11.12.1 (EOC) |
| 334 | The light sensor is a photodiode (photoresistor in brackets) | The part in the photos of the Z500 is a photoresistor; only the schematic draws a photodiode | Board photo, LS1 |
| 335 | The sensor is on ADC3_IN16 | ADC3_IN6 | Page 337, and the schematic |
| 336 | The ADC clock is never divided in this program | It then runs at 36 MHz, and 14 MHz is the maximum | RM0008, 11.3.2, and `SystemInit` |
| 344-345 | The DAC reports when DMA is too slow (DMAUDR, DMAUDRIE, DAC_SR) | Only the value line (STM32F100) has this | RM0008, 12.3.7 and 12.5 |
| 345 | Voltage = VREF x DOR / 4095 | / 4096, like in the program on page 354 | RM0008, 12.3.5 |
| 347 | Table with the functions of PA4 and PA5 | The table comes from another chip family (it has DCMI and OTG_HS) | RM0008 has no DCMI and no OTG_HS |
| 358 | N is ARR - 1 | ARR + 1 | RM0008, 14.3.2 |
| 359 | TIM1 is on APB1 | On APB2 | RM0008, 7.3.7 |
| 360 | The result is right to half a step | With the parts in the schematic, the wobble at half power is about 0.06 V, more than 4 steps; the screenshot on page 365 is about 12 steps off | Simulation of R39, C49, R40, C50 at 281.25 kHz |
| 373 | Channels DMA1_Channel_0 to 7 and DMA2_Channel_0 to 5 | DMA1_Channel1 to 7 and DMA2_Channel1 to 5 | `stm32f10x.h` |
| 373 | The clock is switched on in AHB1ENR | In RCC_AHBENR | RM0008, 7.3.6 |
| 372 | Both sides must have the same width | They can differ, the DMA converts | RM0008, 13.3.4 |
| 374 | `DMA_Memory0BaseAddr`, `DMA_DIR_MemoryToPeripheral`, DIR[1:0] | `DMA_MemoryBaseAddr`, `DMA_DIR_PeripheralDST`, one bit | `stm32f10x_dma.h`, RM0008, 13.4.3 |
| 386 | An overflow can't cause an interrupt | It can, with OWIE | RM0008, 18.4.1 |
| 393 | `RTC_WriteBackupRegister`, `RTC_BKP_DR1` | `BKP_WriteBackupRegister`, `BKP_DR1`, as in its own program | `stm32f10x_bkp.h` |
| 395 | `RTC_Get` turns days into a date | On 31 December of every leap year it gives month 13, day 1 of the next year | Simulated for all days from 1970 to 2099 |
| 399 | The tip on changing the time quotes `HAL_RTCEx_BKUPRead` | That belongs to the HAL library; this program uses `BKP_ReadBackupRegister` | Page 392 |
| 405 | The answer and the end can be left out | Every byte needs its ninth beat, and the master has to end the transfer or begin a new one | I2C specification, UM10204 |
| 420 | `if(k>255) k=255;` with a `u8 k` | Never true: after 255 comes 0 | The range of `u8` |
| 426 | -25.0625 degrees is FE6E | FE6F | -401 in two's complement |
| 428 | PB12 makes the signals for the DS18B20 | PG11 | The schematic on the same page |
| 432 | The result is read right after the start | The sensor needs up to 750 ms, so this is the result from the time before | Page 425, table of conversion times |
| 434 | A minus sign is printed before a negative number | `%.2f` prints one, too, so there are two | The listing |
| 440 | The repeat code has 2.5 ms of high level | 2.25 ms | NEC protocol |
| 443-444 | The bits of the remote are shifted to the left | The lowest bit comes first, so every byte is backwards: key 0x19 becomes 0x98 | Page 440 and the screenshot on page 447 |
| 451 | RO and DI go to P8 | To the header P6; P8 is the connector for the wires | The schematic on the same page |
| 452 | R30 and R34 keep A and B more than 2 V apart | About 0.47 V (3.3 V over 360 + 120 + 360 ohms) | The schematic on page 451 |
| 455-456 | `RS485_Receive_Data` copies up to 64 bytes into an array of 5 | Longer messages overwrite the stack | The listings on pages 455 and 457 |
| 477 | Example with TS2 = 8 and 54 MHz | TS2 has 3 bits, 7 at most, and APB1 runs at 36 MHz | RM0008, 24.9.2 |
| 482-483 | BS1 7, BS2 6 and a prescaler of 6 give 500 kbps | 428.6 kbps | The formula on page 482 |
| 482-483 | `CAN_NART = ENABLE` switches on the repeating of messages | It switches it off (no automatic retransmission) | RM0008, 24.9.2 |
| 485 | The handler is `CAN1_RX0_IRQHandler` | `USB_LP_CAN1_RX0_IRQHandler` | Startup file for the high-density chips |
| 491 | Waiting while the status is "failed" means waiting until it is sent | While it is being sent, the status is "pending", so the loop ends at once | `stm32f10x_can.h` |
| 494 | The program starts in loopback | It starts in normal mode | The listing on page 493 |
| 506-512 | Address setup and hold times of 0x15 for writing | Both fields have 4 bits, so 5 is used | RM0008, 21.5.6 |
| 511 | The times are divided by `FSMC_CLKDivision` | Only in synchronous mode; ours counts HCLK directly | RM0008, 21.5.6 |
| 534 | `LCD_Set_Window` takes a width and a height | It takes the last column and the last row | The calls on page 536 |
| 543 | `LCD_ShowString` keeps the left edge in a `u8` | On a screen with 320 dots, edges beyond 255 go wrong | The listing |
| 565-566 | SPI can divide its clock by 6 | 2, 4, 8, 16, 32, 64, 128 or 256 | RM0008, 25.5.1 |
| 567-568 | The examples set up SPI1 and look at its flags | SPI2 | The listing on page 571 |
| 570 | The flash chip is selected with PG13 | With PB12 | The schematic on page 569 |
| 572 | 16 MB are 128 blocks | 256 blocks of 64 KB | Page 569 |
| 574 | `C8` is Eon, and the chip on the board is an EN25Q128 | On our board, `9F` answers `684018`: a BoyaMicro with 16 MB | Read from the chip |
| 584 | Up to 168 MHz, wait states 0 to 7, a 16 MHz clock after the reset, LATENCY 3 for 72 MHz | Numbers of the F4. Ours starts with 8 MHz, and needs 2 wait states at 72 MHz | RM0008, 3.3.3, and `SystemInit` |
| 592 | `WriteAddr += secremain` | `secremain` counts pieces of two bytes, so it has to be doubled | The comments in the listing |
| 594 | `STM32_FLASH_Read(..., TEXTLEN)` with an array of TEXTLEN bytes | It reads twice as many bytes and overwrites what comes behind the array | The listings on pages 590 and 594 |
| 583 | Page 3 ends at 0x0801FFFF | At 0x08001FFF | 2 KB for each page |
| 598 | The touch controller reads currents from the four corners | That's a different kind of glass; this one has four wires at the edges and measures voltages | Page 599 |
| 602 | 13*24 (314) channels | 312 | Multiplication |
| 608 | `abs(tp_dev.xfac)>2` | `abs` cuts off the decimals, so it only reacts from 3 on; `fabs` is needed | The C library |
| 620 | DS0 blinks every 200 ms | The delay in the loop is switched off with a comment | The listing on page 620 |
| 630 | The driver is ported to the STM32F7 | To the STM32F1 | The project |
| 631-632 | `mpu_dmp_init` returns 0 when the sensor doesn't answer | 0 means success, so main goes on | The listing |
| 642-644 | The temperature is shown with `temp%10` behind the point | `(temp%100)/10`, because it is the temperature times 100 | Page 636 |
| 651 | The data wires must not be swapped | They can be, inside each byte: what you write comes back the same way | The same reason as for the address wires on this page |
| 656 | The test finds 1024 KB, so the memory is good | It writes and reads each place at once, so a smaller chip would pass, too, and the last place at 1 MB is the first one again | The listing |
| 659 | The external SDRAM | SRAM | Page 648 |
| 662 | The external SDRAM | SRAM | Page 648 |
| 676-677 | SDIO has its own clock of 48 MHz, and APB2 runs at 90 MHz | Numbers of the F4. Here, SDIO gets HCLK, 72 MHz | RM0008, 22.3 |
| 689 | PD7 is set up as an input for the card | PD7 switches RS485 and resets the network chip on this board; the "card detect" contact isn't connected | The schematics on pages 451 and 687 |
| 692-694 | `SD_ReadBlock` returns early on an error | The interrupts stay switched off | The listing |
| 712-714 | `disk_ioctl` writes the number of sectors as a 32-bit value and the sector size too, and gives the block size in bytes | The sector size is a WORD, and the block size is a number of sectors | The FatFs documentation of `disk_ioctl` |
| 719-720 | `u16` variables are passed to `f_read` and `f_write` | Both write a `UINT` with 32 bits, so the neighbor on the stack is overwritten | `ff.h` |
| 728 | DS0 changes every 200 ms | Every 100 ms | The listing |
| 738-740 | Four fonts are copied into the last 4 MB of the flash chip | With 24 and 32 dots, all four need about 6 MB, so the last one doesn't fit. On our board, only 12 and 16 are there | The sizes, and the index in our chip |
| 752 | BMP files are never compressed | Some are (RLE), as the table on page 753 says | Page 753 |
| 770 | VLSI is a company from the Netherlands | VLSI Solution is from Tampere, Finland | The front page of the VS1053b datasheet |
| 776 | `CLOCKF = 0x9800` means 3 times the crystal, plus 1.0 times | That's the table of the VS1003. On the VS1053, it's 3.5 times, plus 2.0 times | VS1053b datasheet, SCI_CLOCKF |
| 781 | The player stops feeding when the file ends | Up to 2048 bytes are still in the chip, so the end of the song is cut off | VS1053b datasheet, "Playing a whole file" |
| 787 | The size of the format chunk is 20, and `0x10` means linear PCM | For PCM, the size is 16 (`0x10`) and the format is 1, as in the code on page 792 | VS1053b datasheet, 10.8.3 |
| 788 | The size of the data is the file size minus 60 | Minus 44. 60 belongs to IMA ADPCM, with its longer header | VS1053b datasheet, 10.8.3 and 10.8.4 |
| 791 | MODE is `0x5804`, "MIC" | Bit 14 chooses the line input. On this board, the microphone is on the same pin, so it still works, but without its amplifier. `0x1804` was ten times louder when we measured it | VS1053b datasheet, 10.8.1, and the schematic on page 772 |
| 811-812 | The buffer has 7 bytes, and `inputlen` can become 7 | With `inputstr[7] = 0`, it writes behind the end. 6 keys are the most | The listing: `inputstr[inputlen]=key+'0'; if(inputlen<7)inputlen++;` |
| 812 | After a partial match, the result of the second search is used as the number of matches | Bit 7 can still be set, so there seem to be more than 128 matches | The listing, line 198 |
| 818-819 | The vector table starts at `0x08000004`, and in the new program, an interrupt still goes there first | It starts at `0x08000000`, with the stack. With VTOR changed, the chip goes directly to the new table | Cortex-M3 Programming Manual (PM0056), and our own test: without the VTOR line, the program ends up in the loader's `Default_Handler` |
| 826 | The buffer for the serial port has 55 KB | Together with the 4 KB in front of it, that leaves 5 KB of RAM, and a program in the RAM can only have 48 KB | Page 821 |
| 829 | "Erase FLASH APP" | It only sets the length of the received program to 0. Nothing is erased | The listing |
| 834 | A resistor at D+ means a "high speed" device | It means full speed, 12 Mbit/s. High speed is 480 Mbit/s, and our chip can't do that | RM0008, 23.1; USB 2.0, 7.1.5 |
| 834 | Each endpoint can use up to 512 bytes | All of them together share 512 bytes, also with CAN | RM0008, 23.2 |
| 837 | USB and CAN share PA9 and PA10 | PA11 and PA12 | The schematic on the same page |
| 842-843, 847 | DS1 shows the connection and stays on | Both the status and the blinking use `LED1` in the listing | The listing |
| 843 | After a reset, the computer finds "the USB mouse" | It finds the serial port | The chapter itself |
| 851 | The driver for the SD card has to be changed to SPI | The project uses SDIO, as in the chapter about the card | Pages 851 and 852 |
| 853 | The address of the website is shown in line 50 | The text about the SD card goes into the same line, right after it | The listing, and the photo on page 855 |
| 858 | In the table, the application is layer 1 of OSI, and the cable is layer 7 | It's the other way around | ISO 7498; the text on the same page lists them in the right order |
| 863 | The header with 4 bytes comes after the data of a received packet | It comes in front | DM9000C datasheet, 9.4, and our own test |
| 865, 873 | The web page shows channel 5 of ADC1 | That's from the F4 version. On this board, the knob is on PA1, channel 1 | Page 317 |
| 872 | The web page is about the STM32F4x7 | Also from the F4 version | The photo on that page |
