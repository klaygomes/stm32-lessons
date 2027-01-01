# Coverage: chapter 25

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 273 | Chapter 25 is called "Input capture experiment" | kept | Title and opening |
| 273 | Recap: earlier chapters used the general-purpose timers for PWM output; now they are used for input capture | kept | Title and opening |
| 273 | Goal: measure the high-level pulse width of an outside signal on TIM5 channel 1 (PA0), print it with printf, and blink DS0 to show the system is running | kept | Title and opening |
| 273 | Reading to refer to: STM32F10x Reference Manual (Chinese), chapter 14, general-purpose timers | kept | The tips for the timer registers link to the manual |
| 273 | Chapter map: 25.1 introduction, 25.2 configuration steps, 25.3 hardware, 25.4 software, 25.5 result | dropped | The sidebar shows the sections |
| 274 | Input capture is one of the general timers' functions; all STM32F1 timers except the basic TIM6 and TIM7 have it | moved | 19: Meet the family |
| 274 | It can capture rising, falling or both edges, and is used to measure pulse width, or the frequency and duty cycle of a PWM input | kept | The photo finish and What else is it good for? |
| 274 | How it works: when an edge is detected on ICx, the counter value is latched into TIMx_CCRx | kept | The photo finish |
| 274 | In other words, on a chosen edge on TIMx_CHx, TIMx_CNT is stored in that channel's TIMx_CCRx, completing one capture; an interrupt or DMA request can be configured | kept | The photo finish |
| 274 | Figure: CNT ramping up to ARR over time, rising edge at t1 (CCRx1) and falling edge at t2 (CCRx2), with "possibly N overflows" in between, and the input signal below (0, 1) | kept | Two captures and a subtraction, interactive picture |
| 274 | t1 to t2 is the high time to measure; the timer is assumed to count up | kept | Two captures and a subtraction, interactive picture |
| 274 | Method: capture the rising edge, then immediately clear CNT and switch the channel to falling edge; at t2 read CCRx2 | kept | Two captures and a subtraction, without clearing the counter, see What we changed |
| 274 | The high time follows from the counting frequency | kept | Two captures and a subtraction |
| 274 | There may be N overflows between t1 and t2; they must be handled or long pulses give wrong results | kept | Two captures and a subtraction |
| 274 | Number of counts = N x ARR + CCRx2; times the count period gives the high time (finishes on 275) | kept | Two captures and a subtraction, corrected |
| 275 | For registers see the reference manual's timer chapter, or skip for now since the library is used | dropped | The tips lead to the manual |
| 275 | Note that input capture was also described in the timer interrupt chapter | kept | Opening, link to 19 |
| 275 | Configuration steps use the timer functions in stm32f10x_tim.c and stm32f10x_tim.h | kept | How fast are you?, the Makefile |
| 275 | Step 1: enable the timer clock and port clock and set the pin mode to input; here TIM5 CH1 measures the pulse | kept | A struct for the channel |
| 275 | Code: RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE) | kept | A struct for the channel |
| 275 | TIM5_CH1 is on pin PA0, as the datasheet pin table shows | kept | A struct for the channel |
| 275 | Figure: datasheet row for PA0-WKUP (I/O, FT) with TIM5_CH1 boxed | dropped | The text says which pin it is |
| 275 | Enable the GPIOA clock; because a high level is measured, PA0 is set to input with pull-down | kept | A struct for the channel |
| 275 | Code listing: GPIO_Pin_0, GPIO_Mode_IPD, GPIO_Init(GPIOA,...) | kept | A struct for the channel |
| 275 | Step 2 (heading, on 275): initialise the timer: reload value, prescaler, counting mode | kept | A struct for the channel |
| 276 | TIM_TimeBaseInit() does that, as seen in the timer interrupt chapter | kept | A struct for the channel |
| 276 | Step 3: set up the capture channel (channel, filter, prescaler, mapping, polarity) with TIM_ICInit(TIMx, &struct) | kept | A struct for the channel |
| 276 | Code listing TIM_ICInitTypeDef: TIM_Channel, TIM_ICPolarity, TIM_ICSelection, TIM_ICPrescaler, TIM_ICFilter | kept | A struct for the channel |
| 276 | TIM_Channel: each general timer has up to 4 channels; here TIM_Channel_1 | kept | A struct for the channel |
| 276 | TIM_ICPolarity: TIM_ICPolarity_Rising for rising edge; for falling edge the text says TIM_ICPolarity_Rising as well | kept | A struct for the channel |
| 276 | A library function changes only the polarity; to switch TIM5 channel 1 to falling: TIM_OC1PolarityConfig(TIM5,TIM_ICPolarity_Rising) (as printed) | kept | Which interrupt was it? |
| 276 | It is one of a family TIM_OCxPolarityConfig, x being the channel, for example TIM_OC2PolarityConfig | kept | Which interrupt was it? |
| 276 | TIM_ICSelection: as the timer block diagram showed, ICx can map to two TIx inputs: IC1 directly to TI1 or indirectly to TI2, not to TI3 or TI4 | kept | A struct for the channel |
| 277 | For direct mapping use TIM_ICSelection_DirectTI | kept | A struct for the channel |
| 277 | TIM_ICPrescaler: DIV1, DIV2, DIV4 or DIV8; DIV1 for no division | kept | A struct for the channel |
| 277 | TIM_ICFilter: filter length, 0 for no filter | kept | A struct for the channel |
| 277 | Code listing: TIM5 channel 1, rising edge, no division, direct mapping, TIM_ICInit | kept | A struct for the channel |
| 277 | Step 4: capture the rising edge, switch to falling, capture again; a long pulse may overflow the timer, so overflows must be handled and the update interrupt enabled | kept | A struct for the channel |
| 277 | TIM_ITConfig(); code: TIM_ITConfig(TIM5,TIM_IT_Update\\|TIM_IT_CC1,ENABLE) | kept | A struct for the channel |
| 277 | Step 5: set the interrupt priority and enable the channel with NVIC_Init() | kept | A struct for the channel |
| 277 | Step 6: write the interrupt handler, TIM5_IRQHandler, named in the startup file (finishes on 278) | kept | Which interrupt was it? |
| 278 | In the handler first find which interrupt it was: capture records the capture, update counts overflows; clear the flags at the end | kept | Which interrupt was it? |
| 278 | Functions: TIM_GetITStatus() and TIM_ClearITPendingBit() | kept | Which interrupt was it? |
| 278 | On the first capture interrupt the counter is cleared: TIM_SetCounter(TIM5,0) | dropped | We do not clear the counter |
| 278 | Step 7: nothing works until the timer is started: TIM_Cmd(TIM5,ENABLE) | kept | A struct for the channel |
| 278 | Hardware used: DS0 LED, KEY_UP button, serial port 1, TIM5 channel 1 | dropped | Nothing new on the board |
| 278 | The LED, button and serial circuits were covered earlier; the timer channel is inside the chip; DS0 shows the system is running | dropped | Nothing new on the board |
| 279 | KEY_UP is on PA0, so it can supply a high level whose duration is printed over serial port 1 | kept | A struct for the channel |
| 279 | Behaviour wanted: measure the high pulse on TIM5 CH1, print it, keep DS0 blinking | kept | How fast are you? and Two captures and a subtraction |
| 279 | Program outline: set PA0 up as TIM5 CH1 capture with capture and overflow interrupts, write the handler, write main | kept | How fast are you? and Two captures and a subtraction |
| 279 | Open the project "17 input capture experiment": input.c added to APP, stm32f10x_tim.c added to StdPeriph_Driver; the file and header path are required | dropped | Our own files |
| 279 | Code listing TIM5_CH1_Input_Init(arr, psc) (279 to 280): clocks, PA0 input pull-down, time base (up counting, CKD_DIV1), IC channel 1 rising, TIM_ITConfig update and CC1, NVIC TIM5_IRQn preemption 2 sub 0, TIM_Cmd | kept | A struct for the channel |
| 280 | Explanation of the init function: clocks, pin, time base, channel (no filter, rising, divide by 1, direct to TI1), interrupts, priority, start | kept | A struct for the channel |
| 280 | Its two parameters set reload value and prescaler so the counting frequency is easy to change (see the timer interrupt chapter); TIM5 is 16-bit so arr is u16 | dropped | Our function has no numbers to choose; one microsecond per tick is what we want |
| 281 | Once you can use TIM5 CH1 for capture, other general timer channels work the same way | kept | Meet the family in 19 says that they are all alike |
| 281 | A rising edge on CH1 raises the capture interrupt; a counter overflow raises the update interrupt | kept | A struct for the channel |
| 281 | Code listing globals: u8 TIM5_CH1_CAPTURE_STA (capture state), u16 TIM5_CH1_CAPTURE_VAL (captured value) | kept | Which interrupt was it?, with two simple variables |
| 281 | Code listing handler, overflow part (281): only while bit 7 is clear; on update, if bit 6 set: if the count bits are 0x3F, set bit 7 and VAL=0xFFFF (high for too long), else increment STA | kept | Which interrupt was it?, with two simple variables |
| 282 | Code listing handler, capture part: if bit 6 set (falling edge): set bit 7, VAL=TIM_GetCapture1, switch to rising. Else (rising edge): clear STA and VAL, set bit 6, stop timer, clear counter, switch to falling, start timer | kept | Which interrupt was it?, with two simple variables |
| 282 | Code listing handler, end: TIM_ClearITPendingBit(TIM5,TIM_IT_CC1\\|TIM_IT_Update) | kept | Which interrupt was it?, with two simple variables |
| 282 | STA works like a one-byte register: bit 7 capture complete, bit 6 high level caught, bits 5-0 number of overflows since then | kept | Which interrupt was it?, with two simple variables |
| 282 | CAPTURE_VAL is described as a u32 holding TIM5_CNT at the falling edge; both globals are declared in input.h and defined in input.c | kept | Which interrupt was it?, with two simple variables |
| 282 | TIM_GetCapture1(TIM5) reads the channel 1 capture value | kept | Which interrupt was it? |
| 282 | TIM_GetCounter(TIM5) reads the counter value | dropped | Not needed |
| 282 | To get the high width: capture a rising edge, then a falling edge, counting overflows in between | kept | Which interrupt was it? |
| 282 | Walkthrough (282 to 283): capture starts on rising and STA starts at 0, so the first rising edge clears STA, VAL and CNT, sets bit 6 and switches to falling | kept | Which interrupt was it? |
| 283 | Overflows while waiting are counted in STA; if bits 5-0 fill up, completion is forced (bit 7) although no falling edge was seen | dropped | Ours can count for 71 minutes |
| 283 | On the falling edge: set bit 7, read TIM5_CNT into VAL, set polarity back to rising | kept | Which interrupt was it?; ours does not wait for main |
| 283 | While bit 7 stays 1 there is no second capture; once main has used the data and cleared it, the next capture can start | kept | Which interrupt was it?; ours does not wait for main |
| 283 | Code listing main (283 to 284): SysTick, priority group 2, LED, USART 115200, TIM5_CH1_Input_Init(0xffff,71) "count at 1 MHz" | kept | How fast are you? |
| 284 | Code listing main loop: when bit 7 set, indata = (STA&0x3F) x 0xFFFF + VAL, printf in us, STA=0; toggle LED1 every 20 passes; delay 10 ms | kept | How fast are you? |
| 284 | Explanation: reload 0xFFFF, prescaler 72-1, counter at 1 MHz, one count 1 us | kept | A struct for the channel and Two captures and a subtraction |
| 284 | Each overflow is 0xFFFF us; add VAL, print, clear STA and wait for the next capture | kept | A struct for the channel and Two captures and a subtraction |
| 284 | DS0 blinks at 200 ms intervals to show the system is running | kept | How fast are you? |
| 285 | Result: DS0 blinks; pressing KEY_UP prints the high duration over serial | kept | How fast are you? |
| 285 | To see it, open the serial terminal tool shipped with the board files | moved | 21: Your board says hello |
| 285 | Precondition: USB cable from computer to the board's USB-to-serial port, and the jumper on P4 of the USB-to-TTL and power module fitted | moved | 21: Your board says hello |
| 285 | Figure: serial terminal screenshot at 115200 baud showing three readings: 70 us, 48 us, 993242 us | kept | How fast are you?, the numbers from the picture |
| 285 | Homework: with the PWM breathing LED experiment, measure the PWM high pulse width by input capture (hint: wire the PWM output pin to PA0) | kept | Your turn |
