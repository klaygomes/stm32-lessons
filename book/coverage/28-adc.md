# Coverage: chapter 28

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 306 | Chapter 28 is called "ADC analog-to-digital conversion experiment" | kept | Title and opening |
| 306 | Goal: sample an external voltage on ADC1 channel 1, print the AD value and the voltage on the serial port, DS0 blinks to show the system runs | kept | Title and opening |
| 306 | Reading to refer to: "STM32F10x Reference Manual (Chinese)", chapter 11 (ADC), especially the registers | kept | The tip for ADC links to the manual |
| 306 | Chapter map: 28.1 the ADC, 28.2 configuration steps, 28.3 hardware, 28.4 software, 28.5 result | dropped | The sidebar shows the sections |
| 307 | Section 28.1.1: an ADC turns an analog signal into a digital one | kept | Opening and Guess my number |
| 307 | Three main conversion principles: successive approximation, dual slope, voltage-to-frequency. The STM32F1 uses successive approximation | kept | Opening and Guess my number |
| 307 | The STM32F103 series generally has 3 ADCs, usable independently or in dual/triple mode (higher sample rate) | kept | Where can it look? and Setting it up |
| 307 | 12-bit successive approximation, up to 18 multiplexed channels: 16 external, 2 internal | kept | Where can it look? and Setting it up |
| 307 | Conversions can be single, continuous, scan or discontinuous | kept | Setting it up, the form |
| 307 | The result is stored left or right aligned in a 16-bit data register | kept | Setting it up, the form |
| 307 | The analog watchdog detects the input going above or below user thresholds | kept | Take a measurement, sleepy cauliflower |
| 307 | Feature list: 12-bit resolution | kept | Guess my number |
| 307 | Feature list: interrupt at end of conversion, end of injected conversion and analog watchdog event | kept | Take a measurement, sleepy cauliflower |
| 307 | Feature list: single and continuous conversion | kept | Setting it up |
| 307 | Feature list: scan mode from channel 0 to channel n | kept | Setting it up |
| 307 | Feature list: self-calibration | kept | Setting it up |
| 307 | Feature list: data alignment with built-in data coherency | kept | Setting it up, DataAlign |
| 307 | Feature list: sampling time programmable per channel | kept | Don't be in too much of a hurry |
| 307 | Feature list: external trigger option for regular and injected conversions | kept | Setting it up |
| 307 | Feature list: discontinuous mode | dropped | Never needed in this course |
| 307 | Feature list: dual mode (devices with 2 or more ADCs) | kept | Setting it up, the ADCs as a team |
| 307 | Conversion time, STM32F103: 1 us at 56 MHz (1.17 us at 72 MHz) | kept | Guess my number and Before you go on |
| 307 | Conversion time, STM32F101: 1 us at 28 MHz (1.55 us at 36 MHz) | dropped | Other chips |
| 307 | Conversion time, STM32F102 USB: 1.2 us at 48 MHz | dropped | Other chips |
| 308 | Conversion time, STM32F105 and F107: 1 us at 56 MHz (1.17 us at 72 MHz) | dropped | Other chips |
| 308 | Feature list: ADC supply 2.4 V to 3.6 V | dropped | Our board gives it 3.3 V |
| 308 | Feature list: input range VREF- <= VIN <= VREF+ | kept | Where can it look? |
| 308 | Feature list: DMA request during regular channel conversion | moved | 33: DMA |
| 308 | Section 28.1.2: the features come from the internal structure; see the block diagram (also reference manual, chapter 11, functional description) | dropped | We tell the way of one measurement instead of the drawing, see What we changed |
| 309 | Figure, ADC block diagram with 7 red numbered boxes: 1 reference and supply pins (VREF+, VREF-, VDDA, VSSA); 2 input pins ADCx_IN0 to IN15; 3 injected (up to 4) and regular (up to 16) channels; 5 ADCCLK from the ADC prescaler; 6 injected (4 x 16 bits) and regular (16 bits) data registers, DMA request; 7 EOC/JEOC/AWD flags and enables, analog watchdog thresholds (12 bits), interrupt to NVIC; also GPIO ports, analog multiplexer, temperature sensor, VREFINT | dropped | We tell the way of one measurement instead of the drawing, see What we changed |
| 309 | Figure (continued, box 4): trigger sources for ADC1/ADC2 regular and injected groups (timer events, EXTI_11, EXTI_15, TIM8 with remap bits, EXTSEL, JEXTSEL, EXTTRIG, JEXTTRIG) and the separate list for ADC3 | dropped | We tell the way of one measurement instead of the drawing, see What we changed |
| 309 | The diagram is split into 7 parts, introduced in order | dropped | We tell the way of one measurement instead of the drawing, see What we changed |
| 309 | Part 1, voltage pins: input range VREF- <= VIN <= VREF+, set by the four pins VREF-, VREF+, VDDA, VSSA | kept | Where can it look? and Is your 3.3 V really 3.3 V? |
| 309 | Usually VSSA and VREF- go to ground and VREF+ and VDDA to 3.3 V, so the range is 0 to 3.3 V; that is the case on this board | kept | Where can it look? and Is your 3.3 V really 3.3 V? |
| 309 | To measure negative or higher voltages, add an external conditioning circuit that shifts or divides them into 0 to 3.3 V | kept | Where can it look?, the warning |
| 309 | Warning (red): never connect more than 3.3 V directly to an ADC pin, the chip may burn | kept | Where can it look?, the warning |
| 309 | Part 2, input channels: up to 18; the 16 external ones are ADCx_IN0, IN1 ... "IN5" (x = 1/2/3, the ADC number) | kept | Where can it look? |
| 309 | The 16 channels map to different I/O pins: look them up in the datasheet, the figure, or the board's chip schematic | kept | Where can it look? |
| 309 | ADC1 has 2 internal channels: 16 is the internal temperature sensor, 17 the internal reference VREFINT | kept | Where can it look? and Is your 3.3 V really 3.3 V? |
| 309 | ADC2 and ADC3 channels 16 and 17 are connected to internal VSS | dropped | We only use the first ADC |
| 310 | Figure, channel to pin table. ADC1 and ADC2: ch0-7 = PA0-PA7, ch8-9 = PB0-PB1, ch10-15 = PC0-PC5. ADC3: ch0-3 = PA0-PA3, ch4-8 = PF6-PF10, ch9 empty, ch10-13 = PC0-PC3, ch14-15 empty. ADC1 ch16 temperature sensor, ch17 internal reference "VREF" | kept | Where can it look?, in words, for the first ADC |
| 310 | Part 3, conversion order: the 16 external channels can form 2 groups, regular (up to 16) and injected (up to 4) | kept | Take a measurement, sleepy cauliflower |
| 310 | Regular group: the well-behaved one, like the normally running program; usually this is what we use | kept | Take a measurement, sleepy cauliflower |
| 310 | Injected group: pushes in like an interrupt; if it arrives during a regular conversion, the injected ones are converted first, then the regular sequence resumes | kept | Take a measurement, sleepy cauliflower |
| 310 | Each group has a sequence that can use any channel in any order; example: IN3, IN8, IN2, IN2, IN0, IN2, IN2, IN15 | kept | Take a measurement, the list |
| 310 | Regular sequence registers: SQR3, SQR2, SQR1 | dropped | The library takes care of the registers |
| 310 | SQR3 holds conversions 1 to 6 (SQ1[4:0] to SQ6[4:0]); example: for channel 3 first, write 3 to SQ1 | dropped | The library takes care of the registers |
| 310 | SQR2 holds conversions 7 to 12 (SQ7 to SQ12); example: for channel 1 eighth, write 1 to SQ8 | dropped | The library takes care of the registers |
| 311 | SQR1 holds conversions 13 to 16 (SQ13 to SQ16); example given: for channel 6 tenth, write 6 to SQ10 | dropped | The library takes care of the registers |
| 311 | The number of regular conversions is set by L[3:0] in SQR1, at most 16 | dropped | The library takes care of the registers |
| 311 | Injected sequence has one register, JSQR, up to 4 channels, count set by JL "[2:0]" | dropped | The library takes care of the registers |
| 311 | JL = 3 (4 conversions): order JSQ1, JSQ2, JSQ3, JSQ4 | dropped | The library takes care of the registers |
| 311 | JL = 2 (3 conversions): order JSQ2, JSQ3, JSQ4 | dropped | The library takes care of the registers |
| 311 | JL = 1 (2 conversions): order JSQ3, JSQ4 | dropped | The library takes care of the registers |
| 311 | JL = 0 (1 conversion): only JSQ4 | dropped | The library takes care of the registers |
| 311 | Changing SQRx or JSQR during a conversion resets it and sends a new start pulse for the new group | dropped | The library takes care of the registers |
| 311 | Part 4, triggers: to start a conversion, set ADON in ADC_CR2 to 1 (enabling the ADC) | kept | Setting it up, without the registers |
| 311 | External events can also trigger; EXTSEL[2:0] picks the regular trigger, JEXTSEL[2:0] the injected one, in ADC_CR2 | kept | Setting it up, without the registers |
| 311 | The chosen trigger is activated by EXTTRIG and JEXTTRIG in ADC_CR2 | kept | Setting it up, without the registers |
| 311 | EXTEN[1:0] and JEXTEN[1:0] set the trigger polarity: disabled, rising, falling, both edges | dropped | Not true for this chip, see errata |
| 311 | Part 5, ADC clock: ADCCLK comes from APB2 through a divider, 14 MHz maximum | kept | Setting it up |
| 311 | Divider set by ADCPRE[1:0], bits 15:14 of RCC_CFGR: 2, 4, 6 or 8; there is no divide by 1 | kept | Setting it up |
| 312 | APB2 is 72 MHz, so the divider is usually 6, giving 12 MHz | kept | Setting it up |
| 312 | Sampling takes a number of ADCCLK cycles set by SMP[2:0] in ADC_SMPR1 and SMPR2 | kept | Don't be in too much of a hurry |
| 312 | SMPR2 covers channels 0 to 9, SMPR1 channels 10 to 17; each channel can have its own sampling time | dropped | The library takes care of the registers |
| 312 | The shortest sampling time is 1.5 cycles, for the fastest sampling; a cycle is 1/ADCCLK | kept | Don't be in too much of a hurry |
| 312 | Formula: Tconv = sampling time + 12.5 cycles | kept | Before you go on |
| 312 | At 14 MHz with 1.5 cycles: 14 cycles = 1 us | kept | Before you go on |
| 312 | With the prescaler the highest usable clock is 12 MHz, so the shortest time is 1.17 us; "this is the most commonly used" | kept | Before you go on |
| 312 | Part 6, data registers: regular results in ADC_DR, injected results in JDRx | dropped | The library takes care of the registers |
| 312 | 12-bit result in a 16-bit register, so left or right alignment: left uses bits 4 to 15, right bits 0 to 11 | kept | Setting it up, DataAlign |
| 312 | Alignment is chosen by ALIGN, bit 11 of ADC_CR2 | dropped | The library takes care of the registers |
| 312 | The regular group has 16 channels but only one data register, so with several channels each result overwrites the previous one | moved | 33: DMA, for several channels at once |
| 312 | Read the data as soon as a conversion ends, or use DMA to move it to memory; DMA is the most common way | moved | 33: DMA, for several channels at once |
| 312 | Without DMA, follow progress through the status register ADC_SR | moved | 33: DMA, for several channels at once |
| 312 | The injected group has 4 channels and 4 data registers, so no overwriting | moved | 33: DMA, for several channels at once |
| 313 | Part 7, interrupts: the ADC can interrupt on the following events when enabled | kept | Take a measurement, sleepy cauliflower |
| 313 | End of regular conversion and end of injected conversion | kept | Take a measurement, sleepy cauliflower |
| 313 | Analog watchdog: interrupt when the voltage is below the low or above the high threshold, if enabled; thresholds in ADC_LTR and ADC_HTR | kept | Take a measurement, sleepy cauliflower |
| 313 | DMA request: after regular and injected conversions a DMA request can be raised, storing data in memory | moved | 33: DMA |
| 313 | Only ADC1 and ADC3 can generate DMA requests | moved | 33: DMA |
| 313 | See the DMA controller chapter of the reference manual; DMA is usually enabled when using the ADC | moved | 33: DMA |
| 313 | Conversion modes: single and continuous | kept | Setting it up |
| 313 | Single mode (CONT = 0): one conversion, started by SWSTART in ADC_CR2 (regular only) or an external trigger (regular or injected) | kept | Setting it up |
| 313 | For a regular channel: result goes to ADC_DR, EOC is set, an interrupt follows if EOCIE is set, then the ADC stops until started again | kept | Setting it up |
| 313 | Continuous mode (CONT = 1): a new conversion starts right after the last; started by external trigger or SWSTART (regular only) | kept | Setting it up |
| 313 | Injected channels cannot be converted continuously, except when set to follow the regular ones automatically (JAUTO) | dropped | We only tell that injected channels exist |
| 313 | This chapter uses single conversion on the regular group | kept | Setting it up |
| 313 | For reasons of space the registers are not described; see the reference manual, chapter 11. Skip if hard, since we use library functions | dropped | The tip leads to the chapter in the manual |
| 314 | Section 28.2: configuring the ADC with the library; functions are in stm32f10x_adc.c and .h | kept | Turn the knob |
| 314 | Step 1: clocks and analog input. Each external channel has a pin; ADC1_IN1 is PA1 on the STM32F103ZET6, so enable GPIOA and ADC1 clocks | kept | Setting it up |
| 314 | Code: RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA\\|RCC_APB2Periph_ADC1,ENABLE); | kept | Setting it up |
| 314 | Code: GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AN; (analog input); GPIO set-up was covered before | kept | Setting it up |
| 314 | Step 2: set the ADC divider in RCC_CFGR; ADCCLK must not exceed 14 MHz; divide by 6, 72/6 = 12 MHz | kept | Setting it up |
| 314 | Code: RCC_ADCCLKConfig(RCC_PCLK2_Div6); | kept | Setting it up |
| 314 | Step 3: set mode, trigger, alignment and sequence with ADC_Init(ADCx, &struct); first argument picks the ADC, second is an ADC_InitTypeDef | kept | Setting it up |
| 314 | Code listing (continues on 315): the ADC_InitTypeDef structure | kept | Setting it up |
| 315 | ADC_Mode: independent or dual (many dual sub-modes), set by DUALMOD in ADC_CR1 | kept | Setting it up |
| 315 | ADC_ScanConvMode: DISABLE for one channel, ENABLE for several | kept | Setting it up |
| 315 | ADC_ContinuousConvMode: ENABLE continuous; DISABLE single, stops after one conversion and must be restarted | kept | Setting it up |
| 315 | ADC_ExternalTrigConv: many external triggers; we usually start by software, so this member "need not be configured" | kept | Setting it up |
| 315 | ADC_DataAlign: ADC_DataAlign_Right or ADC_DataAlign_Left | kept | Setting it up |
| 315 | ADC_NbrOfChannel: number of channels converted; which and in what order is set in the regular or injected sequence registers | kept | Setting it up |
| 315 | Code listing: ADC initialisation used in this experiment (independent, no scan, no continuous, ExternalTrigConv_None, right aligned, 1 channel) | kept | Setting it up |
| 315 | Step 4: enable and calibrate the ADC | kept | Setting it up |
| 316 | The ADC only works properly once enabled and calibrated | kept | Setting it up |
| 316 | Code: ADC_Cmd(ADC1, ENABLE); (prototype ADC_Cmd(ADCx, NewState)) | kept | Setting it up |
| 316 | Code: ADC_ResetCalibration(ADC1); resets the calibration | kept | Setting it up |
| 316 | Code: ADC_StartCalibration(ADC1); starts calibration | kept | Setting it up |
| 316 | Tip: after each calibration wait for it to finish, by reading the calibration status | kept | Setting it up |
| 316 | Code: while(ADC_GetResetCalibrationStatus(ADC1)); while(ADC_GetCalibrationStatus(ADC1)); | kept | Setting it up |
| 316 | Step 5: read a value: set channel, order and sampling time, start, wait for the end, read | kept | Take a measurement |
| 316 | ADC_RegularChannelConfig(ADCx, ADC_Channel, Rank, ADC_SampleTime): argument 1 the ADC, 2 the channel, 3 "the number of channels converted", 4 the sampling time | kept | Take a measurement |
| 316 | Example: ADC1_IN1 single conversion with 239.5 cycles: ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_239Cycles5); | kept | Take a measurement |
| 316 | We use a software trigger: ADC_SoftwareStartConvCmd(ADCx, NewState) | kept | Take a measurement |
| 317 | Code: ADC_SoftwareStartConvCmd(ADC1, ENABLE); | kept | Take a measurement |
| 317 | Read the result with ADC_GetConversionValue(ADC1) (returns uint16_t) | kept | Take a measurement |
| 317 | Status is read with ADC_GetFlagStatus(ADCx, ADC_FLAG) | kept | Take a measurement |
| 317 | Code: while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC)); waits for the end of conversion | kept | Take a measurement |
| 317 | After these steps the ADC can be used | kept | Turn the knob |
| 317 | Section 28.3, hardware used: DS0 LED, USART1, "ADC1_IN5", potentiometer | dropped | The original has the wrong channel here, see errata |
| 317 | "ADC_IN5" is an internal resource of the chip on pin PA1 | dropped | The original has the wrong channel here, see errata |
| 317 | A jumper connects STM_ADC (PA1) to the potentiometer (R_ADC); turning it changes the voltage, which the ADC measures | kept | Where can it look? |
| 317 | Tip (red): on the board's silkscreen STM_ADC is printed "ADC" and R_ADC is printed "RAD" | kept | Where can it look? |
| 318 | Figure, ADC schematic: potentiometer AD1 (103) between VCC3.3 and GND, wiper on R_ADC; J8 (CON1*5) with R_ADC, STM_ADC, STM_ADC, P_TOUCH, STM_DAC | kept | Where can it look? |
| 318 | Figure, pin extract: STM_ADC on PA1, pin 35 (PA1/USART2_RTS/ADC123_IN1/TIM5_CH2/TIM2_CH2) | kept | Where can it look? |
| 318 | DS0 shows the system runs; potentiometer AD1 sets 0 to 3.3 V | kept | Turn the knob |
| 318 | Warning: never connect more than 3.3 V directly to the ADC pin, the chip may burn | kept | Where can it look?, the warning |
| 318 | Turning the potentiometer changes the ADC1_IN1 voltage, printed on USART1 | kept | Turn the knob |
| 318 | Section 28.4, goal restated: sample on ADC1 channel 1, print value and voltage, DS0 blinks | kept | Turn the knob |
| 318 | Program outline: (1) initialise ADC1_IN1 and enable ADC1, (2) a function reading the value, (3) main | kept | Turn the knob |
| 318 | Open the project "20 ADC experiment"; APP group has adc.c, StdPeriph_Driver has stm32f10x_adc.c | dropped | Our own files |
| 318 | To use the ADC you must add stm32f10x_adc.c and the header path; only the important functions are analysed | kept | Setting it up and Turn the knob |
| 318 | Section 28.4.1: the ADC must be configured first | kept | Setting it up and Turn the knob |
| 319 | Code listing: ADCx_Init() (clocks, divide by 6, PA1 analog input, ADC_Init, ADC_Cmd, reset calibration and wait, calibrate and wait, software start) | kept | Setting it up |
| 319 | Code comment: divider 6, 72M/6 = 12M, the ADC maximum must not exceed 14M | kept | Setting it up |
| 320 | Explanation: enable GPIOA and ADC1 clocks, PA1 analog, fill the structure, enable ADC1 | kept | Setting it up |
| 320 | Tip: if you can use ADC1_IN1, all other channels work the same way | kept | Where can it look? |
| 320 | Section 28.4.2, code listing: Get_ADC_Value(ch, times): configure rank 1 with 239.5 cycles, then times x (software start, wait EOC, add, delay 5 ms), return the average | kept | Take a measurement |
| 320 | Code comment: a longer sampling time improves accuracy | kept | Take a measurement |
| 320 | ch is the channel; times the number of conversions, averaged to improve accuracy | kept | Take a measurement |
| 321 | The function configures the channel, starts conversions, waits, reads and returns the average; u16 is enough because the ADC is at most 12-bit | kept | Take a measurement |
| 321 | Section 28.4.3, code listing (continues on 322): main; SysTick, priority group, LED, USART1 115200, ADCx_Init; loop with u8 i, LED1 toggled when i%20==0 | kept | Turn the knob |
| 322 | Code listing, rest of main: when i%50==0, value = Get_ADC_Value(ADC_Channel_1,20), print it, vol = (float)value*(3.3/4096), print with %.2f; delay_ms(10) | kept | Turn the knob |
| 322 | Explanation: after initialisation, channel 1 is read every 500 ms | kept | Turn the knob |
| 322 | Why *(3.3/4096): the ADC is 12-bit, the maximum value is 2^12 = 4096, and VREF+ is 3.3 V | kept | Turn the knob and Guess my number |
| 322 | Tip: the result must be cast to float, otherwise the decimals are lost | kept | Can you spot the bug? |
| 322 | DS0 blinks at 200 ms intervals to show the system runs | kept | Turn the knob |
| 322 | Section 28.5, result: DS0 keeps blinking; turning the potentiometer changes the printed AD value and voltage | kept | Turn the knob |
| 322 | To see the output use the serial terminal in the "5 development tools" folder | moved | 21: Your board says hello |
| 322 | Precondition (red): USB cable to the USB-to-serial download port, jumpers on P4 of the "USB to TTL & power" block fitted | moved | 21: Your board says hello |
| 323 | Figure, board photo of the AD/DA area: potentiometer AD1, header J8 labelled DAC, P_T, ADC, ADC, RAD; a red frame marks ADC and RAD (where the jumper goes) | kept | Where can it look?, in words |
| 323 | Figure, serial terminal screenshot: AD values and voltages (1833 = 1.48V, 1840 = 1.48V, 1829 = 1.47V, 2553 = 2.06V, 2774 = 2.23V, 2785 = 2.24V, 2782 = 2.24V), 115200 baud | dropped | Nobody has turned our knob yet, so we show no numbers |
| 323 | Warning (red): if the standby program was downloaded before, downloading this one with the Prechin ARM emulator gives an alarm, because in low-power mode all peripheral clocks are off; reset first | moved | 27: Lullaby |
| 323 | Homework 1: sample several channels | dropped | Several channels are easier with DMA, see 33 |
| 323 | Homework hint: follow the initialisation steps and change the parameters; make sure the channel pins are not used by other chips or circuits, to avoid interference; input no higher than 3.3 V or the chip may burn | kept | Where can it look? |
