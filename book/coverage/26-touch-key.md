# Coverage: chapter 26

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 286 | Chapter 26 is called "Capacitive touch key experiment" | kept | Title and opening |
| 286 | Recap: input capture was covered; now it is used to make a capacitive touch key | kept | Title and opening |
| 286 | Goal: capture the high pulse width of the touch key signal on TIM5 channel 2 (PA1), switch DS1 according to the time, and blink DS0 to show the system runs | kept | Title and opening |
| 286 | Reading to refer to: the input capture chapter and reference manual chapter 14 | kept | Empty it, let go, and wait, link to 25 |
| 286 | Chapter map: 26.1 introduction, 26.2 hardware, 26.3 software, 26.4 result | dropped | The sidebar shows the sections |
| 287 | Touch keys compared with mechanical keys: better looking, durable, longer life; a light touch gives switching, level adjustment, even direction control | kept | Opening |
| 287 | They are widely used in phones, DVD players, washing machines; this chapter shows a simple kind, the capacitive touch key | kept | Opening |
| 287 | The board's touch key is just a small copper area, the touch sensing area | kept | Opening |
| 287 | Figure: PCB layout view of the square copper pad labelled "touch key", next to R25 and KEY0 | kept | One jumper to move, on the photo of the board |
| 287 | The surrounding copper is usually tied to ground; the pad is finger sized and connected to an input capture channel | kept | You are part of the capacitor |
| 287 | Pad and surrounding copper form a capacitor; touch is detected from its charge and discharge time | kept | You are part of the capacitor |
| 287 | Figure: two circuits and a graph. A: resistor R, discharge switch, stray capacitance Cs, TOUCH pad. B: a finger adds Cx. Graph of Vc over time: curve A reaches threshold Vth after Tcs, curve B later, after Tcs + Tcx | kept | You are part of the capacitor, interactive picture |
| 287 | R is the external charging resistor; Cs the stray capacitance with no touch; Cx the capacitance between finger and pad; the switch is really an STM32 IO pin | kept | You are part of the capacitor, interactive picture |
| 287 | Discharge Cs (or Cs+Cx), open the switch, let R charge it: untouched follows curve A (finishes on 288) | kept | You are part of the capacitor, interactive picture |
| 288 | Touched: Cx adds to Cs, charging takes longer, curve B | kept | You are part of the capacitor, interactive picture |
| 288 | The times to reach Vth are Tcs and Tcs + Tcx | kept | You are part of the capacitor, interactive picture |
| 288 | Formula Vc = V0 x (1 - e^(-t/RC)), with the meaning of Vc, V0, R, C, e, t | dropped | The picture draws the formula; nobody needs to calculate with it |
| 288 | From the formula Cs and Cx can be calculated, so the board could be used as a simple capacitance meter | dropped | The picture draws the formula; nobody needs to calculate with it |
| 288 | We only need to tell Tcs from Tcs + Tcx: near Tcs means no touch, longer than Tcs + Tx (Tx the detection threshold) means touched | kept | Is that a finger? |
| 288 | TIM5 CH2 (PA1) is used; before each reading discharge the capacitor by making PA1 a push-pull output driving low | kept | Empty it, let go, and wait |
| 288 | Then make PA1 a floating input so the external pull-up charges it, with rising edge capture on; the edge means charging is done | kept | Empty it, let go, and wait |
| 288 | At each restart take one reading (assumed untouched) and record it; later readings are compared with it | kept | What does "nobody there" look like? |
| 288 | Capture configuration was explained in the last chapter | kept | What does "nobody there" look like? |
| 288 | Hardware used: DS0 and DS1 LEDs, TIM5 channel 2, serial port 1, capacitive touch key | dropped | Nothing new on the board |
| 288 | LEDs and serial circuits were covered earlier; TIM5 CH2 is inside the chip (finishes on 289) | dropped | Nothing new on the board |
| 289 | Figure (schematic "Touch_Key"): VCC3.3 through R25 1M to the net P_TOUCH and the port TOUCH | kept | You are part of the capacitor, R25 |
| 289 | Figure (schematic "ADC"): potentiometer AD1 (103) between VCC3.3 and GND with wiper R_ADC; header J8 (CON1*5): R_ADC, STM_ADC, STM_ADC, P_TOUCH, STM_DAC; STM_ADC and P_TOUCH boxed | moved | 28: the blue knob |
| 289 | Figure (schematic strip): net STM_ADC is PA1, pin 35: PA1/USART2_RTS/ADC123_IN1/TIM5_CH2/TIM2_CH2 | kept | One jumper to move |
| 289 | Fit a jumper on J8 joining P_TOUCH (silkscreen P_T) to STM_ADC (silkscreen ADC) | kept | One jumper to move |
| 289 | J8 combinations give other functions: R_ADC with STM_ADC for the potentiometer ADC experiment, STM_ADC with STM_DAC to test ADC and DAC against each other, more later | kept | One jumper to move and Your turn, only what we need here |
| 289 | DS0 shows the system runs, DS1 shows touches, and the captured value can be printed over serial port 1 | kept | Try it out |
| 289 | Behaviour wanted: capture on TIM5 CH2 (PA1), switch DS1 by the time, blink DS0 | kept | Try it out |
| 289 | Program outline: init PA1 as TIM5 CH2 capture on rising edge; read one capture; init the touch key; detect a touch; write main | kept | Empty it, let go, and wait and What does "nobody there" look like? and Is that a finger? |
| 289 | Open the project "18 capacitive touch key experiment": touch_key.c (the driver) in APP, stm32f10x_tim.c in StdPeriph_Driver | dropped | Our own files |
| 290 | The timer library file and header path are required; only the important functions are explained, see the project for the rest | kept | Try it out, the Makefile is the one from 25 |
| 290 | Code listing TIM5_CH2_Input_Init(arr, psc) (290 to 291): clocks, PA1 floating input 50 MHz (comment says PA0), time base, IC channel 2 rising, no filter, DIV1, DirectTI (comment says TI1), TIM_Cmd | kept | What does "nobody there" look like? |
| 291 | It is like the previous chapter's init with a different channel, and captures rising edges on PA1 | kept | What does "nobody there" look like? |
| 291 | Its two parameters set reload and prescaler; TIM5 is 16-bit so arr is u16 | dropped | We choose the finest ticks, once and for all |
| 291 | When the capacitor voltage rises to a high level a capture happens; the flag is polled | kept | Empty it, let go, and wait |
| 291 | Code listing Touch_Reset (291 to 292): PA1 push-pull output, GPIO_ResetBits(GPIOA,GPIO_Pin_0) "output 0, discharge", delay 5 ms, clear CC2 and update flags, counter to 0, PA1 back to floating input | kept | Empty it, let go, and wait |
| 292 | Code listing Touch_Get_Val: reset, wait for the CC2 flag; if CNT passes Touch_ARR_MAX_VAL-500 return CNT (timeout); else return TIM_GetCapture2 | kept | Empty it, let go, and wait |
| 292 | Explanation: discharge, clear flags and counter, float the pin, wait for the capture (or overflow) and return the value | kept | Empty it, let go, and wait |
| 292 | Code listing Touch_Key_Init(psc) (header comment: returns 0 normal, 1 abnormal) (292 to 293): init timer with Touch_ARR_MAX_VAL, take 10 readings 10 ms apart | kept | What does "nobody there" look like?, with a plain average |
| 293 | Code listing: sort the readings ascending (the swap is written buf[j]=buf[j]) | kept | What does "nobody there" look like?, with a plain average |
| 293 | Code listing: average the middle 6 into touch_default_val, print it, return 1 if it exceeds Touch_ARR_MAX_VAL/2 | kept | What does "nobody there" look like?, with a plain average |
| 294 | Explanation: Touch_ARR_MAX_VAL is a macro in touch_key.c equal to 0xFFFF; the prescaler comes in as a parameter and fixes the counting clock | kept | What does "nobody there" look like?, with a plain average |
| 294 | 10 readings, sorted, middle 6 averaged to reduce error, saved in the u16 global touch_default_val as the reference | kept | What does "nobody there" look like?, with a plain average |
| 294 | Code listing Touch_Key_Scan (294 to 295): mode 0 no repeat (release before next press), mode 1 repeat; returns 1 pressed, 0 not | kept | Is that a finger?, only one report for each touch; there is no repeat mode |
| 294 | Code listing: TOUCH_GATE_VAL = 100, the threshold above the default value | kept | Is that a finger? |
| 294 | Code listing: static keyen; 3 samples (6 in mode 1); rval = Touch_Get_MaxVal(sample) (function not listed in the chapter); valid if above default + 100 and below 10 x default | kept | Is that a finger? |
| 295 | Code listing: report only when keyen is 0, then keyen=3, count down on each call ("valid again after at least 3 more"); a printf of the value is commented out | kept | Is that a finger? |
| 295 | Explanation: mode 1 allows continuous touch, mode 0 single touch; return value 0 or 1; a static variable controls detection | kept | Is that a finger? |
| 295 | Three readings are taken (non-repeat mode) and the largest compared with default + gate | dropped | One reading was enough on our board |
| 295 | The gate value can be chosen from experiments; here 100 | kept | Is that a finger?, with measured numbers |
| 295 | Some other conditions improve the key; readers are left to work them out from the code | dropped | Nothing left to work out |
| 295 | Code listing main (295 to 296): SysTick, priority group 2, LED, USART 115200, Touch_Key_Init(6) "count frequency 12 MHz" | kept | Try it out |
| 296 | Code listing main loop: if Touch_Key_Scan(0)==1 toggle LED2; toggle LED1 every 20 passes; delay 10 ms | kept | Try it out |
| 296 | Explanation: prescaler 6, counter at 12 MHz, 12 counts per us | kept | What does "nobody there" look like?, at 72 MHz |
| 296 | The loop keeps scanning; a touch toggles DS1; DS0 blinks at 200 ms intervals | kept | Try it out |
| 297 | Result: DS0 blinks; each touch toggles DS1 and prints the captured value | kept | Try it out, with a friendly message instead of the number |
| 297 | To see it, open the serial terminal tool shipped with the board files | moved | 21: Your board says hello |
| 297 | Precondition: USB cable to the USB-to-serial port and the P4 jumper fitted | moved | 21: Your board says hello |
| 297 | Figure: board layout with the J8 jumper position (P_T to ADC) boxed and arrowed | kept | One jumper to move |
| 297 | Figure: serial screenshot: touch_default_val=542, then touched values 965, 1312, 1285, 1398, 1412, 1415, 975 | kept | Is that a finger?, our own numbers |
| 297 | Homework: control the buzzer with the touch key, adjusting loudness and pitch (hint: PWM on the buzzer pin, adjust duty cycle and so on by touch) | kept | Your turn, only on and off, without loudness and pitch |
