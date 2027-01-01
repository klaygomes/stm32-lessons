# Coverage: chapter 23

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 254 | Chapter 23 is called "Independent watchdog (IWDG) experiment" | kept | Title |
| 254 | The STM32F1 has two built-in watchdogs, the independent watchdog (IWDG) and the window watchdog (WWDG). This chapter covers only the IWDG; the WWDG comes in a later chapter | kept | Feed me, or else |
| 254 | Goal: feed the watchdog with the KEY_UP button, LED DS1 lights on a feed and goes out after a timeout reset, and LED DS0 blinks to show the system is running | kept | Try it out |
| 254 | Reading to refer to: "STM32F10x Reference Manual (Chinese)", chapter 17, independent watchdog. Studying with the video works even better | kept | Feed me, or else, the manual behind the tip for IWDG |
| 254 | Chapter map: 23.1 IWDG introduction, 23.2 configuration steps, 23.3 hardware design, 23.4 software design, 23.5 results | dropped | The sidebar shows the sections |
| 255 | Both watchdog peripherals can detect and resolve faults caused by software errors | kept | Opening and Feed me, or else |
| 255 | Simply put, the IWDG is a 12-bit down-counter. When it counts from some value down to 0 (if the watchdog is active), the system is reset | kept | Opening and Feed me, or else |
| 255 | If the counter value is refreshed before it reaches 0, there is no reset. Refreshing is called "feeding the dog" | kept | Opening and Feed me, or else |
| 255 | The watchdog is powered from the VDD domain and keeps working in Stop and Standby modes | moved | 27: the sleep modes |
| 255 | Figure: IWDG block diagram with six numbered blocks: 1 LSI 40 kHz clock, 2 8-bit prescaler, 3 12-bit down-counter, 4 12-bit reload value, 5 key register IWDG_KR, 6 status register IWDG_SR; also IWDG_PR, IWDG_RLR, the 1.8 V domain, the VDD domain and the IWDG reset output | dropped | The library takes care of the registers, see What we changed |
| 255 | Block 1, clock: the IWDG runs from its own low-speed clock (LSI), so it keeps working even if the main clock fails | kept | Feed me, or else and How long does it wait? |
| 255 | LSI (covered with the clock tree) is generally between 30 and 60 kHz; 40 kHz is usually taken as the IWDG clock | kept | Feed me, or else and How long does it wait? |
| 255 | Warning: LSI is not very accurate, so the IWDG only suits uses that do not need precise timing | kept | Feed me, or else and How long does it wait? |
| 255 | Block 2, prescaler: LSI does not clock the counter directly, it is first divided through the 8-bit prescaler register IWDG_PR | kept | How long does it wait? |
| 255 | Writing IWDG_PR sets the division factor: 4, 8, 16, 32, 64, 128 or 256 | kept | How long does it wait? |
| 255 | Formula: counter clock CK_CNT = 40 / 4*2^PRE, where PRE is the prescaler code 0 to 6 | kept | How long does it wait?, in words and in the diagram |
| 256 | 4*2^PRE gives 4, 8, 16, 32, 64, 128, 256. The counter drops by 1 on each counter clock | kept | How long does it wait?, in words and in the diagram |
| 256 | Block 3, counter: a 12-bit down-counter with maximum 0xFFF. At 0 it produces a reset signal and the system restarts | kept | How long does it wait? |
| 256 | Refreshing the counter before it reaches 0 prevents the reset: this is feeding the dog | kept | How long does it wait? |
| 256 | Block 4, reload register: a 12-bit register holding the value copied into the counter on a refresh. Its size decides the timeout | kept | How long does it wait? |
| 256 | Formula: Tout = (4*2^pre) / 40 * rlr, in ms; pre is the prescaler code 0 to 6, rlr the reload value, 40 the watchdog clock in kHz | kept | How long does it wait? |
| 256 | Example: pre=4, rlr=800 gives 1280 ms. Without a feed within 1280 ms the system restarts and the program begins again | kept | How long does it wait? |
| 256 | Block 5, key register IWDG_KR (also called keyword register): in effect the control register of the IWDG, with three values that have three effects | dropped | The library takes care of the registers, see What we changed |
| 256 | Key 0x5555: IWDG_PR and IWDG_RLR are write protected, and 0x5555 must be written to IWDG_KR before changing them. Writing any other value restores the protection | kept | Five short lines, the lock |
| 256 | Key 0xAAAA: reload the IWDG_RLR value into the counter | kept | Five short lines, feeding |
| 256 | Key 0xCCCC: start the IWDG. This is a software start, and once on the independent watchdog cannot be turned off except by a reset | kept | Five short lines |
| 256 | Block 6, status register IWDG_SR: only bit 0 PVU and bit 1 RVU are used, and only hardware changes them | dropped | The library takes care of the registers, see What we changed |
| 256 | RVU: set by hardware while the reload value is being updated, cleared when done | dropped | The library takes care of the registers, see What we changed |
| 256 | PVU: set by hardware while the prescaler value is being updated, cleared when done | dropped | The library takes care of the registers, see What we changed |
| 256 | The reload and prescaler registers may only be updated while RVU or PVU is 0 | dropped | The library takes care of the registers, see What we changed |
| 257 | The registers are not described further for reasons of space: see chapter 17 of the Chinese reference manual. If it is hard to follow, leave it for now, since we program with the library | dropped | The tip leads to the chapter in the manual |
| 257 | Configuration with the library: the IWDG functions are in stm32f10x_iwdg.c and stm32f10x_iwdg.h | kept | Try it out |
| 257 | Step 1, open register access (write 0x5555 to IWDG_KR), because IWDG_PR and IWDG_RLR are write protected; any other value turns protection back on | kept | Five short lines |
| 257 | Code: IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable); removes the write protection | kept | Five short lines |
| 257 | The function is very simple: its parameter enables or disables write access | kept | Five short lines |
| 257 | Step 2, set the prescaler and reload value | kept | How long does it wait? and Five short lines |
| 257 | Code: void IWDG_SetPrescaler(uint8_t IWDG_Prescaler); sets the prescaler | kept | How long does it wait? and Five short lines |
| 257 | Code: void IWDG_SetReload(uint16_t Reload); sets the reload value | kept | How long does it wait? and Five short lines |
| 257 | With pre and the reload value set you know the feeding time, that is, the timeout. Formula repeated: Tout = (4*2^pre) / 40 * rlr, Tout in ms, pre 0 to 6, rlr the reload register value, 40 the watchdog clock | kept | How long does it wait? and Five short lines |
| 257 | Example repeated: pre=4, rlr=800 gives 1280 ms. Writing 0xAAAA to IWDG_KR once within 1280 ms avoids a reset (writing it several times is also fine) | kept | How long does it wait? and Five short lines |
| 257 | Warning (runs on to page 258): the watchdog clock is not exactly 40 kHz, so do not feed too late or a watchdog reset may happen | kept | How long does it wait?, be generous |
| 258 | Step 3, reload the counter, or feed the dog (write 0xAAAA to IWDG_KR) | kept | Five short lines |
| 258 | Code: IWDG_ReloadCounter(); copies the value in IWDG_RLR into the watchdog counter | kept | Five short lines |
| 258 | Step 4, start the IWDG (write 0xCCCC to IWDG_KR) | kept | Five short lines |
| 258 | Code: IWDG_Enable(); turns on the independent watchdog | kept | Five short lines |
| 258 | Warning: once enabled the IWDG cannot be turned off. To stop it you must restart and not enable it again, otherwise the problem remains. If you do not need it, do not turn it on | kept | Five short lines |
| 258 | After these steps the IWDG is in use: feed it within the set time or the system restarts | kept | Feed me, or else |
| 258 | Hardware: the IWDG is inside the STM32F1, so the circuit is very simple, just the LEDs and the KEY_UP button, whose schematics were shown in earlier chapters | dropped | Nothing new on the board |
| 258 | Roles: DS0 shows the system is running, DS1 signals feeding and restarts, KEY_UP feeds. DS1 lights on a feed; if feeding fails the system restarts and (as printed) DS0 goes out | kept | Try it out |
| 258 | Goal of the program: KEY_UP feeds, DS1 lights and the serial port prints "feed the dog"; past the timeout the system restarts, DS1 goes out and the serial port prints "reset system"; DS0 blinks to show it is running | kept | Try it out |
| 258 | Program outline: (1) initialise the IWDG (enable it, set the timeout), (2) write main. Both enabling and the timeout were explained in the configuration steps | kept | Try it out |
| 259 | Project to open: folder 4 experiment programs, 1 basic experiments, "15-independent watchdog experiment" | dropped | Our own files |
| 259 | iwdg.c is added to the APP group and the library file stm32f10x_iwdg.c to the StdPeriph_Driver group | kept | Try it out |
| 259 | The watchdog library functions are in stm32f10x_iwdg.c and .h, so the .c file must be added and the header path included | kept | Try it out |
| 259 | The IWDG must be configured before use. Code listing: header comment of IWDG_Init: pre is the prescaler code 0 to 6, rlr the reload value (12 bits, up to 0xFFF), t=(4*2^pre*rlr)/40 | kept | Five short lines |
| 259 | Code listing: IWDG_Init(u8 pre, u16 rlr) does write access enable, set prescaler, set reload, reload counter, enable | kept | Five short lines |
| 259 | IWDG_Init explained: open write access, set prescaler and reload value, load the reload value into the counter, then start the watchdog, as in the configuration steps | kept | Five short lines |
| 259 | IWDG_Init takes two parameters so you can easily change the timeout | kept | Five short lines |
| 260 | Code listing: main includes system.h, SysTick.h, led.h, usart.h, key.h and iwdg.h, with a header comment block | kept | Try it out, with the real reason for the reset |
| 260 | Code listing: u8 i=0; SysTick_Init(72), NVIC priority group 2, LED_Init(), USART1_Init(115200), KEY_Init() | kept | Try it out, with the real reason for the reset |
| 260 | Code listing: IWDG_Init(4,800), commented "no reset as long as you feed within 1280 ms" | kept | Try it out, with the real reason for the reset |
| 260 | Code listing: LED2=1 (off), then printf "reset system" | kept | Try it out, with the real reason for the reset |
| 260 | Code listing: in while(1), if KEY_Scan(0)==KEY_UP_PRESS then IWDG_FeedDog(), LED2=0, printf "feed the dog" | kept | Try it out, with the real reason for the reset |
| 260 | Code listing (runs on to page 261): i increases; when i%20==0 LED1 toggles; delay_ms(10) | kept | Try it out, with the real reason for the reset |
| 261 | Main explained: initialise SysTick, interrupt grouping, LEDs and so on, then the IWDG with prescaler 4 and reload 800, a 1280 ms timeout | kept | Try it out, with the real reason for the reset |
| 261 | Main explained: then DS1 is turned off and a message printed; the loop blinks DS0 at 200 ms intervals and keeps checking KEY_UP | kept | Try it out, with the real reason for the reset |
| 261 | Main explained: a press feeds the dog, lights DS1 and prints "feed the dog". With no press within 1280 ms the system resets, DS1 goes out and "reset system" is printed | kept | Try it out, with the real reason for the reset |
| 261 | IWDG_FeedDog() is our own wrapper function, containing just IWDG_ReloadCounter() | kept | Five short lines |
| 261 | Result: after compiling and downloading, DS0 keeps blinking, showing the program runs | kept | Try it out, with the measured time |
| 261 | Result: pressing KEY_UP lights DS1 and prints "feed the dog"; if no press within 1000 ms (as printed), DS1 goes out and "reset system" is printed | kept | Try it out, with the measured time |
| 261 | To see the output, open the serial debugging assistant supplied in folder 5 development tools, 4 common helper software, serial assistant (DingDing) | kept | Try it out |
| 261 | Required first: wire correctly, USB cable from the PC to the USB download port of the "USB to serial" module, with the P4 jumper fitted on the "USB to TTL and power" module | kept | Try it out |
| 262 | Figure: SSCOM V5.13.1 showing "reset system" twice then "feed the dog" lines, COM3 CH340, baud rate 115200 highlighted | kept | Try it out |
| 262 | Homework 1: change the watchdog timeout and see the result. Hint: it is a 12-bit down-counter, so the largest load value cannot exceed 4096 | kept | Your turn and Can you spot the bug?, with the right limit |
