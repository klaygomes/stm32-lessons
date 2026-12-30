# Coverage: chapter 29

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 324 | Chapter 29 is called "Internal temperature sensor experiment" | kept | The title |
| 324 | Recap: the previous chapter covered analogue to digital conversion and showed that one internal ADC channel is wired to the chip's temperature sensor; this chapter studies that sensor | kept | The introduction |
| 324 | Goal: read the temperature from the chip's internal sensor, print it out, and blink the DS0 LED to show the system is running | kept | Read it |
| 324 | Reading: the previous ADC chapter, or the STM32F10x Reference Manual (Chinese), chapter 11 (ADC), section 11.10, above all the register descriptions | kept | Linked from the tips of the terms |
| 324 | Chapter map: 29.1 introduction to the sensor, 29.2 configuration steps, 29.3 hardware design, 29.4 software design, 29.5 results | dropped | Our page has its own contents list |
| 325 | The STM32F1 contains a temperature sensor that can measure the temperature of the CPU and its surroundings (TA) | kept | Why is it climbing?, corrected: it measures the chip, not the room |
| 325 | The sensor is connected to an internal input of ADC1, channel ADC1_IN16 | kept | Wake it up |
| 325 | ADC1 converts the sensor's output voltage into a digital value | kept | Wake it up |
| 325 | Supported temperature range: -40 to 125 degrees C; accuracy about plus or minus 1.5 degrees C | kept | A thermometer that speaks in volts and Would you trust it?, corrected: chips differ by much more than 1.5 degrees |
| 325 | Figure: block diagram. "Temperature sensor" gives VSENSE to ADCx_IN16 and "internal power block" gives VREFINT to ADCx_IN17, both gated by the TSVREFE control bit; ADC1 sends converted data to the address/data bus | kept | Wake it up, in words |
| 325 | Using the sensor is simple: initialise channel ADC1_IN16 and activate the internal temperature sensor channel | kept | Wake it up |
| 325 | ADC initialisation was explained in detail in the previous chapter and is not repeated; two things are specific to the temperature sensor | kept | Wake it up |
| 325 | Thing 1: the ADC internal channel must be activated first, with the TSVREFE bit (bit 23) of ADC_CCR. 1 enables the internal temperature sensor, otherwise it is off | kept | Wake it up, corrected: the bit is in ADC_CR2 |
| 325 | Thing 2: on the STM32F103ZET6 the sensor is fixed on ADC1_IN16, so after setting up ADC1 you only need to read channel 16 to get the sensor voltage, then calculate the temperature | kept | Wake it up |
| 325 | Formula: T (degrees C) = ((Vsense - V25) / Avg_Slope) + 25 | kept | A thermometer that speaks in volts, corrected: the sign was reversed |
| 325 | V25 is the value of Vsense at 25 degrees C (typical 1.43 V) | kept | A thermometer that speaks in volts |
| 325 | Avg_Slope is the average slope of the temperature against Vsense curve, in mV per degree C or uV per degree C (typical 4.3 mV per degree C) | kept | A thermometer that speaks in volts |
| 326 | With this formula the temperature measured by the internal sensor is easy to calculate | kept | A thermometer that speaks in volts |
| 326 | Configuration is done with library functions, which you need to know to write the program; the ADC functions are in stm32f10x_adc.c and stm32f10x_adc.h | moved | 28: Turn the knob |
| 326 | Step 1: initialise ADC1_IN16 as in the previous ADC chapter and switch on the internal temperature sensor | kept | Wake it up |
| 326 | Code: ADC_TempSensorVrefintCmd(ENABLE); (switches on the ADC's internal temperature sensor) | kept | Wake it up |
| 326 | Step 2: read the ADC1_IN16 value and turn it into a temperature with the formula; the method is the same as in the previous chapter | kept | Read it |
| 326 | Hardware used: DS0 LED, serial port 1, internal temperature sensor | kept | The introduction and Read it |
| 326 | The DS0 and serial port 1 circuits were covered earlier; the sensor is inside the chip, on channel ADC1_IN16 | kept | The introduction and Read it |
| 326 | Software goal restated: read the internal temperature, print it, blink DS0 | kept | Read it |
| 326 | Program outline: (1) initialise the sensor (ADC1_IN16, switch the sensor on), (2) write the temperature reading function, (3) write main | kept | The order of the sections |
| 327 | Open the project "4 experiment programs / 1 basic experiments / 21 internal temperature sensor" | dropped | We use our own projects |
| 327 | The APP group gains adc_temp.c (the sensor driver); the StdPeriph_Driver group gains stm32f10x_adc.c | kept | Wake it up and Read it |
| 327 | Any use of the ADC needs stm32f10x_adc.c added and its header path included | moved | 28: Turn the knob |
| 327 | Only the important functions are analysed; see the rest in the project | dropped | We show every new file |
| 327 | Code listing: ADC_Temp_Init() (section 29.4.1), pages 327 to 328 | kept | Wake it up |
| 327 | Code: enable the ADC1 clock; set the ADC clock to PCLK2 / 6 = 72 MHz / 6 = 12 MHz; switch on the temperature sensor | kept | Wake it up |
| 327 | Code: independent mode, no scan, no continuous conversion, no external trigger (software start), right alignment, 1 channel in the regular sequence | moved | 28: Setting it up |
| 328 | Code: ADC_Init, ADC_Cmd, reset calibration and wait, start calibration and wait, then ADC_SoftwareStartConvCmd | moved | 28: Setting it up |
| 328 | The function initialises ADC1_IN16 and calls ADC_TempSensorVrefintCmd to switch the sensor on; the rest is exactly as in the previous ADC chapter | kept | Wake it up |
| 328 | Code listing: Get_ADC_Temp_Value(ch, times) (section 29.4.2): converts a channel several times and returns the average, pages 328 to 329 | moved | 28: Take a measurement |
| 328 | Code comment: channel set with a sampling time of 239.5 cycles; a longer sampling time can improve accuracy | kept | Read it |
| 329 | Code: each loop starts a conversion, waits for end of conversion, adds the result and waits 5 ms; returns the sum divided by times | moved | 28: Take a measurement |
| 329 | Code listing: Get_Temperture(): returns the temperature in degrees C multiplied by 100 | kept | Read it, as a number with decimals |
| 329 | Code: average 10 readings of channel 16; voltage = value x 3.3 / 4096; temperature = (1.43 - voltage) / 0.0043 + 25; multiply by 100 and return as int | kept | Read it, as a number with decimals |
| 329 | Explanation: read ADC1_IN16, convert to a voltage, apply the formula, scale by 100; the return type is int because temperature can be positive or negative | kept | Read it, as a number with decimals |
| 329 | Code listing: main program (section 29.4.3), pages 329 to 330 | kept | Read it |
| 330 | Code: initialise SysTick (72), priority group 2, LED, USART1 at 115200 and the temperature sensor | kept | Read it |
| 330 | Code: loop with 10 ms delay; toggle LED1 every 20 passes; every 50 passes read the temperature, print "+" or "-" after "internal temperature:", then the value divided by 100 with two decimals and the degrees C unit | kept | Read it |
| 331 | Explanation: main reads the temperature every 500 ms, checks the sign and prints it; remember to divide by 100 | kept | Read it, printf handles the sign |
| 331 | DS0 blinks at 200 ms intervals to show the system is running | kept | Read it, every 500 ms |
| 331 | Result: after compiling and downloading, DS0 blinks and the serial port keeps printing temperatures | kept | Read it |
| 331 | Tip: to see the output open the serial terminal at "5 development tools / 4 common software / serial debug assistant" | moved | 21: Your board says hello |
| 331 | Warning: connect the USB cable between the computer and the USB download port of the board's USB to serial module, with the P4 jumper caps fitted on the "USB to TTL and power" module | moved | 21: Your board says hello |
| 331 | Figure: serial terminal screenshot (SSCOM, COM3 CH340, 115200 baud, DTR and RTS unticked) showing readings of +38.43, +38.10 and +38.43 degrees C | kept | Read it, with the numbers of our own board |
| 331 | Note on results: the chip heats up while working, so the internal sensor usually reads higher than the real temperature; that is why it is not used to measure room temperature | kept | Why is it climbing? |
| 332 | Homework: heading only, no task given | kept | Your turn, with our own tasks |
