# Coverage: chapter 14

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 154 | Chapter 14 is called "SysTick system timer" | kept | Title and opening |
| 154 | Recap: the delays used in earlier chapters come from the CPU waiting in a loop, and they are not precise | kept | Title and opening |
| 154 | Purpose: introduce the SysTick system timer inside the STM32F1 and show, with a simple running-light LED program, how to configure it for precise delays | kept | Title and opening |
| 154 | Reading to refer to: "The Definitive Guide to the Cortex-M3 (Chinese)", chapter 13 (other Cortex-M3 features), or the library file core_cm3.h | dropped | Another book and a video; the chapter says what is needed |
| 154 | Tip: studying together with the video course works better | dropped | Another book and a video; the chapter says what is needed |
| 154 | Chapter map: 14.1 introduction to SysTick, 14.2 SysTick operation, 14.3 software design, 14.4 what you see | dropped | The sidebar shows the sections |
| 155 | SysTick, also called the SysTick tick timer, is a peripheral of the Cortex-M3 core, embedded in the NVIC | kept | A countdown timer in the processor; where exactly it sits in the processor is left out |
| 155 | It is a 24-bit timer that counts down | kept | A countdown timer in the processor and Four registers, and you can ignore one |
| 155 | One count takes 1/SYSTICK, where SYSTICK is the system timer's clock | kept | A countdown timer in the processor and Four registers, and you can ignore one |
| 155 | That clock can be taken directly from the system clock, or from the system clock divided by 8 | kept | Four registers, and you can ignore one, and why we take the other clock |
| 155 | These programs use the divided clock: one count takes 1/(72/8) us, so it counts 9 times in 1 us | kept | Four registers, and you can ignore one, with the reason why we take the other clock |
| 155 | When the count reaches 0, the start value is reloaded from the LOAD register automatically and it counts down again, over and over | kept | A countdown timer in the processor |
| 155 | If the SysTick interrupt is enabled, reaching 0 produces an interrupt signal | kept | Four registers, and you can ignore one, TICKINT |
| 155 | So knowing the number of counts gives the delay time accurately | kept | A countdown timer in the processor |
| 155 | SysTick is usually used in operating systems, to give them their clock tick | kept | A countdown timer in the processor |
| 155 | The STM32F1 library provides no SysTick configuration function, so to use SysTick you need to know what its registers do | dropped | Not true, see errata |
| 155 | SysTick is simple: only 4 registers, CTRL, LOAD, VAL and CALIB | kept | Four registers, and you can ignore one |
| 155 | Reading: the registers are described in detail in the Definitive Guide, appendix D (NVIC register summary), or in core_cm3.h | dropped | Another book; the tables say what is needed |
| 155 | CTRL is the SysTick control and status register | kept | Four registers, and you can ignore one |
| 155 | Figure (table), CTRL bit 16 COUNTFLAG, read only, reset 0: 1 if SysTick has counted to 0 since this register was last read; reading it clears it automatically | kept | Four registers, and you can ignore one |
| 155 | Figure (table), CTRL bit 2 CLKSOURCE, read/write, reset 0: 0 = external clock source (STCLK), 1 = core clock (FCLK) | kept | Four registers, and you can ignore one |
| 155 | Figure (table), CTRL bit 1 TICKINT, read/write, reset 0: 1 = raise a SysTick exception request when the count reaches 0, 0 = do nothing | kept | Four registers, and you can ignore one |
| 155 | Figure (table), CTRL bit 0 ENABLE, read/write, reset 0: enable bit of the SysTick timer | kept | Four registers, and you can ignore one |
| 155-156 | Note: the CLKSOURCE bit (spelled CLKSOUTCE) picks SysTick's clock. 1 = the system clock directly, 72 MHz; 0 = the system clock divided by 8, 72/8 = 9 MHz | kept | Four registers, and you can ignore one |
| 156 | LOAD is the SysTick reload value register | kept | Four registers, and you can ignore one |
| 156 | Figure (table), LOAD bits 23:0 RELOAD, read/write, reset 0: the value reloaded when the count reaches zero | kept | Four registers, and you can ignore one |
| 156 | Because SysTick is a 24-bit down counter, only the low 24 bits (bit0 to bit23) of LOAD are used. Its value is 0 after a system reset | kept | Four registers, and you can ignore one |
| 156 | VAL is the SysTick current value register | kept | Four registers, and you can ignore one |
| 156 | Figure (table), VAL bits 23:0 CURRENT, read/write-to-clear, reset 0: reading gives the current count; writing clears it, and also clears COUNTFLAG in the control and status register | kept | Four registers, and you can ignore one |
| 156 | Likewise only bit0 to bit24 are valid (sic), and the value is 0 at reset | kept | Four registers, and you can ignore one |
| 156 | CALIB is the SysTick calibration value register | kept | Four registers, and you can ignore one |
| 156 | Figure (table), CALIB bit 31 NOREF, read only, reset "-": 1 = no external reference clock (STCLK not available), 0 = external reference clock available | dropped | The register is not used |
| 156 | Figure (table), CALIB bit 30 SKEW, read only, reset "-": 1 = the calibration value is not exactly 10 ms, 0 = it is exactly 10 ms | dropped | The register is not used |
| 156 | Figure (table), CALIB bits 23:0 TENMS, read/write, reset 0: number of counts in 10 ms. The chip designer should supply it through input signals of the Cortex-M3; reading zero means calibration cannot be used | dropped | The register is not used |
| 156 | CALIB is not needed for the timing experiment and can be skipped | kept | Four registers, and you can ignore one |
| 156 | Using SysTick takes 4 steps | kept | Two functions for every project, told in one paragraph |
| 156 | Step 1: set SysTick's clock source | kept | Two functions for every project, told in one paragraph |
| 156 | Step 2: set SysTick's reload start value (and enable the interrupt if you want to use it) | kept | Two functions for every project, told in one paragraph |
| 156 | Step 3: clear SysTick's current counter value | kept | Two functions for every project, told in one paragraph |
| 156 | Step 4: turn SysTick on | kept | Two functions for every project, told in one paragraph |
| 157 | From this chapter on, the software section no longer explains copying the project, creating files and adding header paths; the example project is opened and explained directly | dropped | We still say which files change |
| 157 | SysTick delay functions are useful in any STM32F1 program, so their driver files are put in the Public folder | kept | Two functions for every project |
| 157 | Open the project "\4--实验程序\1--基础实验\7-SysTick 系统定时器实验" (experiment programs, basic experiments, 7 SysTick system timer experiment; path printed in red) | dropped | Our own files instead of the disc |
| 157 | The project's Public group has a new source file, SysTick.c. Its functions follow the operation steps and give a us delay and an ms delay; only the key code is explained | dropped | Our own files instead of the disc |
| 157 | Code listing, SysTick_Init(u8 SYSCLK): calls SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8), then fac_us=SYSCLK/8 and fac_ms=(u16)fac_us*1000 | dropped | Our functions look the speed up, see What we changed |
| 157 | Code comments: initialise the delay functions; SysTick's clock is fixed at 1/8 of the AHB clock; SYSCLK is the system clock frequency | dropped | Our functions look the speed up, see What we changed |
| 157 | The parameter SYSCLK is the system clock size. The default setup uses 72 MHz, so pass 72 | dropped | Our functions look the speed up, see What we changed |
| 157 | SysTick_Init calls the library function SysTick_CLKSourceConfig to choose SysTick's clock. We use the system clock divided by 8, so the argument is SysTick_CLKSource_HCLK_Div8 | dropped | We set the bit ourselves; one register is all there is |
| 157 | To clock SysTick with the system clock itself, the argument is SysTick_CLKSource_HCLK | dropped | We set the bit ourselves; one register is all there is |
| 157 | This function is in the library file misc.c; how to look it up was explained earlier | dropped | We set the bit ourselves; one register is all there is |
| 157 | The following statement(s) work out how many counts SysTick makes in 1 us and in 1 ms | kept | Two functions for every project, SystemCoreClock / 1000000 |
| 158 | Code listing, delay_us(u32 nus): LOAD=nus*fac_us; VAL=0; set ENABLE in CTRL; loop reading CTRL into temp while (temp&0x01) && !(temp&(1<<16)); clear ENABLE; VAL=0 | kept | Two functions for every project |
| 158 | Code header comment: function delay_us, a us delay; input nus, the number of us; output none | kept | Two functions for every project |
| 158 | Code header comment, warning: nus must not be larger than 798915 us (maximum is 2^24/fac_us at fac_us=21) | kept | Two functions for every project, with the right limit |
| 158 | Code line comments: load the time; clear the counter; start counting down; wait for the time to arrive; turn the counter off; clear the counter | kept | Two functions for every project |
| 158 | delay_us step 1: load into LOAD the count for the wanted number of us; fac_us is the count needed for 1 us | kept | Two functions for every project |
| 158 | Step 2: clear the current value register VAL | kept | Two functions for every project |
| 158 | Step 3: turn SysTick on; it starts counting down | kept | Two functions for every project |
| 158 | Step 4: CTRL bit 16 is the flag for SysTick having counted down to 0; it becomes 1 then. Reading it tells whether the delay is done, which ends the while loop | kept | Two functions for every project |
| 158 | Step 5: turn SysTick off | kept | Two functions for every project |
| 158 | Step 6: clear the current value register VAL | dropped | Our function clears VAL at the start, which is enough |
| 159 | Code listing, delay_ms(u16 nms): LOAD=(u32)nms*fac_ms; VAL=0; set ENABLE; the same wait loop; clear ENABLE; VAL=0 | kept | Two functions for every project |
| 159 | Code header comment: function delay_ms, an ms delay; input nms, the number of ms; output none | kept | Two functions for every project |
| 159 | Code header comment, warning: SysTick->LOAD is a 24-bit register, so nms must not be larger than 0xffffff*8*1000/SYSCLK; at 72 MHz, nms<=1864 ms | kept | Two functions for every project, our version has no such limit |
| 159 | Code line comments: load the time (LOAD is 24 bit); clear the counter; start counting down; wait for the time to arrive; turn the counter off; clear the counter | kept | Two functions for every project, our version has no such limit |
| 159 | delay_ms works basically like delay_us, only in milliseconds | kept | Two functions for every project |
| 159 | Warning: SysTick is 24 bits, maximum count 0xffffff, so nms<=0xffffff*8*1000/SYSCLK; with a 72 MHz system clock the longest delay is 1864 ms | kept | Two functions for every project |
| 159 | For a delay longer than 1.864 s, call delay_ms several times | dropped | Our delay_ms does this by itself |
| 159 | main.c first includes the headers the project needs (open the project to see them); the main function is looked at here | kept | Try it out |
| 159-160 | Code listing, main: includes system.h, SysTick.h, led.h; SysTick_Init(72); LED_Init(); forever: LED1=0, LED2=1, delay_ms(500), LED1=1, LED2=0, delay_ms(500) | kept | Try it out |
| 160 | Code comments: precise 500 ms delay (on both delay_ms calls) | kept | Try it out, with measured waits |
| 160 | main first initialises SysTick, choosing the system clock as SysTick's clock (sic) | dropped | Not true, see errata |
| 160 | Then it initialises the LEDs, covered earlier; you can look inside that function | kept | Try it out |
| 160 | Finally the while loop does bit operations on the LED pins and calls delay_ms; the delay is now very precise | kept | Try it out |
| 160 | What you see: compile and download to the board, and the two lamps of the LED module make a running-light effect | kept | Try it out |
| 160 | Homework 1: write the running-light LED program, change the delay time given to delay_ms, and watch the effect | kept | Your turn |
| 160 | Homework 1 warning: keep the delay argument within its maximum range, otherwise the delay is not accurate | kept | Can you spot the bug? |
