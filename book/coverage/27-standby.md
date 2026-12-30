# Coverage: chapter 27

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 298 | Chapter 27 is called "Standby wake-up experiment" | kept | Title and opening |
| 298 | Purpose: learn the STM32's standby and wake-up function | kept | Title and opening |
| 298 | Goal of the program: DS0 blinks while running; after 5 seconds the chip enters standby and DS0 goes out, with messages printed by printf on the serial port; the KEY_UP button wakes it | kept | Title and opening |
| 298 | Reading to refer to: "STM32F10x Reference Manual (Chinese)", chapter 4, Power control (PWR) | kept | Your turn, link to the manual |
| 298 | Chapter map: 27.1 standby mode, 27.2 configuration steps, 27.3 hardware, 27.4 software, 27.5 result | dropped | The sidebar shows the sections |
| 299 | Section 27.1.1: many microcontrollers have low-power modes (MSP430, STM8L), and so does the STM32 | kept | Opening and Light sleep, deep sleep, and nearly dead |
| 299 | By default, after a system or power-on reset the chip is in Run mode: HCLK clocks the CPU, which executes the program | kept | Opening and Light sleep, deep sleep, and nearly dead |
| 299 | When the CPU does not need to keep running (for example, waiting for an outside event), low-power modes save power | kept | Opening and Light sleep, deep sleep, and nearly dead |
| 299 | The user picks the best mode from lowest consumption, fastest start-up and available wake-up sources | kept | Opening and Light sleep, deep sleep, and nearly dead |
| 299 | Tip for Run mode: power can be reduced by lowering the system clock speed | kept | Light sleep, deep sleep, and nearly dead |
| 299 | Tip for Run mode: switch off the clocks of APBx and AHB peripherals that are not used | kept | Light sleep, deep sleep, and nearly dead |
| 299 | There are 3 low-power modes, for different levels of saving | kept | Light sleep, deep sleep, and nearly dead, interactive picture |
| 299 | Sleep mode: the CM3 core stops, peripherals keep running | kept | Light sleep, deep sleep, and nearly dead, interactive picture |
| 299 | Stop mode: all clocks stop | kept | Light sleep, deep sleep, and nearly dead, interactive picture |
| 299 | Standby mode: the 1.8 V core supply is switched off | kept | Light sleep, deep sleep, and nearly dead, interactive picture |
| 299 | Power consumption falls from one mode to the next; standby uses the least | kept | Light sleep, deep sleep, and nearly dead, interactive picture |
| 299 | Figure, summary table of the low-power modes. Columns: mode, entry, wake-up, effect on 1.8 V domain clocks, effect on VDD domain clocks, voltage regulator | kept | Light sleep, deep sleep, and nearly dead, interactive picture, in simple words |
| 299 | Table, Sleep (sleep-now or sleep-on-exit): WFI wakes on any interrupt, WFE wakes on a wake-up event; CPU clock off, no effect on other clocks or "ADC clock"; no effect on VDD clocks; regulator on | kept | Light sleep, deep sleep, and nearly dead, interactive picture, in simple words |
| 299 | Table, Stop: entry by PDDS and LPDS bits + SLEEPDEEP bit + WFI or WFE; wake by any external interrupt (set in the external interrupt registers); all 1.8 V domain clocks off; HSI and HSE oscillators off; regulator on or in low-power mode (set by PWR_CR) | kept | Light sleep, deep sleep, and nearly dead, interactive picture, in simple words |
| 299 | Table, Standby: entry by PDDS bit + SLEEPDEEP bit + WFI or WFE; wake by WKUP pin rising edge, RTC alarm event, external reset on NRST, IWDG reset; all 1.8 V clocks off; HSI and HSE off; regulator off | kept | Light sleep, deep sleep, and nearly dead, interactive picture, in simple words |
| 299 | This chapter only covers standby; for sleep and stop see the reference manual, chapter 4 (PWR) | kept | Your turn, link to the manual |
| 299 | Heading "(1) Standby mode" introducing a comparison of the three modes | kept | Light sleep, deep sleep, and nearly dead |
| 300 | In sleep mode only the core clock is off: the core stops, but all on-chip peripherals and the CM3 core's peripherals run as usual | kept | Light sleep, deep sleep, and nearly dead |
| 300 | In stop mode all other clocks are off too, so all peripherals stop | kept | Light sleep, deep sleep, and nearly dead |
| 300 | In stop mode part of the 1.8 V supply stays on and keeps the core registers and memory, so after waking and restarting the clocks the program continues where it stopped | kept | Light sleep, deep sleep, and nearly dead |
| 300 | In standby all clocks are off and the 1.8 V domain supply is fully off | kept | Light sleep, deep sleep, and nearly dead |
| 300 | After waking from standby there is no record of the earlier run: the chip can only reset, check the BOOT conditions again and run the program from the start | kept | Light sleep, deep sleep, and nearly dead |
| 300 | How to enter standby: simply follow the steps in the figure | kept | The way into bed |
| 300 | Figure, standby table, Entry: execute WFI or WFE with SLEEPDEEP set in the Cortex-M3 System Control register, PDDS set in PWR_CR, and the WUF bit in PWR_CSR cleared | kept | Light sleep, deep sleep, and nearly dead and The way into bed |
| 300 | Figure, standby table, Exit: WKUP pin rising edge, RTC alarm rising edge, external reset on NRST, IWDG reset | kept | Light sleep, deep sleep, and nearly dead and The way into bed |
| 300 | Figure, standby table, Wake-up delay: the regulator start-up during the reset phase | kept | Light sleep, deep sleep, and nearly dead and The way into bed |
| 300 | The chip leaves standby on: external reset (NRST), IWDG reset, rising edge on WKUP, rising edge of an RTC alarm | kept | Light sleep, deep sleep, and nearly dead, picture |
| 300 | This chapter leaves standby by a rising edge on WKUP (PA0); the reset pin NRST also works | kept | Light sleep, deep sleep, and nearly dead, picture |
| 300 | After waking, all registers are reset except the power control/status register (PWR_CSR); the program restarts as after a reset (boot pins sampled, reset vector fetched) | kept | Good morning, who was that? |
| 300 | PWR_CSR tells that the core has come out of standby | kept | Good morning, who was that? |
| 300 | In standby all I/O pins are high impedance, except: the reset pin, TAMPER (PC13) when set up for tamper or calibration output, and the enabled wake-up pin (WK_UP, PA0) | dropped | Our board has nothing connected that would mind |
| 300 | For reasons of space the registers are not described; see the reference manual, chapter 4. If hard to follow, skip for now, since we use library functions | kept | Your turn, link to the manual |
| 300 | Section 27.2: how to enter and leave standby with the library; needed for writing the program | kept | Lullaby |
| 301 | The power functions are in stm32f10x_pwr.c and stm32f10x_pwr.h | kept | Lullaby |
| 301 | Step 1, enable the power clock, because low-power modes are managed by the PWR system | kept | The way into bed |
| 301 | Code: RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE); | kept | The way into bed |
| 301 | Step 2, make WK_UP the wake-up source: there are several ways to wake, we choose a rising edge on WK_UP (PA0) | kept | The way into bed |
| 301 | Code: PWR_WakeUpPinCmd(ENABLE); | kept | The way into bed |
| 301 | The KEY_UP button is on PA0 and is active high, so it can be used to leave standby | kept | The way into bed |
| 301 | Step 3, enter standby: first set the SLEEPDEEP bit (see "The Definitive Guide to the Cortex-M3", chapter 13, power management) | dropped | All of that happens inside the one library function |
| 301 | Then set PDDS in PWR_CR so that deep sleep means standby | dropped | All of that happens inside the one library function |
| 301 | Finally execute WFI to enter standby and wait for the WK_UP "interrupt" | dropped | All of that happens inside the one library function |
| 301 | One library function does all of it. Code: PWR_EnterSTANDBYMode(); | kept | The way into bed |
| 301 | Usually the wake-up flag is cleared before entering standby, ready for next time. Code: PWR_ClearFlag(PWR_FLAG_WU); | kept | The way into bed |
| 301 | After these steps the chip can enter standby and be woken by KEY_UP or the reset button | kept | The way into bed |
| 301 | Warning (red): in the later RTC experiment, if the RTC alarm interrupt is enabled, do the following before entering standby | dropped | Belongs to another family of chips, see What we changed |
| 301 | Warning step 1: disable the RTC interrupts (ALRAIE, ALRBIE, WUTIE, TAMPIE, TSIE and so on) | dropped | Belongs to another family of chips, see What we changed |
| 301 | Warning step 2: clear the matching interrupt flags | dropped | Belongs to another family of chips, see What we changed |
| 302 | Warning step 3: clear the PWR wake-up flag WUF (by setting CWUF in PWR_CR) | dropped | Belongs to another family of chips, see What we changed |
| 302 | Warning step 4: enable the RTC interrupts again | dropped | Belongs to another family of chips, see What we changed |
| 302 | Warning step 5: enter the low-power mode | dropped | Belongs to another family of chips, see What we changed |
| 302 | Section 27.3, hardware used: DS0 LED, USART1, KEY_UP button | dropped | Nothing new on the board |
| 302 | The circuits were covered before; DS0 shows the system is running, KEY_UP wakes from standby, USART1 prints messages | dropped | Nothing new on the board |
| 302 | Section 27.4, software goal restated: DS0 blinks, standby after 5 seconds, DS0 off, printf messages, wake by KEY_UP | kept | Lullaby |
| 302 | Program outline: (1) set up entering and leaving standby, (2) write main | kept | Lullaby |
| 302 | Open the project "19 standby wake-up experiment" (\4 experiment programs\1 basic experiments) | dropped | Our own files |
| 302 | The APP group has wkup.c (the standby driver); StdPeriph_Driver has stm32f10x_pwr.c | dropped | Our own files |
| 302 | To use power management you must add stm32f10x_pwr.c and the header path | kept | Lullaby |
| 302 | Only the important functions are analysed; see the project for the rest | dropped | We show the whole program |
| 303 | Section 27.4.1: the chip must be configured to enter standby | kept | The way into bed |
| 303 | Code listing: Enter_Standby_Mode() (enable PWR clock, PWR_ClearFlag(PWR_FLAG_WU), PWR_WakeUpPinCmd(ENABLE), PWR_EnterSTANDBYMode()) | kept | The way into bed |
| 303 | Explanation: enable PWR clock, clear the wake-up flag, enable the WK_UP pin as wake-up, enter standby | kept | The way into bed |
| 303 | Section 27.4.2, code listing: main (includes system.h, SysTick.h, led.h, usart.h, wkup.h) | kept | Lullaby |
| 304 | Code listing, rest of main: SysTick_Init(72), priority group 2, LED_Init(), USART1_Init(115200) | kept | Lullaby |
| 304 | Loop: print "time: 5" down to "time: 1", one per second, alternating LED1=0 and LED1=1 with delay_ms(1000) | kept | Lullaby |
| 304 | Then print "entering system standby mode" and call Enter_Standby_Mode() | kept | Lullaby |
| 304 | Explanation: initialise the hardware, then one message and one LED change each second; after the 5 second countdown enter standby and the LED goes out | kept | Lullaby |
| 305 | Section 27.5, result: DS0 keeps blinking, after 5 seconds standby and DS0 off | kept | Lullaby |
| 305 | Pressing KEY_UP or reset wakes it, the system runs again and prints messages | kept | Lullaby |
| 305 | To see the output use the serial terminal in the "5 development tools" folder | moved | 21: Your board says hello |
| 305 | Precondition (red): USB cable from computer to the board's USB-to-serial download port, and the jumpers on P4 of the "USB to TTL & power" block fitted | moved | 21: Your board says hello |
| 305 | Figure, serial terminal (SSCOM) screenshot: "time: 5" to "time: 1", the standby message followed by "time: 5" on the same line, again to the standby message; port CH340, 115200 baud | kept | Lullaby, and why the last line loses its end |
| 305 | Warning (red): after downloading this program, downloading another with the Prechin ARM emulator gives an alarm, because in low-power mode all peripheral clocks are off; reset the system before downloading | kept | Lullaby, broccoli, with the real reason |
| 305 | Homework 1: study the STM32's sleep and stop modes in the Chinese reference manual | kept | Your turn |
