# Coverage: chapter 17

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 175 | Chapter 17 is called "The STM32 interrupt system" | kept | Title and opening |
| 175 | STM32 interrupts are very powerful: almost every peripheral can raise one, so they get a chapter of their own | kept | Title and opening |
| 175 | This chapter prepares the ground for the peripheral interrupts in later chapters | kept | Title and opening |
| 175 | Reading to refer to: "STM32F10x Reference Manual (Chinese)", chapter 9, interrupts and events | kept | What happens when an interrupt arrives?, link to the manual |
| 175 | Reading to refer to: "The Definitive Guide to the Cortex-M3 (Chinese)", chapter 8, NVIC and interrupt control | dropped | Another book; the chapter says what is needed |
| 175 | Chapter map: 17.1 introducing interrupts, 17.2 configuring interrupts | dropped | The sidebar shows the sections |
| 176 | Recap: we already met interrupts when learning the 51 microcontroller | dropped | Our readers have not used that chip |
| 176 | Definition: while the CPU runs the program, some random event (external or internal) makes it pause, run a special service routine to deal with the event, then return and carry on where it was | kept | Opening and What happens when an interrupt arrives? |
| 176 | Terms: the routine is the interrupt service routine (or interrupt handler); the whole process is an interrupt; what triggers it is the interrupt source | kept | Opening and What happens when an interrupt arrives? |
| 176 | Analogy: the doorbell rings while you watch TV; the doorbell is the interrupt source | kept | Opening and What happens when an interrupt arrives? |
| 176 | Some interrupts can themselves be interrupted by a higher-priority one: this is interrupt nesting | kept | Two interrupts at once |
| 176 | Figure: interrupt diagram. A "Peripheral" box sends two requests to the CPU's timeline; at each one the flow detours into an "interrupt service routine" and returns | kept | Two interrupts at once, interactive timeline |
| 176 | Section heading "NVIC" (numbered 15.1.2 by mistake, should be 17.1.2) | kept | What happens when an interrupt arrives? |
| 176 | NVIC means Nested Vectored Interrupt Controller. It is a peripheral of the Cortex-M3 core and controls the chip's interrupt functions | kept | What happens when an interrupt arrives? |
| 176 | ARM gave the NVIC a great many features; chip makers may not need them all, so they trim it. The STM32F103's interrupt count is the result of ST's trimming | kept | What happens when an interrupt arrives?, with the numbers for our chip |
| 176 | The Cortex-M3 core supports 256 interrupts: 16 core interrupts and 240 external ones. STM32 uses only part of this | kept | What happens when an interrupt arrives?, with the numbers for our chip |
| 176 | STM32F10x has 84 interrupt channels: 16 core interrupts and 68 maskable ones | dropped | We only give the numbers for our own chip |
| 176 | STM32F103 has only 60 maskable interrupts; the 68 are found only in the STM32F107 series | kept | What happens when an interrupt arrives?, the 60 of our chip |
| 176 | Apart from a few exceptions whose priority is fixed, all exception priorities are programmable | kept | What happens when an interrupt arrives? and Two interrupts at once |
| 176 | The interrupt channels are permanently assigned to peripherals, in priority order | kept | What happens when an interrupt arrives? and Two interrupts at once |
| 176 | The reference manual's vector table shows which peripheral gets which channel; only part is shown here | kept | What happens when an interrupt arrives?, link to the manual |
| 177 | For more detail see the reference manual, chapter 9 | kept | What happens when an interrupt arrives?, link to the manual |
| 177 | Figure: vector table, columns position, priority, type of priority, name, description, address | kept | Making room in the table, our startup.c has every name and number |
| 177 | Figure, core exceptions (shaded): Reset (-3, fixed, 0x04), NMI (-2, fixed, 0x08, linked to the RCC clock security system), HardFault (-1, fixed, 0x0C), MemManage (0, settable, 0x10), BusFault (1, 0x14), UsageFault (2, 0x18), SVCall (3, 0x2C), DebugMonitor (4, 0x30), PendSV (5, 0x38), SysTick (6, 0x3C), plus reserved rows | kept | Making room in the table, our startup.c has every name and number |
| 177 | Figure, positions 0 to 26: WWDG, PVD, TAMPER, RTC, FLASH, RCC, EXTI0 to EXTI4 (positions 6 to 10, addresses 0x58 to 0x68), DMA1 channels 1 to 7, ADC1_2, USB_HP_CAN_TX, USB_LP_CAN_RX0, CAN_RX1, CAN_SCE, EXTI9_5 (position 23), TIM1_BRK, TIM1_UP, TIM1_TRG_COM | kept | Making room in the table, our startup.c has every name and number |
| 178 | Figure, vector table continued, positions 27 to 59: TIM1_CC, TIM2 to TIM4, I2C1 and I2C2 event and error, SPI1, SPI2, USART1 to USART3, EXTI15_10 (position 40), RTCAlarm, USB wakeup, TIM8 (four), ADC3, FSMC, SDIO, TIM5, SPI3, UART4, UART5, TIM6, TIM7, DMA2 channels 1 to 3 and 4_5 | kept | Making room in the table, our startup.c has every name and number |
| 178 | Since the NVIC controls interrupts it has many registers; core_cm3.h in the library defines an NVIC structure holding them | dropped | The library takes care of the registers, see What we changed |
| 178 | Code listing: typedef NVIC_Type with ISER[8] (enable), ICER[8] (clear enable), ISPR[8] (set pending), ICPR[8] (clear pending), IABR[8] (active bits), IP[240] (priority), STIR (software trigger), with reserved gaps between them | dropped | Only ISER and ISPR are named, where the program writes them; the library takes care of the rest, see What we changed |
| 179 | When configuring interrupts we normally use only three: ISER (interrupt enable), ICER (interrupt clear/disable) and IP (interrupt priority) | kept | What do you have to do?: the notes name ISER and say what NVIC_Init writes; ICER and IP without their names |
| 179 | core_cm3.h also provides NVIC functions further down. They follow CMSIS, so they work on any Cortex-M3 chip | dropped | The library takes care of the registers, see What we changed |
| 179 | We rarely or never use them because there is an easier way, shown later. If curious, open core_cm3.h in any library project | dropped | The library takes care of the registers, see What we changed |
| 179 | Section 17.1.3: interrupt priority | kept | Two interrupts at once |
| 179 | The STM32F103's 60 maskable channels each have their own priority control byte (8 bits, so in theory 0 to 255; smaller number means higher priority) | kept | Sharing out four bits |
| 179 | STM32F103 uses only 4 of those bits, the high 4 | kept | Sharing out four bits |
| 179 | The 4 bits are split into preemption priority and response priority (also called sub-priority). Every interrupt source must be given both | kept | Sharing out four bits |
| 179 | An interrupt with higher preemption priority breaks into the running main program or interrupt routine: interrupt nesting | kept | Two interrupts at once |
| 179 | With equal preemption priority, the one with the higher response priority is served first | kept | Two interrupts at once |
| 179 | Two sources with equal preemption priority never nest: a later arrival waits until the one being handled finishes | kept | Two interrupts at once |
| 179 | If two such interrupts arrive at the same time, the response priority decides which goes first | kept | Two interrupts at once |
| 179 | If both preemption and response priorities are equal, the position in the vector table decides: the earlier one runs first | kept | Two interrupts at once |
| 179 | STM32F103 has 4 priority bits, grouped as the next figure shows | kept | Sharing out four bits, table |
| 180 | Figure: the 4 bits can be used in 5 combinations, chosen by the "priority group". Group 4: 4 bits/16 levels preemption, 0 sub. Group 3: 3 bits/8 and 1 bit/2. Group 2: 2/4 and 2/4. Group 1: 1/2 and 3/8. Group 0: 0 and 4/16. Coloured blocks show the split | kept | Sharing out four bits, table |
| 180 | Group 0: all 4 bits set the response priority | kept | Sharing out four bits, table |
| 180 | Group 1: top 1 bit preemption, low 3 bits response | kept | Sharing out four bits, table |
| 180 | Group 2: top 2 bits preemption, low 2 bits response | kept | Sharing out four bits, table |
| 180 | Group 3: top 3 bits preemption, low 1 bit response | kept | Sharing out four bits, table |
| 180 | Group 4: all 4 bits set the preemption priority | kept | Sharing out four bits, table |
| 180 | The group is set by calling HAL_NVIC_SetPriorityGrouping() (wrong name, see report) | kept | Corrected in What we changed |
| 180 | NVIC library functions are in misc.c and misc.h | kept | Making room in the table, misc.c |
| 180 | Tip: whenever interrupts are used, remember to add misc.c and misc.h to the project group | kept | Making room in the table, misc.c |
| 180 | Code listing: NVIC_PriorityGroupConfig(), which checks the parameter and writes AIRCR_VECTKEY_MASK \| NVIC_PriorityGroup to SCB->AIRCR | dropped | One line inside the library; Your turn sends the reader there |
| 180 | The function takes one parameter, NVIC_PriorityGroup_0 to NVIC_PriorityGroup_4 | kept | Sharing out four bits, table |
| 180 | Figure (table): group, preemption values, response values, bits. Group_0: 0, 0 to 15, 0+4 bits. Group_1: 0-1, 0-7, 1+3. Group_2: 0-3, 0-3, 2+2. Group_3: 0-7, 0-1, 3+1. Group_4: 0-15, 0, 4+0 | kept | Sharing out four bits, table |
| 180 | The value ends up in SCB->AIRCR: grouping is controlled by the PRIGROUP[10:8] bits of the AIRCR register in the core's SCB | dropped | A detail of the register behind the function |
| 181 | Section 17.2: configuring interrupts | kept | What do you have to do? |
| 181 | Reassurance: if all that theory is unclear it does not matter; knowing how to apply it is enough, and it will make sense later with more experience | kept | Sharing out four bits, sleepy cauliflower |
| 181 | Using an interrupt usually takes these steps | kept | What do you have to do? |
| 181 | Step 1: enable the interrupt in the peripheral, using its own enable bit (example: a timer's overflow interrupt is enabled in the timer's control register) | kept | What do you have to do? |
| 181 | Step 2: set the priority grouping, fill in NVIC_InitTypeDef with preemption and response priority, and enable the request | kept | What do you have to do? |
| 181 | Code listing: NVIC_InitTypeDef with NVIC_IRQChannel (source), NVIC_IRQChannelPreemptionPriority, NVIC_IRQChannelSubPriority, NVIC_IRQChannelCmd (enable or disable) | kept | What do you have to do?, the form |
| 181 | NVIC_IRQChannel: the interrupt source. Each peripheral interrupt has its own name | kept | What do you have to do?, the form |
| 181 | Warning: write the name exactly, or the interrupt will never be entered | kept | What do you have to do? and What we changed, corrected |
| 181 | The names are in the IRQn_Type enum in stm32f10x.h; too long to copy in full | kept | What do you have to do?, where to find the names |
| 181 | Code listing: excerpt of enum IRQn: core exceptions with negative numbers (NonMaskableInt -14, MemoryManagement -12, BusFault -11, UsageFault -10, SVCall -5, DebugMonitor -4, PendSV -2, SysTick -1), then STM32 interrupts WWDG 0, PVD 1, TAMP_STAMP 2 | kept | What do you have to do?, where to find the names |
| 182 | Code listing continued: middle omitted (see stm32f10x.h), ending DMA2_Channel2 57, DMA2_Channel3 58, DMA2_Channel4_5 59 | kept | What do you have to do?, where to find the names |
| 182 | NVIC_IRQChannelPreemptionPriority: the preemption priority; allowed values depend on the priority group | kept | What do you have to do? |
| 182 | NVIC_IRQChannelSubPriority: the response priority; allowed values depend on the priority group | kept | What do you have to do? |
| 182 | NVIC_IRQChannelCmd: ENABLE or DISABLE | kept | What do you have to do? |
| 182 | Step 3: write the interrupt service function. When the interrupt triggers, it is entered | kept | What do you have to do? and Making room in the table |
| 182 | Handler names are fixed; see startup_stm32f10x_hd.s. The startup file only supplies the name, we write what it does | kept | What do you have to do? and Making room in the table |
| 182 | Handlers can go in stm32f10x_it.c or in your own application files; we usually put them in the application | moved | 9: stm32f10x_it.c |
| 182 | Warning (printed in red): do not rename handlers at will, because the names are fixed in the startup file. To rename one you must also change it in the startup file | kept | What do you have to do? |
| 182 | Figure: screenshot of startup_stm32f10x_hd.s vector table (lines 62 to 90): initial stack pointer, core handlers from Reset_Handler to SysTick_Handler, then WWDG, PVD, TAMPER, RTC, FLASH, RCC and EXTI0 to EXTI4 handlers | kept | Making room in the table |
| 183 | Homework 1: in an earlier library project, read misc.c, misc.h, core_cm3.h and startup_stm32f10x_hd.s and match them against the functions and structures of this chapter | kept | Your turn |
