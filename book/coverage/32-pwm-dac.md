# Coverage: chapter 32

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 357 | Chapter 32 is called "PWM-DAC experiment" | kept | The title and the introduction |
| 357 | The last chapter used the two internal DACs; when two are not enough, PWM plus an RC filter adds more | kept | The title and the introduction |
| 357 | Goal: KEY_UP and KEY1 change the PWM and so the PWM-DAC voltage; ADC1_IN1 measures it; serial port 1 prints both the output voltage and the measured one; DS0 blinks | kept | Put the cap across |
| 357 | Suggested reading: the earlier PWM breathing light chapter and ADC chapter (the original misnames the latter "digital to analogue") | kept | References in the introduction and in An advanced timer, and its extra switch |
| 357 | Chapter map: 32.1 introduction, 32.2 hardware design, 32.3 software design, 32.4 results | dropped | Our page has its own contents list |
| 358 | An external DAC adds cost; a timer PWM with a simple RC filter saves money and is very cheap when high precision is not needed | kept | The introduction and Fast or exact, pick one |
| 358 | PWM is a square wave with a fixed period and an adjustable duty cycle | moved | 20: PWM |
| 358 | Figure: PWM waveform, levels VH and VL, high until nT, period NT, against time | moved | 20: PWM |
| 358 | Figure (formula): piecewise definition, VH from kNT to kNT + nT, VL for the rest of the period | dropped | We explain the average with a bucket instead of a Fourier series |
| 358 | Symbols: T is one timer count (inverse of the count frequency), N the counts per period (the original says ARR-1), n the high counts (CCRx), VH and VL the levels, k the harmonic number, t time | dropped | We explain the average with a bucket instead of a Fourier series |
| 358 | Figure (formula): Fourier series with a DC term n/N (VH - VL) + VL, the first harmonic, and the sum of the harmonics from 2 upward | dropped | We explain the average with a bucket instead of a Fourier series |
| 358 | Term 1 is DC, term 2 the first harmonic, term 3 the higher harmonics | dropped | We explain the average with a bucket instead of a Fourier series |
| 358 | The DC part is linear in n and moves from VL to VH as n goes from 0 to N, which is what a voltage DAC needs | kept | A bucket that can't keep up |
| 359 | Removing every part but DC turns PWM into a voltage DAC: a low pass filter demodulates the PWM | kept | A bucket that can't keep up, in plain words |
| 359 | The first harmonic depends on n in size and phase; its frequency 1/(NT) is the PWM frequency and sets the filter design; if it is removed well, the higher ones are essentially gone too | kept | A bucket that can't keep up, in plain words |
| 359 | Resolution = log2(N), with n changing by at least 1; N = 256 gives 8 bits | kept | Fast or exact, pick one, corrected: the number of steps is ARR + 1 |
| 359 | STM32F1 timers are 16 bit, so more resolution is easy, but higher resolution means a slower output; this design uses 8 bits | kept | Fast or exact, pick one, corrected: the number of steps is ARR + 1 |
| 359 | Ripple budget: the first harmonic should disturb the output by less than one step, 3.3/256 = 0.01289 V | kept | Fast or exact, pick one, as volts |
| 359 | With VH = 3.3 V and VL = 0 V the first harmonic peaks at 2 x 3.3 / pi = 2.1 V, so the filter must give at least 44 dB of attenuation (written as -44 dB) | dropped | The diagram shows the wobble directly |
| 359 | Recall: the timer clock equals the APB clock if the APB prescaler is 1, otherwise twice it; the original says the prescaler is usually not 1 | moved | 19: timers and their clocks |
| 359 | TIM1 runs at 72 MHz (the original says it sits on APB1); 72 MHz is the fastest count rate | kept | An advanced timer, and its extra switch, corrected: TIM1 is on APB2 |
| 359 | At 72 MHz and 8 bits the PWM frequency is 72M/256 = 281.25 kHz | kept | Fast or exact, pick one |
| 359 | Needed cutoff: 1.77 kHz for a first order RC filter, 22.34 kHz for a second order one | dropped | The diagram lets the reader see when the filter fails |
| 359 | The board uses a second order RC filter | kept | A bucket that can't keep up |
| 359 | Figure: "PWM DAC" schematic: PWM_DAC, R39 4.7K, C49 (102) to GND, R40 47K, C50 (101) to GND, then J9 pin 1; J9 pin 2 is PWM_AUDIO | kept | A bucket that can't keep up |
| 359 | Formula for the cutoff of the second order filter: f = 1/(2 pi R C) | dropped | The diagram uses the real parts instead of the formula |
| 360 | The formula requires R39 x C49 = R40 x C50 = RC | dropped | The diagram uses the real parts instead of the formula |
| 360 | The computed cutoff is 33.8 kHz, above the 22.34 kHz requirement | dropped | The diagram uses the real parts instead of the formula |
| 360 | Reason for the mismatch: the circuit is also used for PWM audio (bandwidth 22.05 kHz) which must pass, and standard part values were chosen | kept | Fast or exact, pick one |
| 360 | Claim: measured accuracy within 0.5 LSB | kept | What we changed, corrected |
| 360 | Hardware used: DS0, KEY_UP and KEY1, serial port 1, ADC1_IN1, PWM-DAC | kept | Put the cap across |
| 360 | LED, button and serial circuits were covered earlier; ADC1_IN1 is inside the chip and was covered in the ADC chapter | kept | Put the cap across |
| 360 | Figure: PWM DAC schematic again (same parts and J9) | kept | A bucket that can't keep up |
| 360 | Figure: chip pin extract: PA1 (pin 35) is STM_ADC; PA8 (pin 100, TIM1_CH1) carries PWM_DAC and also OV_VSYNC; neighbouring pins shown | kept | An advanced timer, and its extra switch and A bucket that can't keep up |
| 360 | PA8 (TIM1_CH1) outputs the PWM; after the second order filter it is a DC level on pin 1 of header J9 | kept | An advanced timer, and its extra switch and A bucket that can't keep up |
| 360 | Wiring: a jumper cap joins STM_ADC (silk "ADC") to the PWM_DAC output (J9, silk "PDC", printed on the back of the board) | kept | Put the cap across |
| 361 | DS0 shows the system is running, KEY_UP and KEY1 change the pulse width, serial port 1 prints the PWM-DAC and ADC1_IN1 voltages | kept | An advanced timer, and its extra switch and Put the cap across |
| 361 | Software goal restated: buttons control the output, ADC measures it, both values printed, DS0 blinks | kept | An advanced timer, and its extra switch and Put the cap across |
| 361 | Program outline: (1) set PA8 as PWM output and configure the PWM, (2) write main | kept | An advanced timer, and its extra switch and Put the cap across |
| 361 | Open project "4 experiment programs / 1 basic experiments / 24 PWM-DAC"; APP gains pwm_dac.c, StdPeriph_Driver gains stm32f10x_tim.c and stm32f10x_adc.c | kept | An advanced timer, and its extra switch and Put the cap across |
| 361 | Using timers or the ADC requires adding those library files and their header path | kept | Put the cap across |
| 361 | Only the important functions are analysed; the rest is in the project | dropped | We show every new file |
| 361 | Code listing: TIM1_CH1_PWM_Init(u16 arr, u16 psc), pages 361 to 362, with arr the auto reload value and psc the prescaler | kept | An advanced timer, and its extra switch |
| 362 | Code: enable the TIM1 and GPIOA clocks on APB2 | kept | An advanced timer, and its extra switch |
| 362 | Code: PA8 as alternate function push-pull, 50 MHz | kept | An advanced timer, and its extra switch |
| 362 | Code: time base with period arr, prescaler psc, clock division 0, up counting | kept | An advanced timer, and its extra switch |
| 362 | Code: channel 1 in PWM mode 2, output enabled, pulse 0, polarity low, TIM_OC1Init | kept | An advanced timer, and its extra switch, with normal polarity |
| 362 | Code: enable the CCR1 preload and the ARR preload | kept | An advanced timer, and its extra switch |
| 362 | Code: TIM_CtrlPWMOutputs (MOE), compare value 0, TIM_Cmd enable | kept | An advanced timer, and its extra switch |
| 362 | The setup is basically that of the breathing light PWM | kept | An advanced timer, and its extra switch |
| 362 | Warning: TIM1 is an advanced timer; MOE in BDTR must be set with TIM_CtrlPWMOutputs or no PWM comes out | kept | An advanced timer, and its extra switch |
| 363 | Code listing: main program, pages 363 to 364 | kept | Put the cap across |
| 363 | Code: variables; SysTick (72), priority group 2, LED, USART1 115200, buttons, ADC | kept | Put the cap across |
| 363 | Code: TIM1_CH1_PWM_Init(255, 0), giving 72M/256 = 281.25 kHz | kept | Fast or exact, pick one |
| 364 | Code: KEY_UP adds 10; at 250 or more the value becomes 255; write with TIM_SetCompare1 | kept | Put the cap across |
| 364 | Code: KEY1 subtracts 10; below 10 it becomes 0; write it | kept | Put the cap across |
| 364 | Code: toggle LED1 every 20 passes of a 10 ms loop | kept | Put the cap across |
| 364 | Code: every 100 passes read CCR1 with TIM_GetCapture1, compute value x 3.3/256 and print it with 3 decimals | kept | Put the cap across |
| 364 | Code: average 20 ADC readings of channel 1 (Get_ADC_Value), compute value x 3.3/4096 and print it | kept | Put the cap across |
| 364 | Explanation: init calls; prescaler 0 (hardware adds 1) and reload 255 give 281.25 kHz; the loop polls KEY_UP and "K_DOWN" (meaning KEY1) | kept | Fast or exact, pick one and Put the cap across |
| 365 | Buttons call TIM_SetCompare1; every 1000 ms both voltages are read and printed; DS0 blinks at 200 ms intervals | kept | Put the cap across, printed at each press |
| 365 | Result: DS0 blinks; both voltages are printed; KEY_UP raises and KEY1 lowers the output, and the ADC reading follows | kept | Put the cap across |
| 365 | Tip: the serial terminal is in "5 development tools / 4 common software / serial debug assistant" | moved | 21: Your board says hello |
| 365 | Warning: USB cable from the computer to the USB download port of the USB to serial module, with the P4 jumper caps fitted on the "USB to TTL and power" module | moved | 21: Your board says hello |
| 365 | Figure: board photo of the AD/DA area (AD1, J7, J8 with DAC, P_T, ADC, ADC, RAD, and J9) with a box around one J8 "ADC" pin and the pad beside it | kept | Put the cap across, in words |
| 365 | Figure: serial terminal screenshot at 115200 alternating the two voltages; PWM 0.773 V against ADC about 0.98 V, PWM 1.418 V against ADC about 1.57 V | kept | Put the cap across, the box about what we could not test |
| 366 | Homework: the heading is there but no task follows | kept | Your turn, with our own tasks |
