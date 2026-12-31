# Coverage: chapter 15

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 161 | Chapter 15 is called "Buzzer experiment" | kept | Title and opening |
| 161 | Recap: earlier chapters showed how to drive the STM32's IO pins high and low. This chapter is another experiment about IO output | kept | Title and opening |
| 161 | Goal: one IO pin of the STM32F1 controls the active buzzer on the board | kept | Title and opening |
| 161 | Reading to refer to: chapter 8, General-purpose IO (GPIO), of the "STM32F1xx Reference Manual (Chinese)", or the earlier LED experiment chapter | moved | 8: links to the GPIO sections of the manual |
| 161 | Chapter map: 15.1 the buzzer, 15.2 hardware design, 15.3 software design, 15.4 what you will see | dropped | The sidebar shows the sections |
| 162 | A buzzer is a one-piece electronic sounder powered by a DC voltage | kept | What makes it beep? |
| 162 | Uses: the sounding part in computers, printers, copiers, alarms, electronic toys, car electronics, telephones, timers and other products | dropped | A list of devices that beep; everybody knows some |
| 162 | There are two main types of buzzer: piezoelectric and electromagnetic | kept | What makes it beep? |
| 162 | Piezo buzzer parts: multivibrator, piezo disc, impedance matcher, resonance box and housing | kept | What makes it beep?, only how each kind moves the air; the other parts inside are left out |
| 162 | Piezo operation: the multivibrator is built from transistors or an integrated circuit. On power-up (1.5 to 15 V DC) it starts oscillating and outputs a 1.5 to 5 kHz audio signal; the impedance matcher drives the piezo disc to make sound | kept | What makes it beep?, in one sentence each, without the list of parts |
| 162 | Electromagnetic buzzer parts: oscillator, electromagnetic coil, magnet, vibrating diaphragm and housing | kept | What makes it beep?, only how each kind moves the air; the other parts inside are left out |
| 162 | Electromagnetic operation: the oscillator's audio-frequency current flows through the coil and makes a magnetic field; the diaphragm vibrates periodically under the coil and magnet and makes sound | kept | What makes it beep?, in one sentence each, without the list of parts |
| 162 | One-sentence difference as stated: a piezo buzzer needs a pulse signal of a certain frequency to sound; an electromagnetic buzzer only needs power | kept | What makes it beep?, corrected |
| 162 | The buzzer on the board is an active buzzer, of the electromagnetic type | kept | What makes it beep? |
| 162 | "Active" does not refer to a power supply. It means the buzzer has an oscillator circuit inside | kept | What makes it beep? |
| 162 | An active buzzer only needs power to sound. A passive buzzer needs a pulse signal to sound, usually between 1.5 and 5 kHz | kept | What makes it beep? |
| 162 | Figure: photo of an active buzzer (black cylinder with a sound hole on top and two legs) | dropped | The reader has the real one on the board |
| 162 | An active buzzer also sounds when fed a 1.5 to 5 kHz pulse signal; changing the frequency changes the pitch and gives different tones and timbres | kept | Your turn, with a more careful promise |
| 162 | Changing the duty cycle of the output changes the loudness | kept | Your turn, as a question |
| 163 | Question: the earlier chapters drove LEDs straight from IO pins. Can an IO pin drive the buzzer directly? | kept | Too hungry for a pin |
| 163 | Figures from the STM32F1 datasheet: one IO pin can output at most 25 mA; the buzzer needs about 30 mA, described as very close | kept | Too hungry for a pin |
| 163 | The whole chip can output at most 150 mA. Spending 30 mA of it on the buzzer would leave little for the other pins and peripherals | kept | Too hungry for a pin |
| 163 | So the buzzer is not driven directly: a transistor amplifies the current, and the IO pin only has to supply less than 1 mA | kept | Too hungry for a pin and Why is there a resistor in the way?, with the right current |
| 163 | Saying: the STM32 is for controlling, not for driving | kept | Too hungry for a pin |
| 163 | Figure (schematic BEEP): net BEEP goes through R37 (1K) to the base of Q2 (S8050). R38 (10K) goes from the base to GND. Emitter to GND. Collector to buzzer pin G; buzzer pin P to VCC3.3. No diode | kept | Too hungry for a pin, interactive circuit |
| 163 | Figure (chip pin extract): net BEEP is on PB8, pin 139 (PB8/TIM4_CH3/SDIO_D4) | kept | Too hungry for a pin |
| 163 | PB8 controls the buzzer; R37 and the NPN transistor Q2 amplify the current to drive it | kept | Too hungry for a pin |
| 163 | R38 is a pull-down resistor that stops the buzzer sounding by mistake | kept | Quiet, please |
| 163 | PB8 high: transistor conducts and the buzzer sounds. PB8 low: transistor is cut off and the buzzer is silent | kept | Too hungry for a pin |
| 163 | Open the project "\4--Experiment programs\1--Basic experiments\8-Buzzer experiment" | dropped | Our own files next to main.c |
| 164 | A new beep folder has been added inside the APP folder, for the reason explained in the LED experiment | dropped | Our own files next to main.c |
| 164 | Code listing beep.c, BEEP_Init(): header comment block; declares GPIO_InitTypeDef; enables the clock with RCC_APB2PeriphClockCmd(BEEP_PORT_RCC, ENABLE); sets BEEP_PIN, GPIO_Mode_Out_PP, GPIO_Speed_50MHz; calls GPIO_Init(BEEP_PORT, ...); then GPIO_ResetBits so the buzzer starts off | kept | Two more files |
| 164 | BEEP_Init() sets up the buzzer's port and clock. BEEP_PIN, BEEP_PORT and BEEP_PORT_RCC are not library names but our own macros, usually kept in the matching header | kept | Two more files |
| 164 | Code listing beep.h: include guard _beep_H; includes system.h; defines BEEP_PORT GPIOB, BEEP_PIN GPIO_Pin_8, BEEP_PORT_RCC RCC_APB2Periph_GPIOB, BEEP PBout(8); declares BEEP_Init (listing continues on page 165) | kept | Two more files |
| 165 | Defining port, pin and clock as macros makes the program easy to port: only the macros change | kept | Two more files |
| 165 | Porting example: for a buzzer on PA5, change only beep.h: GPIOB clock and port to GPIOA, pin 8 to pin 5 (written GPIO_PIN_8 and GPIO_PIN_5), PBout(8) to PAout(5). beep.c stays untouched | kept | Two more files |
| 165 | Code listing main.c: includes system.h, SysTick.h, led.h, beep.h; SysTick_Init(72), LED_Init(), BEEP_Init(); loop toggles LED1 and BEEP, then delay_ms(500) | kept | Beep, beep, beep |
| 165 | The main function initialises the hardware, then keeps toggling the LED and buzzer pins every 0.5 seconds | kept | Beep, beep, beep |
| 165 | Because delay_ms is used, SysTick_Init(72) must be called at the start of main. All later programs use it and it will not be explained again | dropped | Our delay needs no setup |
| 166 | Result: after compiling and downloading, indicator DS0 blinks once every 1 second and the buzzer sounds once every 1 second | kept | Beep, beep, beep |
| 166 | Homework 1: change the buzzer's pitch and loudness. Hint: pitch is changed through the pin's output frequency, loudness through the duty cycle | kept | Your turn |
