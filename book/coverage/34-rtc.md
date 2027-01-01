# Coverage: chapter 34

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 384 | Chapter 34 is called "RTC real time clock experiment" | kept | The title, the introduction and Tell it the time |
| 384 | The RTC is used to build a simple electronic clock | kept | The title, the introduction and Tell it the time |
| 384 | Goal: print date and time over the serial port; DS0 blinks to show the system runs | kept | The title, the introduction and Tell it the time |
| 384 | Reading: STM32F10x Reference Manual (Chinese), RTC chapter (numbered 16 there), especially the registers | kept | Linked from the tip of RTC |
| 384 | Chapter map: 34.1 introduction, 34.2 configuration steps, 34.3 hardware design, 34.4 software design, 34.5 results | dropped | Our page has its own contents list |
| 385 | The RTC is an independent timer with continuously running counters that can give clock and calendar; writing the counter sets the time and date | kept | It only knows how to count |
| 385 | The RTC and its clock setup live in the backup domain and keep running in run, low power or reset states while that domain is powered | kept | The backup domain has its own battery |
| 385 | A coin cell usually supplies the backup domain; the RTC stops only when both main power and the cell are gone | kept | The backup domain has its own battery |
| 385 | If VDD and VBAT are both lost, all backup domain data is lost | kept | The backup domain has its own battery |
| 385 | Besides the RTC, the backup domain has 42 16 bit registers that survive VDD loss, system reset and power reset | kept | The backup domain has its own battery |
| 385 | BKP is used for calibration values or important data, like an EEPROM that needs a battery | kept | The backup domain has its own battery |
| 385 | The RTC counter is 32 bit and only counts up | kept | It only knows how to count |
| 385 | Three clock sources: HSE/128, LSI, LSE | kept | The backup domain has its own battery |
| 385 | HSE/128 and LSI are affected when VDD is lost, so the LSE is normally used | kept | The backup domain has its own battery |
| 385 | LSE is usually 32.768 kHz because 32768 = 2^15 is easy to divide | kept | The backup domain has its own battery |
| 385 | With VDD present (standby) an alarm can be set to wake the chip from standby | kept | Your turn |
| 385 | The features follow from the internal structure; see the block diagram and the reference manual | dropped | We explain what it does, not the drawing of its inside |
| 386 | Figure: RTC block diagram: PCLK1 and APB1 interface; RTCCLK into prescaler (RTC_PRL, RTC_DIV), 32 bit RTC_CNT, comparator with RTC_ALR; flags and enables in RTC_CR (second, overflow, alarm); NVIC; WKUP pin and alarm leaving standby; powered and unpowered parts marked | dropped | We explain what it does, not the drawing of its inside |
| 386 | The grey part is the backup domain, running from VBAT: only the prescaler, counter and alarm | kept | The backup domain has its own battery |
| 386 | With VDD present the RTC can raise RTC_Second, RTC_Overflow and RTC_Alarm | kept | Start the clock, the second only; the alarm is in Your turn |
| 386 | Claim: the overflow event cannot be set up as an interrupt | dropped | Wrong in the original (see errata), and it never happens before 2106 |
| 386 | A chip in standby can be woken by the alarm event or the WKUP event (an EXTI feature, not RTC) | dropped | The alarm part is in Your turn; KEY_UP waking the chip is in 27 |
| 386 | The alarm event fires when RTC_CNT equals RTC_ALR | kept | Your turn |
| 386 | All backup domain and RTC registers are 16 bit | dropped | The library takes care of the registers |
| 386 | The 32 bit counter is RTC_CNTH and RTC_CNTL | dropped | The library takes care of the registers |
| 386 | Usually the 32768 Hz RTCCLK is divided by 32768, TR_CLK = 1 Hz, so the counter adds 1 each second | kept | The backup domain has its own battery and Start the clock |
| 386 | The RTC core is independent of the APB1 interface, so register access follows rules | kept | Start the clock |
| 386 | After reset, access to the backup registers and RTC is disabled to prevent accidental writes (pages 386 to 387) | kept | Start the clock |
| 387 | Enable access: (1) set PWREN and BKPEN in RCC_APB1ENR, (2) set DBP in PWR_CR | kept | Start the clock |
| 387 | On the first access through APB1, wait for the RTC registers to synchronise; no new wait is needed while the interface stays enabled | kept | Start the clock |
| 387 | A register write starts 3 RTCCLK cycles after the command; since RTCCLK is slow, check RTOFF after every operation; 1 means the write is finished | kept | Start the clock |
| 387 | RTC registers are not covered for lack of space; see the reference manual chapter, skip if unclear since the library is used | kept | Linked from the tip of RTC |
| 387 | Configuration steps with the library; files stm32f10x_rtc.c and stm32f10x_rtc.h | kept | Tell it the time |
| 387 | Step 1: enable the PWR and BKP clocks and backup write access | kept | Start the clock |
| 387 | Code: RCC_APB1PeriphClockCmd for PWR and BKP, then PWR_BackupAccessCmd(ENABLE) | kept | Start the clock |
| 388 | Step 2: reset the backup domain (not every time, since it erases data) and start the LSE | kept | Start the clock |
| 388 | Wait for LSERDY in RCC_BDCR before going on | kept | Start the clock |
| 388 | Code: BKP_DeInit(); RCC_LSEConfig(RCC_LSE_ON); | kept | Start the clock |
| 388 | Step 3: select the LSE as RTC clock and enable it: RCC_RTCCLKConfig, RCC_RTCCLKCmd | kept | Start the clock |
| 388 | Step 4: set the prescaler (RTC_PRLH, RTC_PRLL), wait for the write and for synchronisation, set the second interrupt, set CNF, set the time (RTC_CNTH, RTC_CNTL) | kept | Start the clock |
| 388 | RTC_EnterConfigMode() opens configuration (CNF) | dropped | The library does this inside its own functions |
| 388 | RTC_ExitConfigMode() must follow; it applies the changes | dropped | The library does this inside its own functions |
| 388 | RTC_SetPrescaler(uint32_t) takes the division value | kept | Start the clock |
| 388 | RTC_ITConfig(RTC_IT, state) enables an RTC interrupt; the types are in the header | kept | Start the clock |
| 389 | Code: RTC_ITConfig(RTC_IT_SEC, ENABLE) | kept | Start the clock |
| 389 | Setting the time means setting the counter; time and count must be converted: RTC_SetCounter(uint32_t) | kept | From seconds to a date and Start the clock |
| 389 | Step 5: apply and leave configuration mode with RTC_ExitConfigMode(), set the interrupt priority | kept | Start the clock |
| 389 | Write 0xA0A0 to BKP_DR1 to mark the clock as set; at next start read it to decide whether to configure | kept | Start the clock |
| 389 | BKP_WriteBackupRegister(BKP_DR, Data); the register names are said to be in the rtc header | kept | Start the clock |
| 389 | Code: BKP_WriteBackupRegister(BKP_DR1, 0XA0A0); | kept | Start the clock |
| 389 | BKP_ReadBackupRegister(BKP_DR) reads a backup register | kept | Start the clock |
| 389 | Set the RTC interrupt priority with NVIC_Init, as in earlier chapters | kept | Start the clock |
| 389 | Step 6: write the handler; its name is in the startup file: RTC_IRQHandler | kept | Start the clock |
| 390 | RTC has several interrupt types, so the handler reads the status to see which; RTC_GetFlagStatus(RTC_FLAG) | kept | Start the clock |
| 390 | Figure: header screenshot of RTC_IT_OW (0x0004), RTC_IT_ALR (0x0002), RTC_IT_SEC (0x0001) and their check macros | dropped | We only use the second |
| 390 | The second interrupt "flag" is RTC_IT_SEC: read the time in that interrupt and clear the flag before leaving | kept | Start the clock |
| 390 | Code: RTC_ClearITPendingBit(RTC_IT_SEC); | kept | Start the clock |
| 390 | Hardware used: DS0, buzzer, serial port 1, RTC | dropped | Listed, but never used in the original |
| 390 | LED, buzzer and serial circuits were covered earlier; the RTC is inside the chip and needs only software | kept | Tell it the time |
| 390 | DS0 shows the system state; serial port 1 prints the date and time | kept | Tell it the time |
| 390 | Warning: the RTC must not lose power or the time is lost; keep the coin cell on the board charged so time runs while unpowered | kept | The backup domain has its own battery and Romanesco |
| 390 | Software goal: set an initial date and time, print from the second interrupt, DS0 blinks (pages 390 to 391) | kept | Tell it the time, in our own order |
| 391 | Program outline: (1) init RTC and set the time, (2) enable the second interrupt and write the handler, (3) update and print in the interrupt, (4) main | kept | Tell it the time, in our own order |
| 391 | Open project "4 experiment programs / 1 basic experiments / 26 RTC"; APP gains rtc.c, StdPeriph_Driver gains stm32f10x_rtc.c, stm32f10x_pwr.c and stm32f10x_bkp.c | dropped | We use our own projects |
| 391 | Using the RTC requires those three library files and their header path; only important functions are analysed | kept | Tell it the time |
| 391 | Code listing: RTC_NVIC_Config: RTC_IRQn, preemption 0, sub priority 0, enabled | kept | Start the clock |
| 391 | Code listing: RTC_Init, pages 391 to 392; returns 0 for success, 1 if the LSE fails | kept | Start the clock |
| 392 | Code: enable PWR and BKP clocks and backup access; test BKP_DR1 against 0xA0A0 | kept | Start the clock |
| 392 | Code, first time: BKP_DeInit, LSE on, wait for LSERDY with up to 250 steps of 10 ms, return 1 on timeout | kept | Start the clock |
| 392 | Code: select LSE, enable the RTC clock, wait for last task and synchro, enable the second interrupt, wait | kept | Start the clock |
| 392 | Code: enter configuration mode, prescaler 32767, wait, RTC_Set(2019,11,1,17,34,55), exit, write the 0xA0A0 mark | kept | Start the clock |
| 392 | Code, otherwise: wait for synchro, enable the second interrupt, wait | kept | Start the clock |
| 392 | Code: set up the NVIC, call RTC_Get, return 0 | kept | Start the clock |
| 392 | Explanation: enable clocks and write access; setup and initial time are needed only once; RTC_Set wraps RTC_SetCounter to make setting easy (pages 392 to 393) | kept | Start the clock |
| 393 | Default initial value: 1 November 2019, 17:34:55 | kept | Tell it the time, typed in instead |
| 393 | The mark written to backup register "address 0" prevents setting the time again after reset or power loss (the text names RTC_WriteBackupRegister and RTC_ReadBackupRegister) | kept | Start the clock |
| 393 | Given prototypes RTC_WriteBackupRegister and RTC_ReadBackupRegister with uint32_t and RTC_BKP_DR1 to RTC_BKP_DR42 | dropped | These functions do not exist in this library |
| 393 | RTC_Init returns 1 on failure, otherwise success | kept | Start the clock |
| 393 | Code listing: Is_Leap_Year, with a comment table of month lengths, pages 393 to 394 | kept | From seconds to a date |
| 394 | Code: month correction table for the weekday and month length table of a common year | kept | From seconds to a date |
| 394 | Code listing: RTC_Set(year, month, day, hour, minute, second), pages 394 to 395: seconds since 1 January 1970; legal years 1970 to 2099; returns 1 on failure | kept | From seconds to a date |
| 394 | Code: reject years outside the range; add whole years, whole months (extra day after a leap February), days, hours, minutes and seconds | kept | From seconds to a date |
| 395 | Code: enable clocks and backup access, RTC_SetCounter, wait for the write | kept | Start the clock |
| 395 | Explanation: time becomes a count from 1970-01-01 00:00:00; the 32 bit counter holds 136 years, up to 2106 | kept | It only knows how to count |
| 395 | rtc.c also has RTC_Alarm_Set, said to be identical to the set time function apart from the name | kept | Your turn |
| 395 | Code listing: RTC_Get, pages 395 to 396 | kept | From seconds to a date |
| 395 | Code: day count = counter / 86400; recompute the date only when it changes; subtract years from 1970 | kept | From seconds to a date |
| 396 | Code: subtract months, then store month and day | kept | From seconds to a date |
| 396 | Code: remainder gives hour, minute, second; weekday from RTC_Get_Week | kept | From seconds to a date |
| 396 | Code listing: RTC_Get_Week, pages 396 to 397: weekday from a date, valid 1901 to 2099 | kept | From seconds to a date |
| 397 | Explanation: the seconds in CNTH and CNTL become calendar fields; the RTC only counts seconds, so software computes the date and keeps it in a "calendar" structure declared in rtc.h | kept | From seconds to a date |
| 397 | The second interrupt was enabled, so the handler updates and prints the time | kept | Start the clock and Tell it the time |
| 397 | Code listing: RTC_IRQHandler: on the second interrupt call RTC_Get and print "RTC Time:y-m-d h:m:s" | kept | Start the clock and Tell it the time |
| 397 | Code: on the alarm interrupt clear it, update and print "Alarm Time:..." | kept | Your turn |
| 397 | Code: clear the second and overflow pending bits, wait for the last task | kept | Start the clock |
| 398 | Explanation: check the interrupt type, read the time and print | kept | Start the clock |
| 398 | Code listing: main program: SysTick (72), priority group 2, LED, USART1 115200, RTC_Init; loop toggles LED1 every 20 passes of 10 ms | kept | Tell it the time |
| 399 | Explanation: the initial value is written only the first time, and not again while the backup domain has power; each second the interrupt reads and prints; DS0 blinks at 200 ms intervals | kept | Tell it the time |
| 399 | Result: DS0 blinks; date and time are printed once a second | kept | Tell it the time |
| 399 | Tip: the serial terminal is in "5 development tools / 4 common software / serial debug assistant" | moved | 21: Your board says hello |
| 399 | Warning: USB cable to the USB download port of the USB to serial module, with the P4 jumper caps fitted | moved | 21: Your board says hello |
| 399 | Figure: serial terminal screenshot at 115200 showing 2019-11-1 17:34:56 to 17:34:59 | kept | Tell it the time, with our own output |
| 399 | Tip: to set a new initial time, change "!" to "=" in the backup mark test of RTC_Init (quoted as a HAL call, HAL_RTCEx_BKUPRead with RTC_BKP_DR0), then change it back or each reset sets the time again | dropped | You can type the time, so no change in the program is needed |
| 400 | Homework: add buttons to adjust time and set the alarm; hint: button code changes variables passed to the time and alarm setting functions | kept | Your turn |
