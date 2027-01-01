# Coverage: chapter 19

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 196 | Chapter 19 is called "Timer interrupts" | kept | Title and Opening |
| 196 | Recap: the last chapter covered external interrupts; this one covers timer interrupts | kept | Title and Opening |
| 196 | STM32F1 timers are very powerful: 2 basic (TIM6, TIM7), 4 general-purpose (TIM2 to TIM5) and 2 advanced (TIM1, TIM8), 8 in all | kept | Meet the family |
| 196 | Compared with the timers of the 8051 microcontroller, they are far ahead in both features and number | dropped | Our readers have not used that chip |
| 196 | The chapter teaches with a general-purpose timer as the example | kept | Meet the family and Opening |
| 196 | Goal: a TIM4 interrupt makes the DS1 LED blink while the main function makes DS0 blink | kept | Meet the family and Opening |
| 196 | Further reading: "STM32F10x Reference Manual (Chinese)", chapter 14, general-purpose timers (TIMx) | kept | Meet the family, link to the manual |
| 196 | Chapter map: 19.1 timers, 19.2 configuration steps, 19.3 hardware design, 19.4 software design, 19.5 results | dropped | The sidebar shows the sections |
| 197 | 19.1: there are many timers: 2 basic (TIM6, TIM7), 4 general-purpose (TIM2 to TIM5), 2 advanced (TIM1, TIM8) | kept | Meet the family, table |
| 197 | Basic timers are the simplest, much like the timers inside the 8051 | kept | Meet the family, table and text |
| 197 | General-purpose timers extend the basic timer, adding input capture, output compare and more | kept | Meet the family, table and text |
| 197 | Advanced timers extend the general-purpose timer, adding complementary outputs with programmable dead time, a repetition counter and a brake input, mainly for industrial motor control | kept | Meet the family, table and text |
| 197 | Scope: advanced timers are not covered much; the chapter concentrates on the commonly used general-purpose timers | kept | Meet the family, table and text |
| 197 | Further reading: reference manual timer chapters 13, 14 and 15; so much space shows how important the timers are | kept | Meet the family, link to the manual |
| 197 | Tip: once you can use a general-purpose timer you can also use a basic one | kept | Meet the family |
| 197 | Tip: an advanced timer only has those few extra functions; look them up in the reference manual | kept | Meet the family |
| 197 | 19.1.1: a general-purpose timer contains a 16-bit auto-reload counter (CNT) driven by a programmable prescaler (PSC) | kept | Three numbers and an interrupt |
| 197 | Uses: measuring the pulse width of input signals (input capture) or generating output waveforms (output compare and PWM) | kept | Meet the family |
| 197 | With the timer prescaler and the RCC clock prescalers, pulse lengths and waveform periods can be set from a few microseconds to a few milliseconds | kept | Three numbers and an interrupt, diagram |
| 197 | Every general-purpose timer is completely independent; they share no resources | kept | Meet the family, by using one timer without the others |
| 197 | Feature (1): 16-bit auto-reload counter (TIMx_CNT) counting up, down, or up and down | kept | Three numbers and an interrupt |
| 197 | Feature (2): 16-bit programmable prescaler (TIMx_PSC), changeable while running, dividing the counter clock by any value from 1 to 65535 (as printed) | kept | Three numbers and an interrupt, without changing it while it runs |
| 197 | Feature (3): 4 independent channels (TIMx_CH1 to CH4), usable as A input capture, B output compare | kept | Meet the family; PWM belongs to 20 |
| 198 | Feature (3) continued: C PWM generation (edge or center aligned), D one-pulse mode output | kept | Meet the family; PWM belongs to 20 |
| 198 | Feature (4): an external signal (TIMx_ETR) can control the timer, and timers can be linked in a synchronisation circuit (one timer controls another) | kept | Meet the family, in one sentence |
| 198 | Feature (5): interrupt or DMA request on: A update (counter overflow or underflow, counter initialisation by software or internal/external trigger) | kept | Three numbers and an interrupt; DMA belongs to 33 |
| 198 | Feature (5): B trigger event (counter start, stop, initialisation, or counting by internal/external trigger), C input capture, D output compare | dropped | A detail inside the timer that our programs do not touch |
| 198 | Feature (6): supports incremental (quadrature) encoders and Hall sensor circuits for positioning | kept | Meet the family, in one sentence |
| 198 | Feature (7): trigger input used as external clock or for cycle-by-cycle current management | kept | Meet the family, in one sentence |
| 198 | 19.1.2: all those features come from the timer's internal structure, shown as a block diagram | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Tip: compare with the block diagrams of the basic and advanced timers in the reference manual to see how their abilities differ | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Figure: general-purpose timer block diagram (Chinese labels) with five coloured, numbered boxes: 1 clock sources, 2 controller, 3 time base unit, 4 input capture, 5 output compare | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Figure, box 1: CK_INT (TIMxCLK from RCC); TIMx_ETR through polarity/edge detector/prescaler and filter (ETRP, ETRF); ITR0 to ITR3; TI1F_ED; TI1FP1, TI2FP2; multiplexers giving TRC and TRGI | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Figure, box 2: trigger controller (TRGO to other timers and DAC/ADC), slave mode controller (reset, enable, up/down, count), encoder interface | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Figure, box 3: CK_PSC into the PSC prescaler, CK_CNT into the CNT counter, auto-reload register above it, with update event (U) and update interrupt (UI) arrows | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Figure, box 4: TIMx_CH1 to CH4 (TI1 to TI4, with an XOR into TI1), input filter and edge detector, TIxFPx signals, IC1 to IC4, prescalers, IC1PS to IC4PS, capture/compare registers 1 to 4 | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 198 | Figure, box 5: capture/compare registers 1 to 4, OC1REF to OC4REF, output control, OC1 to OC4 out to TIMx_CH1 to CH4, with CCxI interrupt arrows and ETRF input | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 199 | The diagram has two odd kinds of arrow, explained by a legend | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 199 | Figure (legend): a shadowed register box means the preload register is copied to the active register after an update (U) event, depending on a control bit; one arrow means event; the other means interrupt and DMA output | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 199 | The diagram is split into 5 sub-blocks, each introduced briefly in turn | kept | Meet the family, sleepy cauliflower, with a link to the drawing |
| 199 | (1) Clock source: 4 choices: internal clock CK_INT; external clock mode 1 (input pin TIx, x = 1 to 4); external clock mode 2 (external trigger input ETR); internal trigger inputs ITRx (x = 0 to 3) | kept | Meet the family, in one sentence |
| 199 | The choice is made with bits in TIMx_SMCR; see the register section of the reference manual | dropped | A detail inside the timer that our programs do not touch |
| 199 | CK_INT comes from APB1, multiplied: unless the APB1 prescaler is 1 (it usually is not), the TIMx clock is twice APB1; if APB1 is not divided, the TIMx clock equals APB1 | kept | Three numbers and an interrupt |
| 199 | Note: the advanced timers are clocked from APB2, not APB1, which can be seen in stm32f10x_rcc.h | dropped | We only use timers on APB1 here; the reader can look the road up as in 12 |
| 199 | Figure: stm32f10x_rcc.h lines 497 to 515, RCC_APB2Periph_ defines, with TIM1, SPI1 and TIM8 (lines 507 to 509) boxed in red | dropped | Same as the row above |
| 200 | Usually CK_INT is used, and with the APB1 prescaler not 1 the timer clock is twice APB1: the general-purpose timer runs at 72 MHz | kept | Three numbers and an interrupt |
| 200 | (2) Controller: trigger controller, slave mode controller and encoder interface | dropped | A detail inside the timer that our programs do not touch |
| 200 | The trigger controller sends trigger signals to on-chip peripherals, for example clocking other timers or triggering DAC/ADC conversions | dropped | A detail inside the timer that our programs do not touch |
| 200 | The slave mode controller can reset, start, count up or down, and count; the encoder interface is made for encoder counting | dropped | A detail inside the timer that our programs do not touch |
| 200 | (3) Time base unit: three registers: counter TIMx_CNT, prescaler TIMx_PSC, auto-reload TIMx_ARR | kept | Three numbers and an interrupt |
| 200 | Advanced timers also have a repetition counter register TIMx_RCR; general-purpose and basic timers do not | kept | The recipe, the struct |
| 200 | The three registers are 16 bits wide; the advanced timer's RCR is 8 bits | kept | Three numbers and an interrupt, the 16 bits; the repetition counter is left out |
| 200 | The prescaler divides the counter clock by 1 to 65536 | kept | Three numbers and an interrupt |
| 200 | Because the slave mode control register is buffered (as printed), the prescaler can be changed on the fly; the new ratio applies at the next update event | dropped | A detail inside the timer that our programs do not touch |
| 200 | TIMx_CNT counting modes: up, down, and up/down (center aligned) | kept | Three numbers and an interrupt, diagram |
| 200 | Up mode: counts from 0 up to the auto-reload value (TIMx_ARR), one per CK_CNT pulse, then restarts from 0 and generates an overflow event | kept | Three numbers and an interrupt, diagram |
| 200 | Each overflow gives an update event (UEV); setting UG in TIMx_EGR (by software or the slave mode controller) does too | kept | The recipe, the first line of the interrupt step |
| 200 | Setting UDIS in TIMx_CR1 disables update events, so shadow registers are not updated while new values are written to preload registers; none occur until UDIS is written 0 | dropped | A detail inside the timer that our programs do not touch |
| 200 | With UDIS set, the counter and prescaler counter still restart from 0 (the prescale ratio is unchanged) | dropped | A detail inside the timer that our programs do not touch |
| 200 | Also, if the corresponding interrupt bit in TIMx_CR1 is set, an interrupt event is generated (as printed; sentence ends on page 201) | dropped | A detail inside the timer that our programs do not touch |
| 201 | Down mode: counts from the auto-reload value down to 0, restarts from the auto-reload value and generates an underflow event | kept | Three numbers and an interrupt, diagram |
| 201 | Down mode: same notes on update event, UG, UDIS (counter restarts from the reload value, prescaler counter from 0) and the CR1 interrupt bit | dropped | A detail inside the timer that our programs do not touch |
| 201 | Center-aligned mode: counts 0 up to ARR-1 and generates an overflow, then ARR down to 1 and generates an underflow, then from 0 again; both events generate update events | kept | Three numbers and an interrupt, diagram |
| 201 | The auto-reload register TIMx_ARR holds the value compared with CNT | kept | Three numbers and an interrupt |
| 201 | ARPE in TIMx_CR1: with ARPE=0, ARR is not buffered and goes straight to the shadow register; with ARPE=1 (printed APRE) the preload value goes to the shadow register only at each update event | moved | 20: PWM, the buffers |
| 201 | (4) Input capture: captures rising, falling or both edges; usually used to measure pulse width, or the frequency and duty cycle of a PWM input | moved | 25: input capture |
| 201 | In capture mode, when a transition is detected on ICx the capture/compare register TIMx_CCRx latches the counter value | moved | 25: input capture |
| 201 | A capture sets flag CCxIF in TIMx_SR and can send an interrupt or DMA request if enabled | moved | 25: input capture |
| 201 | If CCxIF is already set at a capture, the overcapture flag CCxOF is set | moved | 25: input capture |
| 201 | CCxIF is cleared by writing 0 to it or by reading TIMx_CCRx | moved | 25: input capture |
| 202 | CCxOF is cleared by writing 0 | moved | 25: input capture |
| 202 | The input capture unit: input channels, input filter and edge detector, capture channels, prescaler, capture/compare registers | moved | 25: input capture |
| 202 | The 4 input channels TIMx_CH1 to 4 are often called TI1 to TI4; they go to STM32F1 pins, where the signal to measure is connected | moved | 25: input capture |
| 202 | The input filter removes high-frequency noise; see the capture/compare channel section of the reference manual | moved | 25: input capture |
| 202 | The edge detector selects the active edge (rising, falling or both), set in TIMx_CCER | moved | 25: input capture |
| 202 | Capture channels are IC1 to IC4, each with its own register TIMx_CCR1 to 4, which latches CNT on a capture | moved | 25: input capture |
| 202 | Input channel and capture channel differ: one brings the signal in, the other captures it; one input can feed two capture channels (TI1FP1 and TI1FP2 reach IC1 and IC2) | moved | 25: input capture |
| 202 | The ICx prescaler (ICxPSC bits in TIMx_CCMRx) sets how many events make one capture; to capture every edge set it to 1; its output ICxPS is what is captured | moved | 25: input capture |
| 202 | First capture: CNT is latched into CCR, the CCxI interrupt is raised and CCxIF set; software or reading CCR clears it | moved | 25: input capture |
| 202 | Second capture while CCxIF is still set (overcapture): CCxOF is set, and it can only be cleared by software | moved | 25: input capture |
| 202 | (5) Output compare: drives a control signal out of a timer pin: active level, inactive level, toggle, force inactive, force active, PWM1, PWM2 and so on | moved | 20: PWM |
| 203 | The mode is set by OCxM[2:0] in CCMRx; PWM is a special case of output compare and the most used | moved | 20: PWM |
| 203 | Output compare shares the capture/compare registers with input capture, using them as compare registers | moved | 20: PWM |
| 203 | When CNT equals CCR, the reference signal OCxREF changes polarity, the compare interrupt CCxI is raised and CCxIF set | moved | 20: PWM |
| 203 | OCxREF passes through more control logic to become OC1 to OC4, which come out on pins TIMx_CH1 to 4 | moved | 20: PWM |
| 203 | The chapter does not describe the timer registers for lack of space; see the reference manual; skip what you do not follow, since we use the library | kept | Meet the family, sleepy cauliflower |
| 203 | 19.2: configuration with library functions, which you must know to write programs; timer functions are in stm32f10x_tim.c and stm32f10x_tim.h | kept | The recipe and Two lights, two speeds |
| 203 | Step (1): enable the timer clock. TIM4 is on APB1 | kept | The recipe |
| 203 | Code: RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE); | kept | The recipe |
| 203 | Step (2): initialise reload value, prescaler, counting mode and so on | kept | The recipe |
| 203 | Code (prototype): void TIM_TimeBaseInit(TIM_TypeDef* TIMx, TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct); (printed "voidTIM_TimeBaseInit") | kept | The recipe |
| 203 | First argument picks the timer (e.g. TIM4); second is a pointer to a TIM_TimeBaseInitTypeDef structure | kept | The recipe |
| 203 | Code listing: the structure: uint16_t TIM_Prescaler, TIM_CounterMode, uint32_t TIM_Period (as printed), TIM_ClockDivision, uint8_t TIM_RepetitionCounter, with comments | kept | The recipe |
| 204 | The structure has 5 members: the first 4 are used by general-purpose timers, the last only by advanced timers | kept | The recipe |
| 204 | TIM_Prescaler: range 0 to 65535; the timer clock is what comes out of it; a divisor cannot be 0 so 1 is added automatically, giving division by 1 to 65536 | kept | The recipe |
| 204 | TIM_CounterMode: up, down or center aligned; the common ones are TIM_CounterMode_Up and TIM_CounterMode_Down | kept | The recipe |
| 204 | TIM_Period: the auto-reload value, copied to the shadow register when an event occurs; range 0 to 65535 | kept | The recipe and Three numbers and an interrupt; the shadow register belongs to 20 |
| 204 | TIM_ClockDivision: ratio between the CK_INT frequency and the digital filter sampling clock | kept | The recipe |
| 204 | TIM_RepetitionCounter: an easy way to control the number of PWM pulses; only for advanced timers, not set for basic or general-purpose | kept | The recipe |
| 204 | Code listing: example filling the structure (Period 1000, Prescaler 35999, TIM_CKD_DIV1, up) and calling TIM_TimeBaseInit(TIM4, ...) | kept | The recipe |
| 204 | Step (3): choose the interrupt type and enable it | kept | The recipe |
| 204 | Code (prototype): void TIM_ITConfig(TIM_TypeDef* TIMx, uint16_t TIM_IT, FunctionalState NewState); | kept | The recipe |
| 204 | First argument picks the timer; second the interrupt type, of which there are many: update TIM_IT_Update, trigger TIM_IT_Trigger, input capture and so on | kept | The recipe |
| 205 | Third argument: ENABLE or DISABLE | kept | The recipe |
| 205 | Code: TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE); | kept | The recipe |
| 205 | Step (4): set priority and enable the interrupt channel: whenever interrupts are used, NVIC must be initialised with NVIC_Init(), covered in the earlier interrupt material | kept | The recipe, NVIC as in 17 |
| 205 | Step (5): the timer only works once started | kept | The recipe |
| 205 | Code: void TIM_Cmd(TIM_TypeDef* TIMx, FunctionalState NewState); first argument picks the timer, second enables or disables it | kept | The recipe |
| 205 | Code: TIM_Cmd(TIM4,ENABLE); | kept | The recipe |
| 205 | Step (6): write the interrupt service function; its name is already in the startup file: TIM4_IRQHandler | kept | The recipe |
| 205 | A timer has many interrupt types, so the handler first checks the status register to see which one happened | kept | The recipe |
| 205 | Code: ITStatus TIM_GetITStatus(TIM_TypeDef* TIMx, uint16_t TIM_IT); tells whether that interrupt occurred | kept | The recipe |
| 205 | Code listing: if(TIM_GetITStatus(TIM4,TIM_IT_Update)) { ... } for the update (overflow) interrupt | kept | The recipe |
| 206 | If the update interrupt occurred the function returns 1 and the body runs; otherwise it does not | kept | The recipe |
| 206 | The handler finishes by clearing the interrupt flag | kept | The recipe |
| 206 | Code: void TIM_ClearITPendingBit(TIM_TypeDef* TIMx, uint16_t TIM_IT); same two arguments; example TIM_ClearITPendingBit(TIM4,TIM_IT_Update); | kept | The recipe |
| 206 | The library also has TIM_GetFlagStatus and TIM_ClearFlag to read and clear flags | dropped | The second pair of functions is hardly ever needed |
| 206 | Difference: TIM_GetITStatus first checks the interrupt is enabled before reading the flag; TIM_GetFlagStatus reads the flag directly | dropped | The second pair of functions is hardly ever needed |
| 206 | With these steps done, the timer interrupt can be used | kept | Two lights, two speeds |
| 206 | 19.3 Hardware: only the board's LEDs DS0 and DS1; TIM4 is inside the chip; the LED circuit was covered earlier | kept | Opening |
| 206 | 19.4 Goal (as printed): the TIM4 update interrupt toggles DS1 every 500 ms while the main function keeps DS1 (sic) blinking | kept | Opening and The recipe |
| 206 | Program outline: (1) initialise TIM4 and enable the update interrupt, (2) write the TIM4 interrupt function, (3) write main | kept | Opening and The recipe |
| 206 | Open the project "\4--实验程序\1--基础实验\11-定时器中断实验" (timer interrupt experiment, on the disc); time.c is added to the APP group | dropped | Our own files |
| 207 | stm32f10x_tim.c is added to the StdPeriph_Driver group; timer functions live in stm32f10x_tim.c and .h, so add the .c file and the header path | kept | Two lights, two speeds, the Makefile |
| 207 | 19.4.1, titled "TIM3 initialisation function" (as printed): the timer must be configured before its interrupt can be used | kept | The recipe, with the order corrected |
| 207 | Code listing: void TIM4_Init(u16 per,u16 psc) with header comment (per = reload value, psc = division factor): both init structures, TIM4 clock, time base (CKD_DIV1, up), TIM_ITConfig update, TIM_ClearITPendingBit, NVIC (TIM4_IRQn, preemption 2, sub 3, ENABLE), NVIC_Init, TIM_Cmd | kept | The recipe, with the order corrected |
| 208 | Explanation of the order: clock, time base structure, enable update interrupt, clear the update flag so its default value has no effect, set up NVIC (preemption 2, response 3), start TIM4 | kept | The recipe, with the order corrected |
| 208 | TIM4_Init takes reload value and prescaler as arguments so the timing is easy to change | kept | The recipe, with the order corrected |
| 208 | Tip: the other general-purpose timers work the same as TIM4; basic timers are simpler, being a subset | kept | Meet the family and Your turn |
| 208 | Tip: for advanced timers see the reference manual; configuration only adds one more register, printed as the "reset counter register" (meaning repetition counter) | dropped | The advanced timers are not used here, and the hint is not right |
| 208 | 19.4.2: after initialisation the interrupt is on; each update (overflow) event of TIM4's counter causes one interrupt | kept | The recipe |
| 208 | Code listing: void TIM4_IRQHandler(void) with header comment: if TIM_GetITStatus update, LED2=!LED2; then TIM_ClearITPendingBit | kept | The recipe |
| 208 | The handler checks for the update interrupt, toggles the LED, and must remember to clear the flag (sentence ends on page 209) | kept | The recipe |
| 209 | 19.4.3 Code listing: main.c: includes system.h, SysTick.h, led.h, time.h; u8 i; SysTick_Init(72); NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); LED_Init(); TIM4_Init(1000,36000-1) commented "500 ms"; loop: i++, if(i%20==0) LED1=!LED1, delay_ms(10) | kept | Two lights, two speeds |
| 209 | Main initialises clocks and I/O, then TIM4 with reload 1000 and prescaler 36000-1 | kept | Three numbers and an interrupt and The recipe |
| 209 | The minus 1 is because the prescaler adds 1 internally: to divide by 36000 pass 35999 | kept | Three numbers and an interrupt and The recipe |
| 209 | The loop keeps D1 blinking at a 200 ms interval | kept | Two lights, two speeds |
| 209 | After initialisation CNT counts up from 0, one per timer clock; at 1000 (1000 counts) it overflows and raises the update interrupt, once every 500 ms | kept | Three numbers and an interrupt |
| 209 | Question posed: how is the 500 ms worked out? | kept | Three numbers and an interrupt |
| 210 | TIM4 is on APB1, clocked at 36 MHz; if the APB1 prescaler is 1, TIM2 to 7 run at the APB1 clock, otherwise at twice it, here 72 MHz | kept | Three numbers and an interrupt |
| 210 | Formula: Tout = ((per)*(psc+1))/Tclk | kept | Three numbers and an interrupt, corrected |
| 210 | Tclk is the timer clock (72M), per and psc are the arguments passed, Tout is the interrupt period in microseconds; substituting gives 500 ms | kept | Three numbers and an interrupt, corrected |
| 210 | 19.5 Results: after building and downloading, DS0 keeps blinking, showing the program runs; DS1 toggles every 500 ms, one blink per second | kept | Two lights, two speeds, with measured times |
| 210 | Homework (1): change the TIM4_Init arguments for a 1 s interrupt, so DS1 toggles every second and blinks once every 2 s | kept | Your turn |
| 210 | Homework (2): blink DS1 with the TIM3 update interrupt at a period of your choice. Hint: just change TIM4 to TIM3 in the init and interrupt functions | kept | Your turn |
