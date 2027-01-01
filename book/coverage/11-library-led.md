# Coverage: chapter 11

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 123 | Chapter 11 is called "Light the first LED using library functions" | kept | Chapter title |
| 123 | Whatever microcontroller you learn, the simplest peripheral job is driving an IO pin high or low | dropped | Said in chapter 8 already |
| 123 | Purpose: on the library project template already created, use library functions to light an LED on the development board | kept | A home for the LEDs, first line |
| 123 | Reading to refer to: the "General-purpose I/O (GPIO)" chapter of the STM32F1xx Reference Manual (Chinese), especially for the GPIO internal structure and registers | moved | 8: links to the GPIO sections of the manual |
| 123 | Goal: learn to use library functions to make STM32 GPIO pins output high and low levels | kept | What other GPIO functions are there? |
| 123 | Chapter map: 11.1 STM32 GPIO introduction, 11.2 hardware design, 11.3 software design, 11.4 what you see | dropped | The sidebar shows the sections |
| 124 | 11.1: GPIO was already covered in detail in the chapter on lighting the first LED with registers, so it is not repeated | kept | Opening, link to chapter 8 |
| 124 | 11.2: the LED circuit on the development board is shown in the figure | moved | 8: How is our LED connected? |
| 124 | Figure: LED schematic. VCC3.3 feeds R12 (1K) then DS0 to net LED0, and R14 (1K) then DS1 to net LED1 | moved | 8: How is our LED connected? |
| 124 | Figure: chip schematic strip. Net LED0 is on PB5 (pin 135) | moved | 8: How is our LED connected? |
| 124 | Figure: chip schematic strip. Net LED1 is on PE5 (pin 4) | moved | 8: How is our LED connected? |
| 124 | Reminder: as explained earlier on reading schematics, equal net labels are connected, so the cathodes of DS0 and DS1 go to PB5 and PE5 | moved | 8: How is our LED connected? |
| 124 | To light DS0, drive PB5 low. To turn it off, drive PB5 high. The other LED works the same way | kept | Opening |
| 124 | Tip: on a different board the LED pins and polarity may differ. Just change the GPIO pin and output level in the program; the principle is the same | kept | A home for the LEDs |
| 124 | This chapter's task: light DS0, that is, make PB5 output a low level | kept | And main? Three lines |
| 124 | 11.3: the task is restated (light DS0 by driving PB5 low) | kept | And main? Three lines |
| 124 | Program outline step 1: initialise the system clock, 72 MHz by default | moved | 10: SystemInit runs before main |
| 124 | Program outline step 2: set up the GPIO parameters for DS0 and enable the GPIOB clock | kept | Writing `led.c` |
| 124 | Program outline step 3: light DS0 | kept | And main? Three lines |
| 125 | Because this is library development, copy the library template made in the previous chapter and develop on it | kept | A home for the LEDs |
| 125 | Tip (red): rename the copied folder "Light an LED using library functions" to match the chapter | kept | A home for the LEDs |
| 125 | Inside it, create an APP folder to hold the drivers for all the board's external devices | dropped | We keep the two files next to main.c, see What we changed |
| 125 | Inside APP, create a led folder for the LED driver. Later, a buzzer would get its own beep folder the same way | dropped | We keep the two files next to main.c, see What we changed |
| 125 | Benefit: code can be moved to other projects quickly, the project tree stays clear, and maintenance is easier | kept | A home for the LEDs, the reason for separate files |
| 125 | Folder names are free, but use meaningful English ones so others know the led folder holds the LED driver | dropped | We make no folders, see What we changed |
| 125 | Note (red): using the GPIO peripheral needs stm32f10x_gpio.c and stm32f10x_rcc.c in the project | moved | 10: the shopping list for make |
| 125 | Note (red): the GPIO functions are all in stm32f10x_gpio.c. stm32f10x_gpio.h has their declarations and the macros for the configuration options | moved | 10: the shopping list for make |
| 125 | Note (red): the template already includes these files, and later experiments will not point out again the files the template already uses | moved | 10: the shopping list for make |
| 125 | Note (red): in Keil5, add the path of the new APP led folder to the include paths | dropped | No extra folder, so no extra path |
| 125 | 11.3.1: as learned from the startup file, the first thing run after reset is SystemInit() | moved | 10: SystemInit runs before main |
| 125 | ST's library already sets up the clock there, 72 MHz by default, so nothing extra is needed. Changing the frequency is covered in a later chapter | moved | 10: SystemInit; changing the speed belongs to 12 |
| 125 | 11.3.2: create led.c and led.h in the led folder. We write these ourselves; they are not library files | kept | A home for the LEDs and Writing `led.c` |
| 125 | Convention: xxx.c holds the driver code; xxx.h holds what goes with it: STM32 header include, pin definitions, global variable declarations, function declarations | kept | A home for the LEDs and Writing `led.c` |
| 125-126 | Code listing: led.c. Includes led.h; a header comment block names LED_Init (LED initialisation, no input, no output) | kept | A home for the LEDs and Writing `led.c` |
| 126 | Code listing: led.c, LED_Init declares a GPIO_InitTypeDef and enables both port clocks at once with RCC_APB2PeriphClockCmd(LED1_PORT_RCC\|LED2_PORT_RCC, ENABLE) | kept | Writing `led.c`, with the LEDs switched off first |
| 126 | Code listing: led.c, LED1 pin set as push-pull output (GPIO_Mode_Out_PP) at 50 MHz, GPIO_Init, then GPIO_SetBits to pull it high (LED off) | kept | Writing `led.c`, with the LEDs switched off first |
| 126 | Code listing: led.c, only the pin is changed for LED2, then GPIO_Init and GPIO_SetBits, reusing the same mode and speed | kept | Writing `led.c`, with the LEDs switched off first |
| 126 | LED1_PORT_RCC, LED1_PIN, LED1_PORT and so on are our own macros in led.h: the port clock (RCC_APB2Periph_GPIOB), the pin (GPIO_Pin_5) and the port (GPIOB) of DS0 | kept | A home for the LEDs |
| 126 | Benefit of the macros: better portability. To move to another port, only these macros change | kept | A home for the LEDs |
| 126-127 | Code listing: led.h. Include guard _led_H, includes stm32f10x.h, LED1 = GPIOB pin 5 with its clock, LED2 = GPIOE pin 5 with its clock, declares LED_Init | kept | A home for the LEDs |
| 127 | led.h mainly declares the function in led.c and defines the port and pin macros, so other files can call it | kept | A home for the LEDs |
| 127 | Code listing: the header skeleton alone: #ifndef _led_H, #define _led_H, content, #endif | dropped | 7 has the idea in one sentence (the doorman); how it works inside is not needed to use it |
| 127 | The include guard stops the header being included twice and causing compile errors | dropped | 7 has the idea in one sentence (the doorman); how it works inside is not needed to use it |
| 127 | How it works, first inclusion: #ifndef finds _led_H undefined, so everything up to #endif is used, and #define then defines _led_H | dropped | 7 has the idea in one sentence (the doorman); how it works inside is not needed to use it |
| 127 | How it works, second inclusion in the same file: _led_H is now defined, the test is false, the content is skipped, and no "redefine" error appears | dropped | 7 has the idea in one sentence (the doorman); how it works inside is not needed to use it |
| 127 | We rarely include the same header twice directly; repeats usually come from headers including other headers | dropped | 7 has the idea in one sentence (the doorman); how it works inside is not needed to use it |
| 127 | Example: led.h includes the device header (written "stm32f1xx.h") and main also includes it plus led.h, so it is included twice; without the guard the compiler would report an error | dropped | 7 has the idea in one sentence (the doorman); how it works inside is not needed to use it |
| 127-128 | LED_Init() initialises the ports the LEDs are on, following the GPIO initialisation steps described earlier with the GPIO internal structure. Now look at how the library does it | kept | Writing `led.c` |
| 128 | Code listing: the prototype void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct) | kept | Writing `led.c`, shown as the call |
| 128 | What the function does and what its parameters mean can be looked up in the library help file, as shown in the firmware library chapter; go back if unsure | moved | 9: How to look things up |
| 128 | First parameter: a pointer of type GPIO_TypeDef, a struct that wraps all the GPIO registers, so passing the peripheral's base address lets the registers be reached through the pointer | kept | Writing `led.c` |
| 128 | Its values can be GPIOA, GPIOB ... GPIOG, which are the wrapped GPIO base addresses, found in stm32f10x.h | moved | 6: One struct for all the ports |
| 128 | Second parameter: a pointer of type GPIO_InitTypeDef, a struct with the configuration members. Initialising a GPIO means filling in this struct | kept | Writing `led.c` |
| 128 | Tip: to see code or a parameter quickly, click the function or name, right-click and choose "Go To Definition Of ..." (example: GPIO_Init in led.c) | dropped | Keil menus; we read the source in the editor, see 9 |
| 128 | Figure: Keil right-click menu. Marker 1 on GPIO_Init in led.c, marker 2 on "Go To Definition Of 'GPIO_Init'" (the code shown uses GPIOF) | dropped | Keil menus; we read the source in the editor, see 9 |
| 129 | Figure: the editor jumps to the GPIO_Init definition (marker 3), line 202, showing the parameter checks (includes GPIO_PuPd) | dropped | Keil menus; we read the source in the editor, see 9 |
| 129 | Variable types inside a function are looked up the same way | dropped | Keil menus; we read the source in the editor, see 9 |
| 129 | Troubleshooting: if nothing is found, Keil may consider the item incorrect, the project has not been compiled, or the option below is not ticked | dropped | Keil menus; we read the source in the editor, see 9 |
| 129 | Figure: Options for Target, Output tab, "Browse Information" ticked (also shows Debug Information and Create HEX File ticked) | dropped | Keil menus; we read the source in the editor, see 9 |
| 129 | Code listing: RCC_APB2PeriphClockCmd(LED1_PORT_RCC, ENABLE); is the first function called in LED_Init | kept | Writing `led.c` |
| 129 | It enables the clock of the LED's GPIO peripheral. Warning: an STM32 peripheral must have its clock enabled, or all other configuration is wasted | kept | Writing `led.c` |
| 129 | GPIO peripherals hang on the APB2 bus, so the APB2 clock enable function is used | kept | Writing `led.c` |
| 129 | It has two parameters: which peripheral clock, and ENABLE or disable (spelled "DSIABLE" in the original) | kept | Writing `led.c` |
| 129 | At the end of LED_Init, GPIO_SetBits(LED1_PORT, LED1_PIN) drives pin 5 of GPIOB high, so DS0 is off | kept | Writing `led.c` |
| 129-130 | To drive several pins of one port high, join them with \|; the pin field of the init struct accepts \| too. Condition: same port and same working mode | kept | Writing `led.c`, diagram and questions |
| 130 | Code listing: GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0\|GPIO_Pin_1; and GPIO_SetBits(GPIOC, GPIO_Pin_0\|GPIO_Pin_1); | moved | 9: Before you go on, with GPIO_Pin_5 \| GPIO_Pin_6 |
| 130 | The function name tells roughly what it does. Its two parameters select the port and the pins | kept | What other GPIO functions are there? |
| 130 | Code listing: GPIO_ResetBits(LED1_PORT, LED1_PIN); is used to output a low level | kept | What other GPIO functions are there? |
| 130 | GPIO_ResetBits is the opposite of GPIO_SetBits: low instead of high, with the same parameters | kept | What other GPIO functions are there? |
| 130 | Code listing: other output functions, GPIO_WriteBit(GPIOx, GPIO_Pin, BitVal) and GPIO_Write(GPIOx, PortVal) | kept | What other GPIO functions are there?, table |
| 130 | These two set pin output levels and are rarely used | kept | What other GPIO functions are there?, table |
| 130 | From the GPIO internal structure: the input level and the output level of pins can also be read | kept | What other GPIO functions are there?, table |
| 130 | Code listing: GPIO_ReadInputDataBit reads the input level of one pin of a port, through the IDR register | kept | What other GPIO functions are there?, table |
| 130 | Code listing: GPIO_ReadInputData reads the input levels of a whole port, through the IDR register | kept | What other GPIO functions are there?, table |
| 130 | Code listing: GPIO_ReadOutputDataBit reads the output level of one pin, through the ODR register | kept | What other GPIO functions are there?, table |
| 130 | Code listing: GPIO_ReadOutputData reads the output levels of a whole port, through the ODR register | kept | What other GPIO functions are there?, table |
| 130-131 | Section "main function" (numbered 11.2.3 in the original), code listing: main.c includes stm32f10x.h and led.h, has a header comment block, calls LED_Init, then GPIO_ResetBits to light DS0, then an empty while(1) | kept | And main? Three lines |
| 131 | main is very simple: LED_Init first sets PB5 and PE5 to general-purpose push-pull output at 50 MHz | kept | And main? Three lines |
| 131 | The text says that inside the while loop GPIO_ResetBits drives PB5 low and lights DS0 | kept | And main? Three lines, corrected: before the loop |
| 131 | To blink the LED, call a delay function between driving PB5 high and low. The delay function was written in the register LED chapter | kept | Make it blink again |
| 131 | Code listing: blink version of main. LED_Init, then in while(1): ResetBits, delay(6000000), SetBits, delay(6000000) | kept | Make it blink again, with a shorter count |
| 131-132 | 11.4: compile, and if there are no errors download to the board and run. Result: DS0 on the LED module blinks | kept | And main? Three lines and Make it blink again |
| 132 | For how to download a program, see the library template creation chapter | moved | 7: make flash-usb |
| 132 | Homework 1: light DS1 using the method above | kept | Your turn |
| 132 | Homework 2: make an LED blink | kept | Make it blink again |
| 132 | Homework 3: make a running-light (chasing LED) effect | kept | Your turn |
| 132 | Hint: if unsure how to use the output functions, consult the STM32F1 firmware library manual | moved | 9: How to look things up |
