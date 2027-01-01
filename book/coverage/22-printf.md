# Coverage: chapter 22

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 248 | Chapter 22 is called "printf redirection" | kept | Title and opening |
| 248 | Recap: the last chapter introduced USART serial communication on the STM32F1. This one teaches how to use the printf output function on the STM32 | kept | Title and opening |
| 248 | Anyone who has learned C already knows how to use printf | kept | Title and opening |
| 248 | Goal of the chapter: print information with printf and see it in the PC's serial debugging assistant | kept | Title and opening |
| 248 | Reading to refer to: the serial communication chapter | kept | Opening, link to 21 |
| 248 | Chapter map: 22.1 introduction to printf redirection, 22.2 hardware design, 22.3 software design, 22.4 results | dropped | The sidebar shows the sections |
| 249 | In C, printf's default output device is the screen. To show the text on a serial port or an LCD, you must redefine the standard library function that talks to the output device | kept | A screen that isn't there, with _write, which our compiler uses instead of fputc |
| 249 | For output to the serial port, the output inside fputc is pointed at the serial port. This is called redirection | kept | A screen that isn't there, with _write, which our compiler uses instead of fputc |
| 249 | fputc has a fixed format. We only need to drive the STM32 serial port inside it | kept | A screen that isn't there, with _write, which our compiler uses instead of fputc |
| 249 | Code listing: int fputc(int ch, FILE *p) sends (u8)ch with USART_SendData on USART1, waits while the USART_FLAG_TXE flag is RESET, then returns ch | kept | A screen that isn't there, with _write, which our compiler uses instead of fputc |
| 249 | Code comment: the function is a default one, called automatically when printf is used | kept | A screen that isn't there, with _write, which our compiler uses instead of fputc |
| 249 | To use printf on another serial port, just change the port number | kept | A screen that isn't there |
| 249 | Call format: printf("<format string>", <argument list>); | kept | Format specifiers, or filling in the blanks |
| 249 | The format string has two parts: ordinary characters, printed as they are, and format specifiers, which start with % followed by one or more characters and decide how the output looks | kept | Format specifiers, or filling in the blanks |
| 249 | The argument list holds the values to print. There must be as many as the format string calls for, separated by commas, in matching order, or unexpected errors appear | kept | Format specifiers, or filling in the blanks |
| 249 | Specifier %d: print as a decimal integer | kept | Format specifiers, or filling in the blanks, diagram |
| 249 | Specifier %6d: decimal integer, at least 6 characters wide | kept | Format specifiers, or filling in the blanks, diagram |
| 249 | Specifier %f: print as a floating point number | kept | Format specifiers, or filling in the blanks, diagram |
| 249 | Specifier %6f: floating point, at least 6 characters wide | kept | Format specifiers, or filling in the blanks, %6d explains the width |
| 250 | Specifier %.2f: floating point with 2 digits after the point | kept | Format specifiers, or filling in the blanks, diagram |
| 250 | Specifier %6.2f: floating point, at least 6 characters wide, 2 digits after the point | kept | Format specifiers, or filling in the blanks, the pencil exercise, and %8.2f in the diagram |
| 250 | Specifier %x: print in hexadecimal | kept | Format specifiers, or filling in the blanks, diagram |
| 250 | Specifier %c: print a character | kept | Format specifiers, or filling in the blanks, diagram |
| 250 | Specifier %s: print a string | kept | Format specifiers, or filling in the blanks, diagram |
| 250 | Example: int data=1234; then printf the label "output integer data=%d\r\n" with data | kept | Try it out |
| 250 | Warning: to use printf in Keil you must tick the MicroLIB option, otherwise nothing is output | kept | The library we left out, as a line in the Makefile |
| 250 | Figure: Keil's Options for Target window, Target tab, with Use MicroLIB ticked (the window shows an STM32F407ZG) | dropped | A Keil setting |
| 250 | printf is very widely used in STM32 development: variable values or other information can be printed to the serial assistant and looked at | kept | Try it out |
| 250 | Hardware: the same circuit as the last chapter's serial experiment, using STM32F1 USART1 and an LED indicator. Nothing more to say | dropped | Nothing new on the board |
| 250 | Goal of the program: print messages with printf to the serial assistant, while LED D1 keeps blinking to show the system is running | kept | The library we left out and Try it out |
| 250 | Program outline: (1) initialise USART1, (2) write the printf redirection code, (3) write main | kept | The library we left out and Try it out |
| 251 | The software is very simple: take the last chapter's serial program and add one printf redirection function | kept | The library we left out and Try it out |
| 251 | Project to open: folder 4 experiment programs, 1 basic experiments, "14-printf redirection" | dropped | Our own files |
| 251 | The USART1 initialisation function is the same as in the last chapter | kept | A screen that isn't there |
| 251 | Code listing: after initialising USART1, the same fputc function as on page 249 | kept | A screen that isn't there |
| 251 | When printf is used, fputc is called automatically, and fputc redirects output to USART1, so the data comes out of serial port 1 | kept | A screen that isn't there |
| 251 | Code listing: main includes system.h, SysTick.h, led.h and usart.h, with a header comment block (function main, no input, no output) | kept | Try it out |
| 252 | Code listing: variables u8 i=0, u16 data=1234, float fdata=12.34, char str[]="Hello World!" | kept | Try it out |
| 252 | Code listing: SysTick_Init(72), NVIC priority group 2 (commented as such), LED_Init(), USART1_Init(115200) | kept | Try it out |
| 252 | Code listing: in while(1), i increases; when i%50==0, LED1 toggles and five printf lines run; then delay_ms(10) | kept | Try it out |
| 252 | Code listing: printf of data with %d (decimal) | kept | Try it out |
| 252 | Code listing: printf of fdata with %0.2f | kept | Try it out |
| 252 | Code listing: printf of data with %X (hexadecimal, capital letters) | kept | Try it out |
| 252 | Code listing: printf of data with %o (octal) | kept | Try it out |
| 252 | Code listing: printf of str with %s | kept | Try it out |
| 252 | Main explained: first the hardware initialisation functions written earlier (SysTick, LED and so on), then USART1 with a baud rate of 115200 | kept | Try it out |
| 252 | Main explained: the while loop blinks the LED at 200 ms intervals and sends a series of messages through serial port 1 | kept | Try it out, every half second |
| 252 | Once you can redirect to USART1, redirecting to other serial ports is similar | kept | A screen that isn't there |
| 252 | Result: after compiling and downloading, LED DS0 keeps blinking, showing the program runs | kept | Try it out, the serial window from 21 |
| 252 | Open the serial debugging assistant supplied in folder 5 development tools, 4 common helper software, serial assistant (DingDing) | kept | Try it out, the serial window from 21 |
| 253 | Required first: wire correctly, USB cable from the PC to the USB download port of the "USB to serial" module on the board, with the P4 jumper fitted on the "USB to TTL and power" module | kept | Try it out, the serial window from 21 |
| 253 | Figure: SSCOM V5.13.1 showing the five lines repeating (1234, 12.34, 4D2, 2322, Hello World!), port COM3 USB-SERIAL CH340, baud rate 115200 highlighted | kept | Try it out, as text |
| 253 | Homework 1: print the nine-times multiplication table to the serial assistant with printf | kept | Your turn |
| 253 | Homework 2: print Yang Hui's triangle (Pascal's triangle) to the serial assistant with printf | kept | Your turn |
