# Coverage: chapter 31

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 341 | Chapter 31 is called "DAC digital to analogue conversion experiment" | kept | The title and the introduction |
| 341 | Earlier chapters covered the ADC; this one covers the DAC | kept | The title and the introduction |
| 341 | Goal: use the KEY_UP and KEY1 buttons to control the DAC1 output voltage, print the voltage on the serial port, and blink DS0 | kept | Set it up and Say a number |
| 341 | Reading: the STM32F10x Reference Manual (Chinese), chapter 12 (DAC), above all the register descriptions | kept | Linked from the tip of DAC |
| 341 | Chapter map: 31.1 introduction, 31.2 configuration steps, 31.3 hardware design, 31.4 software design, 31.5 results | dropped | Our page has its own contents list |
| 342 | A DAC (digital to analogue converter) turns digital signals into analogue ones, the opposite of an ADC | kept | The introduction, with a song |
| 342 | Signal chain: sensor signals become voltages, the ADC turns them into numbers for the computer to store and process, and the DAC outputs an analogue voltage that often drives actuators so people can perceive it; audio recording and playback is an example | kept | The introduction, with a song |
| 342 | The STM32F1 DAC is a 12-bit voltage output converter, usable in 8-bit or 12-bit mode, and with DMA | kept | Adding up halves and Say a number |
| 342 | In 12-bit mode data can be left or right aligned; in 8-bit mode only right aligned | kept | Adding up halves and Say a number |
| 342 | There are two output channels, each with its own converter; in dual mode they convert independently, or together when grouped for a synchronous update | kept | Adding up halves |
| 342 | An input reference pin VREF+ (shared with the ADC) can improve the precision of the result | kept | Two friends with the same wrong ruler |
| 342 | Feature list: 2 converters, one output channel each | kept | Adding up halves and Say a number |
| 342 | Feature list: 8-bit or 12-bit monotonic output | kept | Adding up halves and Say a number |
| 342 | Feature list: left or right alignment in 12-bit mode | kept | Adding up halves and Say a number |
| 342 | Feature list: synchronised update | kept | Adding up halves |
| 342 | Feature list: noise wave generation | kept | sleepy cauliflower |
| 342 | Feature list: triangle wave generation | kept | sleepy cauliflower |
| 342 | Feature list: dual channel conversion, simultaneous or separate | kept | Adding up halves |
| 342 | Feature list: DMA on each channel | moved | 33: DMA |
| 342 | Feature list: external trigger for conversion | kept | Set it up |
| 342 | Feature list: input reference voltage VREF+ | kept | Two friends with the same wrong ruler |
| 343 | The DAC's features come from its internal structure, so study the block diagram (also section 12.3 of the reference manual) | dropped | We explain what the DAC does, not the drawing of its inside |
| 343 | Figure: DAC block diagram with red boxes 1 to 4. Triggers SWTRIGx, TIM2, 4, 5, 6, 7, 8 TRGO and EXTI_9 into a selector (TSELx[2:0]); DHRx (12 bits) into control logic (LFSRx, triangle, TENx, MAMPx, WAVENx, DMAENx, DMA request), then DORx, then the converter; VDDA, VSSA, VREF+ inputs; DAC_OUTx output | dropped | We explain what the DAC does, not the drawing of its inside |
| 343 | The diagram is divided into "5" sub-blocks, introduced in order (only 4 follow) | dropped | We explain what the DAC does, not the drawing of its inside |
| 343 | Block 1: VDDA and VSSA power the DAC, VREF+ is its reference; the board ties VREF+ to VDDA, so the reference range is 0 to 3.3 V | kept | Two friends with the same wrong ruler |
| 343 | Block 2: the output is controlled by DORx, which cannot be written directly; data goes through DHRx | dropped | A detail of the registers, the library takes care of it |
| 343 | With no hardware trigger (TENx = 0 in DAC_CR), DAC_DHRx is copied to DAC_DORx automatically after one APB1 clock cycle | dropped | A detail of the registers, the library takes care of it |
| 343 | With a hardware trigger (TENx = 1), the copy happens three APB1 clock cycles after the trigger | dropped | A detail of the registers, the library takes care of it |
| 343 | After DORx is loaded, the analogue voltage is valid after tSETTLING, which depends on supply voltage and output load | kept | Say a number |
| 343 | Datasheet figure for the STM32F103ZET6: typical 3 us, maximum 4 us, so the fastest conversion rate is about 250K | kept | Say a number |
| 344 | This chapter uses no hardware trigger (TENx = 0); figure: timing diagram (APB1_CLK, DHR = 0x1AC, DOR = 0x1AC one cycle later, then tSETTLING before the voltage appears on DAC_OUT) | dropped | A detail of the registers, the library takes care of it |
| 344 | DHRx holds the data to output; three cases for a single channel x | dropped | A detail of the registers, the library takes care of it |
| 344 | Case 1, 8-bit right aligned: write DAC_DHR8Rx[7:0] (stored in DHRx[11:4]) | dropped | A detail of the registers, the library takes care of it |
| 344 | Case 2, 12-bit left aligned: write DAC_DHR12Lx[15:4] (stored in DHRx[11:0]) | dropped | A detail of the registers, the library takes care of it |
| 344 | Case 3, 12-bit right aligned: write DAC_DHR12Rx[11:0] (stored in DHRx[11:0]) | dropped | A detail of the registers, the library takes care of it |
| 344 | This chapter uses channel 1 only, 12-bit right aligned (case 3) | kept | Say a number |
| 344 | Each channel has DMA; two DMA channels serve the DAC requests | moved | 33: DMA |
| 344 | With DMAENx = 1, an external trigger (not a software trigger) produces a DMA request, and DHRx is then copied to DORx | moved | 33: DMA |
| 344 | In dual mode both DMAENx bits give two requests; set only one if one is enough, so both channels can be run with one request and one DMA channel | moved | 33: DMA |
| 344 | DAC DMA requests are not queued: a second trigger before the first is acknowledged gives no new request, sets the DMA underrun flag DMAUDRx in DAC_SR, disables DMA transfer, and the channel keeps converting old data | dropped | Only other chips have this warning (see errata) |
| 344 | Recovery from underrun: write 1 to clear DMAUDRx, clear the DMAEN bit of the DMA stream, reinitialise DMA and DAC, and lower the trigger rate or the DMA load | dropped | Only other chips have this warning (see errata) |
| 345 | Then enable DMA transfer and the conversion trigger again to continue | dropped | Only other chips have this warning (see errata) |
| 345 | With DMAUDRIEx set in DAC_CR an underrun also raises an interrupt; DMA is not used in this chapter, so leave these bits at 0 | dropped | Only other chips have this warning (see errata) |
| 345 | Block 3, trigger selection: with TENx = 1 an external event (timer, external interrupt line) triggers conversion; TSELx[2:0] picks one of 8 events | kept | Set it up, in one sentence |
| 345 | Figure: trigger table. 000 TIM6, 001 TIM8, 010 TIM7, 011 TIM5, 100 TIM2, 101 TIM4 TRGO, 110 EXTI line 9 (external pin), 111 SWTRIG (software) | dropped | A detail of the registers, the library takes care of it |
| 345 | On a rising edge of the selected timer TRGO or EXTI line 9, the last value in DHRx moves to DORx; DORx updates three APB1 cycles after the trigger | dropped | A detail of the registers, the library takes care of it |
| 345 | With software trigger, setting SWTRIG starts the conversion; DHRx reaches DORx in one APB1 cycle and hardware then clears SWTRIG | dropped | A detail of the registers, the library takes care of it |
| 345 | Block 4, output: DAC1_OUT is PA4 and DAC2_OUT is PA5 | kept | Adding up halves |
| 345 | Set ENx in DAC_CR to switch a channel on; it is really enabled after the startup time tWAKEUP | dropped | Too short to notice in our program |
| 345 | Once channel x is enabled, its pin (PA4 or PA5) is connected to the converter automatically | kept | Set it up |
| 345 | To avoid parasitic current, first configure PA4 or PA5 as analogue input (AIN) | kept | Set it up |
| 345 | The output is linear from 0 to VREF+ | kept | Adding up halves |
| 345 | Figure (formula) for 12-bit mode: DACoutput = VREF x DOR / 4095 | kept | Adding up halves |
| 346 | Two built-in output buffers can lower the output impedance and drive external loads without an external op amp; each is switched with BOFFx in DAC_CR | kept | The helper that can't reach the floor, and measured |
| 346 | Warning: the STM32F1 buffer is poor: with it on the drive is stronger but the output cannot reach 0, a serious problem, so normally leave the buffer off (BOFFx = 1) | kept | The helper that can't reach the floor, and measured |
| 346 | The DAC can also make noise and triangle waves; variable amplitude pseudo noise uses an LFSR (linear feedback shift register) | kept | sleepy cauliflower |
| 346 | WAVEx[1:0] = 01 selects noise; the LFSR preload is 0xAAA and it updates three APB1 cycles after each trigger by a set algorithm | dropped | We only tell that noise exists |
| 346 | The LFSR value, partly or fully masked by MAMPx[3:0], is added to DHRx without overflow and stored in DORx | dropped | We only tell that noise exists |
| 346 | If the LFSR is 0x0000 a 1 is injected (anti lock-up); clearing WAVEx[1:0] stops the noise; noise needs TENx = 1 | dropped | We only tell that noise exists |
| 346 | WAVEx[1:0] = 10 selects a triangle wave, with amplitude set by MAMPx[3:0] | kept | sleepy cauliflower, without the registers |
| 346 | Three APB1 cycles after each trigger a counter steps; its value is added to DHRx without overflow and stored in DORx | kept | sleepy cauliflower, without the registers |
| 346 | The counter counts up to the amplitude set in MAMPx, then down to 0, and repeats; clearing WAVEx[1:0] stops it | kept | sleepy cauliflower, without the registers |
| 346 | Triangle waves need TENx = 1; MAMPx must be set before the DAC is enabled or it cannot be changed | dropped | We only tell that the triangle exists |
| 346 | This chapter uses neither wave, so those bits can be cleared | kept | Set it up |
| 346 | The DAC registers are not described for lack of space; see section 12.5 of the reference manual, and skip it for now if unclear since the library is used | kept | Linked from the tip of DAC |
| 347 | Configuration with library functions; the DAC functions are in stm32f10x_dac.c and stm32f10x_dac.h | kept | Set it up |
| 347 | Step 1: enable the port and DAC clocks and set the pin as analogue input | kept | Set it up |
| 347 | The two channels are on PA4 and PA5, as the chip datasheet shows; enable GPIOA and the DAC clock (the DAC is clocked from APB1) | kept | Set it up |
| 347 | Note: although the pin is configured as an input, enabling DACx connects it to the DAC analogue output | kept | Set it up |
| 347 | Figure: datasheet pin table extract for PA4 (ADC12_IN4 / DAC_OUT1) and PA5 (ADC12_IN5 / DAC_OUT2), with their other functions | kept | Adding up halves, without the table |
| 347 | Code: enable the GPIOA (APB2) and DAC (APB1) clocks | kept | Set it up |
| 347 | Code: PA4 as GPIO_Mode_AIN with GPIO_Init | kept | Set it up |
| 347 | Step 2: initialise the DAC: channel 1, buffer off, no trigger, no wave generator, through DAC_Init(DAC_Channel, DAC_InitStruct) | kept | Set it up |
| 348 | DAC_Init takes the channel (for example DAC_Channel_1) and a pointer to a DAC_InitTypeDef structure | kept | Set it up |
| 348 | Code listing: DAC_InitTypeDef with DAC_Trigger, DAC_WaveGeneration, DAC_LFSRUnmask_TriangleAmplitude and DAC_OutputBuffer | kept | Set it up |
| 348 | DAC_Trigger: whether to use a trigger; choices are timers, EXTI line 9, software or none, defined in stm32f10x_dac.h | kept | Set it up |
| 348 | Figure: screenshot of the header's trigger names: DAC_Trigger_None, T2, T4, T5, T6, T7, T8_TRGO, Ext_IT9, Software | kept | Set it up |
| 348 | Example: no trigger, so DAC_Trigger_None | kept | Set it up |
| 348 | DAC_WaveGeneration: whether to generate a waveform | kept | Set it up |
| 348 | Figure: screenshot of the header's wave names: DAC_WaveGeneration_None, Noise, Triangle | kept | Set it up |
| 348 | Example: no waveform, so DAC_WaveGeneration_None | kept | Set it up |
| 348 | DAC_LFSRUnmask_TriangleAmplitude: mask or amplitude choice, only used with the wave generator; normally set to 0, DAC_LFSRUnmask_Bit0; other values are in the header | kept | Set it up |
| 348 | DAC_OutputBuffer: normally not used, so DAC_OutputBuffer_Disable; DAC_OutputBuffer_Enable turns it on (pages 348 to 349) | kept | The helper that can't reach the floor and Set it up |
| 349 | Code listing: channel 1 configuration (trigger none, TEN1 = 0; no wave; unmask bit 0; buffer disabled, BOFF1 = 1; DAC_Init) | kept | Set it up |
| 349 | Step 3: enable the channel with DAC_Cmd(DAC_Channel, NewState) | kept | Set it up |
| 349 | Code: DAC_Cmd(DAC_Channel_1, ENABLE); | kept | Set it up |
| 349 | Step 4: set the output value; after "the previous 4 steps" the DAC can work; writing DHR12R1 (12-bit right aligned) gives different voltages on PA4 | kept | Say a number |
| 349 | Code: DAC_SetChannel1Data(DAC_Align_12b_R, 0); | kept | Say a number |
| 349 | First parameter is the alignment: DAC_Align_12b_R, DAC_Align_12b_L or DAC_Align_8b_R | kept | Say a number |
| 349 | Second parameter is the DAC input value, usually 0 at initialisation | kept | Say a number |
| 349 | DAC_GetDataOutputValue(DAC_Channel) reads the last converted value of DAC_Channel_1 or DAC_Channel_2 | dropped | We measure the real voltage instead |
| 349 | With these steps done the channel outputs an analogue voltage | kept | Say a number |
| 350 | Hardware used: DS0 LED, KEY_UP and KEY1 buttons, serial port 1, DAC channel 1 | kept | Set it up and Say a number |
| 350 | DS0, buttons and serial port circuits were covered earlier; DAC channel 1 is inside the chip, on pin PA4 | kept | Set it up and Say a number |
| 350 | Figure: "ADC" schematic. Potentiometer AD1 (103) between VCC3.3 and GND with wiper R_ADC; 5-pin header J8 (CON1*5) with R_ADC, STM_ADC, STM_ADC, P_TOUCH, STM_DAC | moved | 28: Where can it look? |
| 350 | Figure: chip pin extract: pin 40, PA4, carries STM_DAC (the same line is also labelled W_KEY) | kept | Adding up halves |
| 350 | Tip: to measure the DAC output with the ADC, join STM_DAC (silk "DAC") to STM_ADC (silk "ADC") with a wire | kept | Your turn; the program doesn't need the wire |
| 350 | Figure: board photo of the AD/DA area with J8 pins DAC and ADC boxed | kept | Your turn; the program doesn't need the wire |
| 350 | DS0 shows the system state, KEY_UP raises the DAC value, KEY1 lowers it, and the output voltage is printed on serial port 1 | kept | Set it up and Say a number |
| 351 | Software goal restated: buttons control the DAC1 voltage, the voltage is printed, DS0 blinks | kept | Set it up and Say a number |
| 351 | Program outline: (1) initialise DAC channel 1, (2) write main | kept | Set it up and Say a number |
| 351 | Open the project "4 experiment programs / 1 basic experiments / 23 DAC"; the APP group gains dac.c (the driver) and StdPeriph_Driver gains stm32f10x_dac.c | dropped | We use our own projects |
| 351 | Any use of the DAC needs stm32f10x_dac.c added and its header path included | kept | Say a number |
| 351 | Only the important functions are analysed; see the rest in the project | dropped | We show every new file |
| 351 | Code listing: DAC1_Init() (section 31.4.1), pages 351 to 352 | kept | Set it up |
| 351 | Code: enable the GPIOA and DAC clocks; PA4 with GPIO_Speed_50MHz and analogue input mode | kept | Set it up |
| 352 | Code: no trigger, no wave, unmask bit 0, buffer disabled, DAC_Init, set 0 with 12-bit right alignment, then DAC_Cmd enable | kept | Set it up |
| 352 | Explanation of DAC1_Init: clocks, PA4 as analogue input, fill the structure, enable channel 1; the initial value is set to 0 | kept | Set it up |
| 352 | If you can use DAC channel 1, channel 2 is similar | kept | Adding up halves |
| 352 | Code listing: main program (section 31.4.2), pages 352 to 354 | kept | Say a number |
| 353 | Code: initialise SysTick (72), priority group 2, LED, USART1 at 115200, buttons and DAC1 | kept | Say a number |
| 353 | Code: KEY_UP adds 400 to the value; from 4000 upwards it is set to 4095; then write it to the DAC | kept | Say a number |
| 353 | Code: KEY1 subtracts 400; at 0 or below it is set to 0; then write it to the DAC | kept | Say a number |
| 353 | Code: loop with 10 ms delay; toggle LED1 every 20 passes | kept | Say a number, the LED blinks at each press |
| 354 | Code: every 50 passes read the DAC output value, voltage = value x 3.3 / 4096, print "DAC output voltage: x.xx V" | kept | Say a number |
| 354 | Explanation: the loop scans the buttons; KEY_UP raises and KEY1 lowers the DAC1 input value | kept | Say a number |
| 354 | Every 500 ms DAC_GetDataOutputValue reads the last value, the formula gives the voltage and printf prints it; DS0 blinks at 200 ms intervals | kept | Say a number |
| 354 | Result: DS0 blinks, the PA4 voltage is printed, KEY_UP raises it and KEY1 lowers it | kept | Say a number |
| 354 | Tip: to see the output open the serial terminal at "5 development tools / 4 common software / serial debug assistant" | moved | 21: Your board says hello |
| 354 | Warning: USB cable from the computer to the USB download port of the USB to serial module, with the P4 jumper caps fitted on the "USB to TTL and power" module | moved | 21: Your board says hello |
| 355 | Figure: serial terminal screenshot showing 0.00 V, then 0.64 V, 1.29 V and 1.93 V | kept | Say a number, with our own numbers |
| 355 | Tip: measure DAC or PA4 with a multimeter on the voltage range and compare with the printed value; the precision is quite good | kept | Two friends with the same wrong ruler |
| 355 | Warning: if the output never reaches 3.3 V, your supply may not be a true 3.3 V | kept | Two friends with the same wrong ruler |
| 355 | The output range depends on VREF+, which the board ties to VDDA (3.3 V), so an unstable supply can give a small error | kept | Two friends with the same wrong ruler |
| 355 | Figure: board photo of the measuring points: header pin PA4 and the J8 pin marked DAC | kept | Two friends with the same wrong ruler, in words |
| 355 | Homework 1: measure the DAC1 output with ADC1_IN1 and print it on the serial port | kept | Your turn |
| 355 | Homework hint: combine the ADC experiment program (written "ADC digital to analogue") with this one, and join ADC and DAC on the header with a wire | kept | Your turn |
| 356 | Figure: board photo of J8 with the DAC and ADC pins boxed | kept | Your turn, in words |
