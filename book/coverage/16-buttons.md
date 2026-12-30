# Coverage: chapter 16

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 167 | Chapter 16 is called "Button control experiment" | kept | Title and opening |
| 167 | Recap: the earlier chapters used IO pins as outputs; this one introduces IO pins as inputs | kept | Title and opening |
| 167 | Goal: the 4 buttons on the board switch an LED and the buzzer on and off | kept | Title and opening |
| 167 | Reading to refer to: chapter 8, General-purpose IO (GPIO), of the "STM32F1xx Reference Manual (Chinese)", or the earlier LED experiment chapter | moved | 8: links to the GPIO sections of the manual |
| 167 | Chapter map: 16.1 the button, 16.2 hardware design, 16.3 software design, 16.4 what you will see | dropped | The sidebar shows the sections |
| 168 | A button is an electronic switch: pressing it lightly closes the switch, letting go opens it | kept | Four yellow buttons |
| 168 | Figure: photo of the four-legged push button used on the board | dropped | The reader has the real ones on the board |
| 168 | Figure: simple internal diagram with legs 1 to 4. 1-2 and 3-4 are labelled not connected at rest; 1-3 and 2-4 are labelled connected at rest | dropped | The text explains the pairs without the picture |
| 168 | Legs that are far apart are connected at rest; legs that are close together are open at rest | dropped | Which legs belong together is easy to measure, and never needed on this board |
| 168 | Claim: when the button is pressed, the connected pairs become open and the open pairs become connected | kept | Four yellow buttons, corrected |
| 168 | Buttons are usually mechanical spring switches, and the voltage changes as the contacts open and close | kept | The little lie |
| 168 | Figure: ideal waveform against real waveform, marking press bounce, stable closed period and release bounce | kept | The little lie, interactive picture |
| 168 | Because the contacts are springy, the switch neither closes nor opens cleanly: there is a burst of bouncing at both moments | kept | The little lie |
| 168 | Bounce time depends on the button's mechanics, usually 5 to 10 ms | kept | The little lie |
| 168 | Stable closed time depends on the person pressing, usually a few tenths of a second to several seconds | kept | Two files for the buttons, a tenth of a second for a quick press |
| 168 | Bounce causes one press to be read several times. To handle each closure only once, the button must be debounced | kept | The little lie |
| 168 | Two ways to debounce: hardware and software. Software is usual, to keep the circuit simple, and the board uses software | kept | The little lie |
| 168 | Simple software debounce: read the button; if pressed, wait 10 ms and read again; if still pressed, the press is real | kept | The little lie |
| 168 | For hardware debounce, search online (Baidu); there are detailed explanations (sentence continues on page 169) | kept | The little lie |
| 169 | The board has 4 control buttons | kept | Four yellow buttons, table |
| 169 | Figure (schematic KEY): switch KEY_UP between net WK_UP and VCC3.3; switches KEY0, KEY1, KEY2 between their nets and a common GND. No resistors or capacitors | kept | Four yellow buttons, table |
| 169 | Figure (chip pin extract): WK_UP on PA0 (pin 34); KEY2 on PE2 (pin 1), KEY1 on PE3 (pin 2), KEY0 on PE4 (pin 3) | kept | Four yellow buttons, table |
| 169 | Wiring: KEY_UP is on PA0; KEY0, KEY1, KEY2 are on PE4, PE3, PE2 | kept | Four yellow buttons, table |
| 169 | Note: the other side of KEY_UP goes to 3.3 V, so the pin reads high when pressed | kept | Four yellow buttons, table |
| 169 | KEY0, KEY1, KEY2 all go to GND (independent button wiring, the same as on 8051 microcontrollers), so their pins read low when pressed | kept | Four yellow buttons, table |
| 169 | Why KEY_UP goes to 3.3 V: mainly for experiments in later chapters, to be explained then | kept | Four yellow buttons |
| 169 | Open the project "\4--Experiment programs\1--Basic experiments\9-Button control experiment"; a new key folder has been added inside APP | dropped | Our own files next to main.c; the chapter follows the same three steps |
| 169 | Program steps: (1) initialise the ports and clocks for the buttons, (2) detect button presses, (3) act on them (step 3 is at the top of page 170) | dropped | Our own files next to main.c; the chapter follows the same three steps |
| 170 | Code listing key.c, KEY_Init(): header comment block; declares GPIO_InitTypeDef; enables the GPIOA and GPIOE clocks; sets KEY_UP_PIN as GPIO_Mode_IPD on KEY_UP_PORT; sets KEY0_PIN\\|KEY1_PIN\\|KEY2_PIN as GPIO_Mode_IPU on KEY_PORT | kept | Two files for the buttons |
| 170 | To read a button its pin must be an input. If unsure of the option names, see the chapter "Lighting an LED with library functions", which shows how to find them quickly | moved | 8: What is inside a pin? |
| 170 | PA0 is set to pull-down input so it rests low; reading high means KEY_UP is pressed | kept | What does a pin hear when nobody presses? |
| 170 | The other buttons share ground, so they are set to pull-up input; the reasoning is the same as for KEY_UP | kept | What does a pin hear when nobody presses? |
| 170 | KEY_UP_PIN, KEY_UP_PORT and similar are our own macros, usually kept in the matching header | kept | Two files for the buttons, names for the pins |
| 171 | Code listing key.h: include guard _key_H; includes system.h; pin macros for KEY0 (4), KEY1 (3), KEY2 (2), KEY_UP (0); KEY_PORT GPIOE, KEY_UP_PORT GPIOA; bit-band reads KEY_UP PAin(0), KEY0 PEin(4), KEY1 PEin(3), KEY2 PEin(2); declares KEY_Init and u8 KEY_Scan(u8 mode) | kept | Two files for the buttons |
| 171 | Code listing key.h: return codes KEY_UP_PRESS 1, KEY0_PRESS 2, KEY1_PRESS 3, KEY2_PRESS 4 | kept | Two files for the buttons |
| 171 | key.h defines the ports, pins, pin reads and function declarations. Pins are read by bit-banding because it is convenient; library functions would also work, as covered earlier | kept | Two files for the buttons |
| 171 | To know which button is pressed, a button detection function is needed (listing starts here and continues on page 172) | kept | Two files for the buttons, with our own version of the function |
| 172 | Code listing KEY_Scan header comment: mode 0 means single press, mode 1 means continuous press; returns 0 for no press, otherwise the code of the pressed button | kept | Two files for the buttons, with our own version of the function |
| 172 | Code listing KEY_Scan: static u8 key=1; if mode==1 set key=1; if key==1 and any button reads pressed, delay_ms(10), set key=0, return the first pressed one in the order KEY_UP, KEY0, KEY1, KEY2; else if all are released set key=1; return 0 | kept | Two files for the buttons, with our own version of the function |
| 172 | Parameter mode chooses whether scanning is continuous | kept | Two files for the buttons, with our own version of the function |
| 172 | Mode 0: one press acts only once; the button must be released before it can trigger again, which prevents several triggers from one press | kept | Two files for the buttons, with our own version of the function |
| 172 | Mode 1: key is always 1, so a held button keeps returning its code, which makes repeat-while-held easy | kept | Two files for the buttons, with our own version of the function |
| 172 | The delay_ms(10) in the function is the software debounce; 10 ms is normally enough | kept | Two files for the buttons, with our own version of the function |
| 173 | Return value: 0 if nothing is pressed, otherwise the button's code, using macros from the header that are easy to remember | kept | Two files for the buttons, with our own version of the function |
| 173 | The function holds a static variable, so it is not reentrant | dropped | Only matters when two programs use it at the same time, which we never do |
| 173 | Scanning has a priority because of the if / else if chain: KEY_UP first, then KEY0, KEY1, KEY2 | kept | Two files for the buttons |
| 173 | Claim: to give all buttons equal priority, use plain if statements | kept | Corrected in What we changed |
| 173 | Code listing main.c, first part: includes system.h, SysTick.h, led.h, beep.h, key.h; u8 key, i=0; SysTick_Init(72), LED_Init, BEEP_Init, KEY_Init | kept | Give each button a job |
| 173 | Code listing main.c, loop: key=KEY_Scan(0); switch: KEY_UP sets LED2=0 (comment: D2 on), KEY1 sets LED2=1 (D2 off), KEY2 sets BEEP=1 (buzzer on), KEY0 sets BEEP=0 (buzzer off) | kept | Give each button a job |
| 174 | Code listing main.c, end of loop: i++; if i%20==0 then LED1=!LED1; delay_ms(10) (the i++ and if lines are on page 173) | kept | Give each button a job |
| 174 | Main initialises the LED, buzzer and buttons. "Initialise" means both port and clock, and this will not be stressed again | kept | Two files for the buttons |
| 174 | The loop calls KEY_Scan with mode 0 (single press), stores the result in key, and a switch controls the LED and buzzer | kept | Give each button a job |
| 174 | if(i%20==0) with delay_ms(10) means the LED toggles every 200 ms | kept | Give each button a job |
| 174 | Result: DS0 keeps blinking, showing the program is running | kept | Give each button a job |
| 174 | Result: KEY_UP turns indicator DS1 on; KEY1 turns it off | kept | Give each button a job |
| 174 | Result: KEY2 makes the buzzer sound; KEY0 stops it | kept | Give each button a job |
| 174 | Homework 1: use continuous scan mode to adjust the buzzer's loudness and pitch. Hint: if key codes come back too fast, add handling so they are returned at intervals | kept | Your turn, with the light instead of the buzzer, see What we changed |
