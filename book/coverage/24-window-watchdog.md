# Coverage: chapter 24

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 263 | Chapter 24 is called "Window watchdog (WWDG) experiment" | kept | Title and opening |
| 263 | Recap: the last chapter covered the independent watchdog (IWDG), this one covers the window watchdog | kept | Title and opening |
| 263 | Goal: feed the window watchdog from its interrupt, and use LEDs D1 and D2 to show what the program is doing | kept | A program with a rhythm, fed in the main loop, see What we changed |
| 263 | Reading to refer to: STM32F10x Reference Manual (Chinese), chapter 18, window watchdog | kept | The tip for WWDG links to the manual |
| 263 | Chapter map: 24.1 introduction, 24.2 configuration steps, 24.3 hardware, 24.4 software, 24.5 result | dropped | The sidebar shows the sections |
| 264 | Recap of IWDG: a 12-bit down counter; if it is not fed before it reaches 0, the MCU is reset | moved | 23: How long does it wait? |
| 264 | WWDG is similar: a 7-bit down counter that counts down all the time | kept | A counter with a window |
| 264 | If it has not been fed when it reaches the fixed value 0x40, the MCU is reset. This value is the lower limit of the window and cannot be changed | kept | A counter with a window |
| 264 | The difference from IWDG: feeding before the counter has come down to a certain value also causes a reset. That value is the upper limit of the window, chosen by the user | kept | A counter with a window |
| 264 | The counter may only be refreshed (fed) between the upper and lower limits, which is why it is called a window watchdog | kept | A counter with a window |
| 264 | Figure (timing diagram): counter T[6:0] jumps up on a refresh and falls steadily; levels W[6:0] and 0x3F; refresh not allowed above W, allowed between W and 0x3F; T6 goes low at 0x3F and a reset pulse follows | kept | A counter with a window, interactive picture |
| 264 | T[6:0] is the low 7 bits of the control register WWDG_CR and is the counter value | dropped | The library takes care of the registers |
| 264 | W[6:0] is the low 7 bits of the configuration register WWDG_CFR and is the upper window; the lower window is fixed at 0x40 | dropped | The library takes care of the registers |
| 264 | Refreshing while the counter is outside the upper window or below the lower window causes a reset | kept | A counter with a window |
| 264 | The user chooses W to suit the application, but it must be greater than 0x40 or there is no window | kept | A counter with a window |
| 264 | Use: WWDG detects software faults where outside interference or unforeseen logic conditions make the program leave its normal sequence | kept | Opening |
| 265 | Figure (block diagram) with five numbered parts: 1 PCLK1 from RCC, 2 WDG prescaler (WDGTB), 3 control register WWDG_CR (WDGA, T6..T0, down counter), 4 configuration register WWDG_CFR (W6..W0), 5 RESET; comparator T[6:0] > W[6:0] together with a write to WWDG_CR, and T6, gated by WDGA, drive reset | dropped | The library takes care of the registers |
| 265 | Part 1, clock: WWDG runs from PCLK1 (on the APB1 bus), switched on through RCC; APB1 is at most 36 MHz | kept | A counter with a window |
| 265 | Part 2, prescaler: PCLK1 does not clock the counter directly; bits 8:7 WDGTB[1:0] of WWDG_CFR choose the divider, values 0 to 3 | kept | A counter with a window |
| 265 | Counter clock = PCLK1 / 4096 / 2^WDGTB. The fixed 4096 is given by the reference manual formula, "there is no why" | kept | A counter with a window |
| 265 | 2^WDGTB is 1, 2, 4 or 8, matching the library's prescaler parameters; the counter drops by 1 on each counter clock | kept | A counter with a window |
| 265 | Part 3, counter: 7-bit down counter, maximum 0x7F, held in bits 6:0 of WWDG_CR | kept | A counter with a window |
| 265 | Reset happens when bit T6 becomes 0, that is when the counter goes from 0x40 to 0x3F | kept | A counter with a window |
| 265 | So the counter value can only be between 0x40 and 0x7F, and what really counts is T[5:0] | kept | A counter with a window |
| 265 | At 0x40 there is no reset yet: if the early wakeup interrupt is enabled (bit 9 EWI of WWDG_CFR set to 1) it fires, a last warning to feed the dog or be reset | kept | Last words |
| 266 | The usual way to feed is to write the counter value to WWDG_CR again inside the early wakeup interrupt | kept | Last words, with the reason not to feed there |
| 266 | Warning: once in the interrupt, WWDG_CR must be rewritten within one counter period (113 us at PCLK1 36 MHz and WDGTB 0), or the watchdog resets | kept | Last words, with the reason not to feed there |
| 266 | Without the early wakeup interrupt you must be able to work out the timeout | kept | A counter with a window |
| 266 | Formula: Twwdg = 4096 x 2^WDGTB x (T[5:0] + 1) / PCLK1 | kept | A counter with a window and Your turn, in words |
| 266 | Meaning of the symbols: Twwdg timeout in ms, PCLK1 the APB1 clock (max 36 MHz), WDGTB the prescaler setting, T[5:0] the low 6 bits of the counter | kept | A counter with a window and Your turn, in words |
| 266 | Table of minimum and maximum timeout, said to assume PCLK1 = 54 MHz: WDGTB 0: 113 us to 7.28 ms; 1: 227 us to 14.56 ms; 2: 455 us to 29.12 ms; 3: 910 us to 58.25 ms | kept | A counter with a window and Your turn, in words |
| 266 | Part 4, configuration register: lower limit fixed at 0x40, upper limit set by W[6:0] | kept | A counter with a window |
| 266 | W must be greater than 0x40 (at or below it the window is meaningless) and cannot exceed 0x7F | kept | A counter with a window |
| 266 | Choosing W: it depends on how long the watched code takes. If section A takes Ta, feed right after it; not being fed inside the window means something is wrong | kept | A program with a rhythm, with the rule the right way round |
| 266 | Sizing rule: with the counter loaded with TR = 0x7F, window WW and one count lasting T, (TR - WW) x T should be slightly larger than Ta, from which WW follows | kept | A program with a rhythm, with the rule the right way round |
| 266 | Part 5, system reset signal (heading) | kept | A counter with a window, corrected: only feeding too early bites |
| 267 | A reset is produced when the counter is above the upper window or below the lower one, with WDGA set (watchdog enabled) | kept | A counter with a window, corrected: only feeding too early bites |
| 267 | Registers are not covered for lack of space; see the reference manual's WWDG chapter, or skip it for now since the library is used | dropped | The tip leads to the chapter in the manual |
| 267 | Configuration steps use the library; the functions are in stm32f10x_wwdg.c and stm32f10x_wwdg.h | kept | A program with a rhythm, the Makefile |
| 267 | Step 1: enable the WWDG clock. Unlike IWDG, which has its own LSI clock, WWDG uses APB1: RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG,ENABLE) | kept | Setting it up |
| 267 | Step 2: set the window value with WWDG_SetWindowValue(uint8_t); maximum 0x7F, not below 0x40 | kept | Setting it up |
| 267 | Step 2: set the prescaler with WWDG_SetPrescaler(uint32_t): WWDG_Prescaler_1, _2, _4 or _8 | kept | Setting it up |
| 267 | Step 3: feeding is normally done in the early wakeup interrupt, so enable it and set up its NVIC channel and priority group (NVIC_Init, seen in earlier chapters) | kept | Setting it up and Last words |
| 267 | Step 3 code: WWDG_EnableIT() | kept | Setting it up and Last words |
| 267 | Step 4 (heading): set the counter's starting value and enable WWDG | kept | Setting it up |
| 268 | WWDG_Enable(uint8_t Counter) sets the starting value and enables; the counter must not exceed 0x7F | kept | Setting it up |
| 268 | WWDG_SetCounter(uint8_t Counter) sets the counter on its own | kept | Setting it up |
| 268 | Step 5: write the interrupt handler that feeds the dog; its name, WWDG_IRQHandler, is already in the startup file | kept | Last words, with the reason not to feed there |
| 268 | In the handler call WWDG_SetCounter() and "pass it a window value" | kept | Last words, with the reason not to feed there |
| 268 | Warning: feed quickly in the interrupt, or the counter reaches 0x3F and resets | kept | Last words, with the reason not to feed there |
| 268 | Then clear the interrupt flag EWIF with WWDG_ClearFlag() | kept | Setting it up, in the handler |
| 268 | After these steps the watchdog works; feed quickly in the interrupt or the system restarts | kept | Last words |
| 268 | Hardware: WWDG is inside the chip, so only LEDs D1 and D2 are needed (circuits shown in earlier chapters) | dropped | Nothing new on the board |
| 268 | D1 shows whether the system was reset; D2 toggles each time the interrupt feeds the dog | kept | A program with a rhythm |
| 268 | Behaviour wanted: at start DS0 lights for 500 ms then goes out; DS1 keeps blinking to show feeding; on a timeout the system restarts, DS0 lights 500 ms again, and feeding goes on | kept | A program with a rhythm |
| 268 | Program outline: initialise WWDG (clock, window, prescaler, interrupt), write the handler, write main | kept | Setting it up and A program with a rhythm |
| 269 | Open the project "16 window watchdog experiment": wwdg.c added to the APP group, stm32f10x_wwdg.c added to StdPeriph_Driver | dropped | Our own files |
| 269 | Using the window watchdog requires adding stm32f10x_wwdg.c and the header path | kept | A program with a rhythm |
| 269 | Code listing WWDG_Init (header comment): window 0x5F, counter 0x7F, prescaler 8, "interrupt frequency = PCLK1/(4096*2^pre)" | kept | Setting it up |
| 269 | Code listing WWDG_Init: enable clock, window 0x5F, prescaler 8, NVIC channel WWDG_IRQn (preemption 2, sub 3), WWDG_Enable(0x7F), WWDG_ClearFlag(), WWDG_EnableIT() | kept | Setting it up |
| 269 | Tip in the code: the WWDG_ClearFlag() line must be there, otherwise the interrupt is never entered | kept | Setting it up |
| 270 | Explanation of WWDG_Init: clock, window 0x5F, prescaler 8, interrupt grouping and enable, then counter 0x7F and enable | kept | Setting it up |
| 270 | With the interrupt on, an early wakeup interrupt occurs when the counter counts down to 0x40 | kept | Last words |
| 270 | Code listing WWDG_IRQHandler: WWDG_SetCounter(0x7F), WWDG_ClearFlag(), LED2=!LED2 | kept | Last words, without the feeding |
| 270 | The handler must feed quickly, then clear the flag; DS1 toggles on every feed | kept | Last words, without the feeding |
| 270 | Code listing main (starts on 270, ends on 271): includes; SysTick_Init(72), priority group 2, LED_Init, USART1_Init(115200), LED1=0, delay 500 ms, WWDG_Init, then loop with LED1=1 | kept | A program with a rhythm |
| 271 | Explanation of main: DS0 lit 500 ms, start WWDG, the loop turns DS0 off | kept | A program with a rhythm |
| 271 | There is no feeding in main because the interrupt does it at 0x40; DS1 toggles each time | kept | What we changed |
| 271 | If feeding fails the system resets, and "DS1" lights for 500 ms again | kept | A program with a rhythm |
| 271 | Result: after download DS0 lights 500 ms and goes out, then DS1 blinks steadily, showing the dog is being fed | kept | A program with a rhythm |
| 271 | Homework: make the feeding in the interrupt time out and watch what happens (hint, finishing on 272: add a short delay before feeding) | kept | A program with a rhythm, KEY1 does it at the press of a button |
