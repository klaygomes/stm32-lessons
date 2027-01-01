# Coverage: chapter 30

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 333 | Chapter 30 is called "Light sensor experiment" | kept | The title, the introduction and Turn it around |
| 333 | This chapter uses the light sensor on the board; the ADC reads a voltage that follows the sensor's change in resistance, which shows how the ambient light changes | kept | The title, the introduction and Turn it around |
| 333 | Goal: sample the light sensor on ADC3 channel 6, turn the value into a light level 0 to 100 (0 darkest, 100 brightest), print it on serial port 1, and blink DS0 | kept | The title, the introduction and Turn it around |
| 333 | Reading: the earlier ADC chapter, or the STM32F10x Reference Manual (Chinese), chapter 11 (ADC), section 11.10, above all the register descriptions | kept | Linked from the tips of the terms |
| 333 | Chapter map: 30.1 introduction, 30.2 hardware design, 30.3 software design, 30.4 results | dropped | Our page has its own contents list |
| 334 | Light sensors are among the most common sensors, with many kinds: phototube, photomultiplier, photoresistor, phototransistor, solar cell, infrared sensor, ultraviolet sensor, fibre optic sensor, colour sensor, CCD and CMOS image sensors and others | kept | Find the light sensor, with the ones that readers know |
| 334 | They are among the most produced and widely used sensors, important in automatic control and in electrical measurement of non-electrical quantities | kept | The introduction, with street lamps and phones |
| 334 | A light sensor uses a light sensitive element to turn light into an electrical signal; it responds around visible wavelengths, including infrared and ultraviolet | kept | Find the light sensor |
| 334 | Light sensors can also be the detecting part of other sensors: any quantity that can be turned into a change of light can be measured | kept | Find the light sensor |
| 334 | The board carries a photodiode ("photoresistor" in brackets) as the light sensor, very sensitive to changes in light | kept | Find the light sensor, corrected: the photo shows a photoresistor |
| 334 | A photodiode (also called a photoelectric diode) is built like a normal semiconductor diode: its core is a light sensitive PN junction that conducts one way, so it is used with a reverse voltage | kept | Find the light sensor, in plain words |
| 334 | With no light there is only a tiny reverse saturation leakage current (dark current) and the diode is cut off | kept | Find the light sensor, in plain words |
| 334 | With light the reverse current rises greatly, forming a photocurrent that changes with the light intensity | kept | Find the light sensor, in plain words |
| 334 | Physics: light on the PN junction creates electron and hole pairs, raising the minority carrier density; they drift under the reverse voltage and raise the reverse current, so light changes the current in the circuit | kept | Find the light sensor, in plain words |
| 334 | A series resistor turns the current change into a voltage change, which the ADC reads to judge how strong the light is | kept | A button that light can press |
| 334 | This chapter reads the photodiode voltage with ADC3 channel 6 (PF8) and prints the light level on serial port 1; the ADC was already explained and is not repeated | kept | Why we need another ADC |
| 334 | Hardware used: DS0 LED, serial port 1 | kept | Turn it around and Why we need another ADC |
| 335 | Hardware used (continued): ADC3, light sensor | kept | Turn it around and Why we need another ADC |
| 335 | The DS0 and serial port 1 circuits were covered earlier; the ADC is inside the chip and needs only software | kept | Turn it around and Why we need another ADC |
| 335 | Figure: "Light_Sensor" schematic. LS1 (LSENS) has its anode to GND and cathode to a node; R27 47K goes from the node to VCC3.3; R26 1K goes from the node to the net LIGHT | kept | A button that light can press, as a diagram |
| 335 | Figure: chip pin extract. Pin 20, PF8 (ADC3_IN6 / FSMC_NIOWR), carries the net LIGHT | kept | A button that light can press, as a diagram |
| 335 | LS1 is the photodiode and R27 gives it its reverse voltage; as the light changes the voltage across LS1 changes, and it is read at LIGHT (PF8) with ADC3_IN6 | kept | A button that light can press, as a diagram |
| 335 | The stronger the light, the lower the voltage; the darker, the higher the voltage | kept | A button that light can press |
| 335 | Software goal restated: sample on ADC3 channel 6, convert to 0 to 100, print on serial port 1, blink DS0 | kept | Turn it around, with the right channel |
| 335 | Program outline: (1) initialise the light sensor (written as ADC3_IN16), (2) write the light level reading function, (3) write main | kept | Turn it around, with the right channel |
| 335 | ADC configuration was covered in the ADC chapter and is not repeated | kept | Why we need another ADC |
| 335 | Open the project "4 experiment programs / 1 basic experiments / 22 light sensor"; the APP group gains lsens.c (the driver) and StdPeriph_Driver gains stm32f10x_adc.c | kept | Why we need another ADC, with our own project |
| 335 | Any use of the ADC needs stm32f10x_adc.c added and its header path included | kept | Turn it around |
| 336 | Only the important functions are analysed; see the rest in the project | dropped | We show every new file |
| 336 | Code listing: Lsens_Init() (section 30.3.1), pages 336 to 337 | kept | Why we need another ADC |
| 336 | Code: enable the GPIOF and ADC3 clocks, then reset ADC3 and release the reset | kept | Why we need another ADC, without the extra reset: the chip has just started |
| 336 | Code: PF8 as analogue input; ADC_DeInit(ADC3) | kept | Why we need another ADC, without the extra reset: the chip has just started |
| 336 | Code: independent mode, single channel, single conversion, software start, right alignment, 1 regular channel | kept | Why we need another ADC |
| 336 | Code: ADC_Cmd(ADC3), reset calibration and wait, then start calibration and wait (pages 336 to 337) | kept | Why we need another ADC |
| 337 | The function initialises ADC3_IN6, almost the same way as in the ADC experiment | kept | Why we need another ADC |
| 337 | Code listing: Get_ADC3(ch) (section 30.3.2): sets the channel with 239.5 cycle sampling, starts a conversion, waits for end of conversion and returns the result | kept | Lamps are nervous |
| 337 | Code: LSENS_READ_TIMES is 10 (read this many times and average) | kept | Lamps are nervous |
| 337 | Code listing: Lsens_Get_Val(): returns 0 to 100, 0 darkest and 100 brightest; reads channel 6 ten times with 5 ms delays (pages 337 to 338) | kept | Lamps are nervous and Turn it around |
| 338 | Code: average the readings, cap at 4000, return 100 - (value / 40) | kept | Turn it around, with the whole range |
| 338 | Explanation: read ADC3_IN6, then simply scale it into a 0 to 100 light level, 0 darkest and 100 brightest | kept | Turn it around, with the whole range |
| 338 | Code listing: main program (section 30.3.3), pages 338 to 339 | kept | Turn it around |
| 338 | Code: initialise SysTick (72), priority group 2, LED, USART1 at 115200 and the light sensor | kept | Turn it around |
| 339 | Code: loop with 10 ms delay; toggle LED1 every 20 passes; every 50 passes print "light level: n" | kept | Turn it around |
| 339 | Explanation: the light level is read every 500 ms and printed on serial port 1; DS0 blinks at 200 ms intervals | kept | Turn it around |
| 339 | Result: after compiling and downloading, DS0 blinks and the serial port keeps printing light levels | kept | Turn it around |
| 339 | Tip: to see the output open the serial terminal at "5 development tools / 4 common software / serial debug assistant" | moved | 21: Your board says hello |
| 339 | Warning: USB cable from the computer to the USB download port of the USB to serial module, with the P4 jumper caps fitted on the "USB to TTL and power" module | moved | 21: Your board says hello |
| 340 | Figure: serial terminal screenshot (115200 baud) showing light levels 34, 34, 34, 32, 28, 23, 16, 32, 32 | kept | Turn it around, two of the numbers |
| 340 | Tip: shine a torch on the sensor to see the level change | kept | Turn it around |
| 340 | Figure: board photo showing the sensor position: footprint LS1 under the "Light" label, between the CAMERA/OLED header P5 and the TFTLCD header, with R27 and R26 below it | kept | Find the light sensor, on our board photo |
| 340 | Homework: heading only, no task given | kept | Your turn, with our own tasks |
