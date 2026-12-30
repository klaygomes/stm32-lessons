# Coverage: chapter 18

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 184 | Chapter 18 is called "External interrupt experiment" | kept | Title and opening |
| 184 | Recap: the last chapter introduced STM32F10x interrupts; now external interrupts | kept | Title and opening |
| 184 | Goal: same as the button experiment (buttons control LEDs), but done with external interrupts | kept | Title and opening |
| 184 | Reading to refer to: "STM32F10x Reference Manual (Chinese)", chapter 9, interrupts and events | kept | From the pin to the bell, link to the manual |
| 184 | Chapter map: 18.1 introducing external interrupts, 18.2 EXTI configuration steps, 18.3 hardware design, 18.4 software design, 18.5 results | dropped | The sidebar shows the sections |
| 185 | EXTI, the external interrupt/event controller, has up to 20 edge detectors that generate event or interrupt requests | kept | From the pin to the bell and Up or down?, with the right number of wires |
| 185 | Each input line can be configured on its own: type (interrupt or event) and trigger (rising, falling or both edges), and can be masked on its own | kept | From the pin to the bell and Up or down?, with the right number of wires |
| 185 | The block diagram holds the core of EXTI; once understood, programming is much clearer | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 185 | Figure: EXTI block diagram with numbered red boxes. APB bus and peripheral interface (clocked by PCLK2) above the interrupt mask, pending request, software interrupt event, rising trigger and falling trigger registers; 1 input line, 2 edge detect circuit, 3 OR gate, 4 AND gate (mask and pending) leading to 5 "to NVIC"; 6 AND gate with event mask register, 7 pulse generator, 8 output; 9 marks the "20" on the buses | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 185 | The "20" on the signal lines means there are 20 identical circuits, matching the 20 interrupt/event lines. Understand one and the other 19 are the same | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 185 | EXTI has two functions, interrupts and events, which differ in hardware | kept | Let's connect the wires, EXTI_Mode_Event |
| 185 | The paths split at point 3: 3-4-5 makes an interrupt, 3-6-7-8 makes an event | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 186 | Interrupt path is 1-2-3-4-5 | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 186 | Point 1, input line: 20 input lines, which registers can set to any GPIO or some peripheral events (explained later). The input is normally a signal whose level changes | kept | From the pin to the bell |
| 186 | Point 2, edge detector: the rising and falling trigger selection registers choose the edges. A detected edge sends 1 to circuit 3, otherwise 0. Rising only, falling only or both | kept | Up or down? |
| 186 | Point 3, OR gate: one input from the edge detector, one from the software interrupt event register; either one at 1 gives 1 | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 186 | The software interrupt event register lets software start an interrupt/event line, very useful in some places | moved | 17: Ring your own bell does the same with the NVIC |
| 186 | Point 4, AND gate: inputs from circuit 3 and the interrupt mask register; both must be 1. So the mask register decides whether an interrupt happens | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 186 | The output of circuit 3 is stored in the pending register: a 1 sets the matching pending bit | kept | Four short visits to the door, the note |
| 186 | Point 5: the pending register content goes into the NVIC, giving control of the system interrupt event | kept | From the pin to the bell |
| 186 | Event path is 1-2-3-6-7-8; 1 to 3 are shared and it diverges after 3 | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 186 | Point 6, AND gate: circuit 3 output and event mask register. Mask 0: output always 0. Mask 1: output follows circuit 3. So the event mask decides whether an event happens | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 187 | Point 7, pulse generator: fed only by circuit 6; emits one pulse when 6 is active | dropped | The gates inside; we follow one press from the pin to the handler, see What we changed |
| 187 | Point 8, pulse signal: end of the event path, used by other peripherals such as timers and ADCs, usually to start a conversion | kept | Let's connect the wires, EXTI_Mode_Event |
| 187 | Summary: the interrupt path ends in the NVIC and runs a service function (software level); the event path ends in a pulse to other peripherals (hardware level) | kept | Let's connect the wires, EXTI_Mode_Event |
| 187 | Note: the top of the diagram shows the peripheral interface is clocked by PCLK2 (APB2), so take care later when enabling the EXTI clock | kept | Let's connect the wires, corrected: only AFIO needs a clock |
| 187 | Section 18.1.3: external interrupt/event line mapping | kept | From the pin to the bell |
| 187 | EXTI has 20 interrupt/event lines | kept | From the pin to the bell |
| 187 | Figure (table): lines 0 to 15 are input interrupts for external IO pins; line 16 PVD output; line 17 RTC alarm event; line 18 USB OTG FS wakeup event; line 19 Ethernet wakeup event | kept | From the pin to the bell |
| 187 | Only 16 lines serve IO pins but the STM32F103 has far more than 16 pins. Since each port has 16 pins, each port's pins 0 to 15 map to lines EXTI0 to EXTI15 | kept | From the pin to the bell |
| 187 | GPIOx.0 to GPIOx.15 (x = A to G) map to EXTI0 to EXTI15, so each line has up to 7 pins, for example PA0, PB0, PC0, PD0, PE0, PF0, PG0 | kept | From the pin to the bell |
| 187 | A line can connect to only one pin at a time. The EXTIx[3:0] bits in AFIO external interrupt configuration register 1 choose the port | kept | From the pin to the bell |
| 187 | The mapping functions are in stm32f10x_gpio.c and .h, so that file must be in the project (the library template already has it) | dropped | That file is on the list of every project already |
| 188 | Figure: GPIO to EXTI mapping. Three multiplexers: PA0 to PG0 into EXTI0 (EXTI0[3:0] in AFIO_EXTICR1), PA1 to PG1 into EXTI1 (AFIO_EXTICR1), dots, PA15 to PG15 into EXTI15 (EXTI15[3:0] in AFIO_EXTICR4) | kept | From the pin to the bell, in words |
| 188 | Section 18.2: how to configure external interrupts with library functions. EXTI functions are in stm32f10x_exti.c and .h | kept | And main does nothing, the Makefile |
| 188 | Step 1: enable the IO port clocks and set the pins as inputs. The chapter uses the board's 4 buttons; same setup as in the button chapter | kept | Let's connect the wires |
| 188 | Step 2: enable the AFIO clock and map pins to lines | kept | Let's connect the wires |
| 188 | Warning: whenever external interrupts are used, the AFIO clock must be enabled first; AFIO sits on APB2 | kept | Let's connect the wires |
| 188 | Code listing: RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE) | kept | Let's connect the wires |
| 189 | Code listing: prototype void GPIO_EXTILineConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource) | kept | Let's connect the wires |
| 189 | Code listing: example GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0) connects PA0 to line 0; other lines are similar | kept | Let's connect the wires |
| 189 | Step 3: set priority grouping (NVIC) and enable the interrupt, since the EXTI interrupt path ends in the NVIC, which calls the service function | kept | Let's connect the wires |
| 189 | NVIC configuration was covered in the previous chapter and is not repeated; go back if unsure | kept | Let's connect the wires |
| 189 | Code listing: NVIC example for EXTI0_IRQn, preemption 2, sub-priority 3, enabled, then NVIC_Init | kept | Let's connect the wires |
| 189 | Step 4: initialise EXTI and choose the trigger | kept | Let's connect the wires |
| 189 | Code listing: prototype void EXTI_Init(EXTI_InitTypeDef* EXTI_InitStruct) | kept | Let's connect the wires |
| 189 | Code listing: EXTI_InitTypeDef with EXTI_Line, EXTI_Mode, EXTI_Trigger, EXTI_LineCmd | kept | Let's connect the wires |
| 189 | EXTI_Line: which interrupt/event line, EXTI0 to EXTI20, see the table above | kept | Let's connect the wires |
| 189 | EXTI_Mode: interrupt mode EXTI_Mode_Interrupt or event mode EXTI_Mode_Event | kept | Let's connect the wires |
| 190 | EXTI_Trigger: EXTI_Trigger_Rising, EXTI_Trigger_Falling or EXTI_Trigger_Rising_Falling | kept | Let's connect the wires |
| 190 | EXTI_LineCmd: ENABLE or DISABLE the line; we need it enabled | kept | Let's connect the wires |
| 190 | Step 5: write the EXTI service function. All handler names are in the startup file; look there if unsure | kept | Let's connect the wires |
| 190 | Code listing: handler names EXTI0 to EXTI4_IRQHandler, EXTI9_5_IRQHandler, EXTI15_10_IRQHandler | kept | Up or down? |
| 190 | Warning: lines 0 to 4 have their own functions; lines 5 to 9 share one, lines 10 to 15 share another. Take care when writing them | kept | Up or down? |
| 190 | Section 18.3, hardware design: see the hardware design in the button chapter | moved | 16: Four yellow buttons |
| 190 | When a button is pressed the pin level changes, so configuring that pin's external interrupt is enough to trigger one | kept | Up or down? |
| 190 | Section 18.4, software design: control the LEDs and the buzzer with external interrupts | kept | Let's connect the wires |
| 190 | Program outline: (1) initialise EXTI for the pins, (2) write the EXTI interrupt functions, (3) write main | kept | Let's connect the wires |
| 190 | EXTI initialisation was already explained in the configuration steps | kept | Let's connect the wires |
| 191 | Open the project "\4--experiment programs\1--basic experiments\10-external interrupt experiment" (path printed in red) | dropped | Our own files |
| 191 | The project adds exti.c to the APP group and stm32f10x_exti.c to the StdPeriph_Driver group | kept | And main does nothing, the Makefile |
| 191 | Tip: external interrupts require stm32f10x_exti.c in the project and its header path included | kept | And main does nothing, the Makefile |
| 191 | Section 18.4.1: EXTI initialisation function | kept | Let's connect the wires |
| 191 | Code listing, My_EXTI_Init(): header comment, NVIC and EXTI structures, AFIO clock on, GPIO_EXTILineConfig for PE2, PE3, PE4 and PA0 | kept | Let's connect the wires |
| 191 | Code listing: NVIC setup for EXTI0_IRQn, preemption 2, sub-priority 3 | kept | Let's connect the wires |
| 192 | Code listing: NVIC setup for EXTI2_IRQn (preemption 2, sub 2), EXTI3_IRQn (2, 1) and EXTI4_IRQn (2, 0) | kept | Let's connect the wires |
| 192 | Code listing: EXTI_Line0 as interrupt, rising edge, enabled; EXTI_Line2\|EXTI_Line3\|EXTI_Line4 as interrupt, falling edge, enabled | kept | Let's connect the wires |
| 192 | Explanation: AFIO clock first, then the 4 button pins are mapped to their lines; buttons are on PA0, PE2, PE3, PE4 | kept | Let's connect the wires |
| 192 | The 4 buttons use 4 lines belonging to different interrupt channels, so each is configured separately | kept | Let's connect the wires |
| 192 | The sub-priorities of the 4 channels are 0 to 3, so the NVIC uses group 2; the grouping call is one line in main | kept | Let's connect the wires |
| 193 | Code listing: NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2) | kept | Let's connect the wires |
| 193 | Line 0 triggers on the rising edge and lines 2 to 4 on the falling edge, because KEY_UP is active high and the other 3 buttons are active low (from the button chapter) | kept | Let's connect the wires |
| 193 | If you can configure one EXTI line, the others are similar | kept | Let's connect the wires |
| 193 | Section 18.4.2: EXTI interrupt function | kept | Four short visits to the door |
| 193 | After EXTI initialisation the interrupts are already on; pressing any button triggers one interrupt and runs the service function | kept | Four short visits to the door |
| 193 | KEY_UP on PA0 is used as the worked example; the other buttons' functions are similar | kept | Four short visits to the door |
| 193 | Code listing, EXTI0_IRQHandler: if EXTI_GetITStatus(EXTI_Line0)==1, (delay_ms(10) commented out), if KEY_UP==1 then LED2=0; then EXTI_ClearITPendingBit(EXTI_Line0) | kept | Four short visits to the door |
| 193 | PA0 is on line EXTI0, so the handler is EXTI0_IRQHandler | kept | Four short visits to the door |
| 193 | Inside the handler we check the flag to make sure the interrupt really happened | kept | Up or down?, who rang on a shared bell |
| 193 | Code listing: EXTI_GetITStatus(EXTI_Line0) | kept | Up or down?, who rang on a shared bell |
| 194 | The parameter is the line to check, EXTI_Line0 to EXTI_Line20 | dropped | The reader picks from the names in the header |
| 194 | Returns SET if the line has an interrupt, otherwise RESET; SET can be written 1 and RESET 0 | dropped | The example in the text says how to ask |
| 194 | Clear the interrupt flag before leaving the service function | kept | Four short visits to the door |
| 194 | Code listing: EXTI_ClearITPendingBit(EXTI_Line0) | kept | Four short visits to the door |
| 194 | The library also has EXTI_GetFlagStatus and EXTI_ClearFlag, similar to the two above. Difference: GetITStatus first checks that the interrupt is enabled, GetFlagStatus reads the flag directly | dropped | The second pair of functions is hardly ever needed |
| 194 | The handler calls delay_ms for software debouncing; if there is no bounce the line can be commented out | kept | Can you spot the bug?, corrected |
| 194 | If KEY_UP really is pressed, light the LED | dropped | See What we changed |
| 194 | Section 18.4.3: main function | kept | And main does nothing |
| 194 | Code listing, main: includes; u8 i=0; SysTick_Init(72), priority group 2, LED_Init, KEY_Init, BEEP_Init, My_EXTI_Init, start of while(1) | kept | And main does nothing |
| 195 | Code listing continued: i++, every 20th count toggle LED1, delay_ms(10) | kept | And main does nothing |
| 195 | main first sets NVIC group 2: 2 bits for preemption and 2 for response. Every interrupt in this course uses this setting, so it is not repeated later | moved | 17: Sharing out four bits |
| 195 | main then initialises port clocks and pins, calls the EXTI initialisation, and loops, blinking D1 at 200 ms intervals | kept | And main does nothing |
| 195 | Question readers may ask: why is there no button-to-LED control in main? Because My_EXTI_Init mapped the pins and set the triggers; pressing a button enters the matching handler, which does the LED control | kept | And main does nothing |
| 195 | Section 18.5, result: after compiling and downloading, DS0 blinks, showing the program runs | kept | And main does nothing |
| 195 | KEY_UP lights DS1; KEY1 turns DS1 off | kept | And main does nothing |
| 195 | KEY2 sounds the buzzer; KEY0 stops it | kept | And main does nothing |
| 195 | Homework 1: use external interrupts to adjust the buzzer's tone and volume. Hint: similar to the button chapter, handled with external interrupts | kept | Your turn, with the light, see What we changed |
