# Coverage: chapter 37

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 437 | Chapter 37 is called "Infrared remote control experiment" | kept | The introduction and Zap! |
| 437 | The board comes with an integrated infrared receiver and a remote control; this chapter decodes the remote | kept | The introduction and Zap! |
| 437 | Decoding uses the external interrupt | kept | An interrupt and a timer and Zap! |
| 437 | What the program does: decode the key codes with an external interrupt, print them, blink DS0 | kept | An interrupt and a timer and Zap!; no steady blink, DS0 changes with each key |
| 437 | Reading: the external interrupt experiment | kept | An interrupt and a timer |
| 437 | Chapter map: 37.1 infrared remote, 37.2 hardware, 37.3 software, 37.4 results | dropped | Our page has its own contents list |
| 438 | Visible colours by wavelength, red to violet; red is 0.62 to 0.76 um, violet 0.38 to 0.46 um | kept | The introduction, in plain words |
| 438 | Shorter than violet is ultraviolet, longer than red is infrared; remotes use near infrared from 0.76 to 1.5 um | kept | The introduction, in plain words |
| 438 | Infrared remote is wireless, contactless, noise resistant, reliable, low power, cheap and easy, so home appliances and computers use it | kept | The introduction |
| 438 | Infrared cannot pass walls, so products of the same kind can share frequencies and codes without disturbing the neighbours | kept | Before you go on, take a guess |
| 438 | It is invisible and its short wavelength does not disturb other appliances or radio equipment | kept | The introduction |
| 438 | A system has two parts: transmitter and receiver | kept | The introduction |
| 438 | The remote is made of keypad, encoder, power and infrared emitting circuits | kept | The introduction, only that there is a light at the front |
| 438 | The emitter is an infrared LED: a special material makes it give infrared instead of visible light | kept | The introduction, only that there is a light at the front |
| 438-439 | Common emitters are around 940 nm, look like ordinary LEDs, clear or dark, and can be seen on the remote | kept | The introduction, only that there is a light at the front |
| 439 | Figure: the remote (21 keys, marked YK-002) and clear and black infrared LEDs | kept | Zap!, in words |
| 439 | Codes are sent on a carrier to resist noise and save power, commonly 38 kHz | kept | How do you talk in a room full of light? |
| 439 | 38 kHz comes from the 455 kHz crystal divided by 12 (37.9 kHz) | dropped | How remotes are built is not needed here |
| 439 | Other systems use 36, 40 or 56 kHz, set by the transmitter's crystal | dropped | How remotes are built is not needed here |
| 439 | The code modulates the carrier, is buffered and amplified, and drives the LED | dropped | How remotes are built is not needed here |
| 439 | Common codings: NEC (called PWM, pulse width modulation) and Philips RC-5 (called PPM, pulse position, coded by the gaps between bursts) | kept | Short break, long break, only NEC |
| 439 | To build a receiver you must know the remote's coding and carrier, to choose the receiver and the decoding | kept | Zap!, Broccoli |
| 439 | The supplied remote uses NEC | kept | Zap! |
| 439 | NEC feature: 8-bit address and 8-bit command | kept | Short break, long break |
| 439 | NEC feature: address and command are each sent twice for reliability | kept | Short break, long break |
| 439 | NEC feature: pulse position modulation, with the carrier's duty cycle telling 0 from 1 | dropped | The original calls it by different names; ours is short and long breaks |
| 439 | NEC feature: 38 kHz carrier | kept | How do you talk in a room full of light? |
| 439 | NEC feature: bit time 1.125 ms or 2.25 ms | kept | An interrupt and a timer |
| 439 | Bit definition: a 560 us carrier burst, then 1680 us of silence for a 1 (2.25 ms total) or 560 us for a 0 (1.125 ms) | kept | An interrupt and a timer |
| 439-440 | The receiver output is low during a burst and high otherwise, so at its pin a 1 is 560 us low plus 1680 us high and a 0 is 560 us low plus 560 us high | kept | How do you talk in a room full of light? and Short break, long break |
| 440 | Therefore the length of the high level tells 0 from 1 | kept | Short break, long break |
| 440 | Figure: NEC bit 0 and bit 1 timing | kept | Short break, long break |
| 440 | Frame: leader, address, inverted address, command, inverted command | kept | Short break, long break |
| 440 | The leader is 9 ms low and 4.5 ms high; each field is 8 bits, least significant first | kept | Short break, long break |
| 440 | The inverted copies add reliability and can be used as a check | kept | Short break, long break |
| 440 | Figure: full frame with 9 ms, 4.5 ms, address bits C0 to C7, inverted, command D0 to D7, inverted | kept | Short break, long break |
| 440 | Repeat code: 9 ms low, 2.5 ms high, 0.56 ms low, 97.94 ms high, sent while the key stays held after a frame | kept | Short break, long break, with 2.25 ms like in the NEC description |
| 440 | Counting repeat codes tells how long or how many times the key was pressed | kept | Your turn |
| 440 | The receiving side is receiver circuit, decoder, power and application | kept | How do you talk in a room full of light? |
| 440 | The receiver turns infrared into an electric signal, amplifies, limits, detects and shapes it into pulses for the microcontroller | kept | How do you talk in a room full of light? |
| 440 | Ready-made receiver modules are the usual choice, in a metal shielded or a plastic package, with three pins VDD, GND, VOUT | dropped | The receiver is already on the board |
| 440 | Figure: the two kinds of receiver module | dropped | The receiver is already on the board |
| 440 | Facing the bulge of the receiver, pins left to right are 1 VOUT, 2 GND, 3 VDD | dropped | The receiver is already on the board |
| 441 | Since the output idles high and goes low on a burst, trigger an interrupt on the falling edge and time the high levels to get 0 or 1 | kept | An interrupt and a timer |
| 441 | For more, see the external interrupt experiment, or search online | kept | An interrupt and a timer, linked to 18 |
| 441 | Hardware used: LED DS0, serial port 1, remote and receiver; LED and serial circuits were covered before | kept | Zap!; no steady blink, DS0 changes with each key |
| 441 | The remote is an external part; only the receiver is on the board | kept | Zap! |
| 441 | Figure: schematic "IRED": IR1 pin 1 OUT to net IRED, pin 2 Vss to GND, pin 3 Vdd to VCC3.3 | kept | An interrupt and a timer |
| 441 | Figure: chip pin list, IRED on PB9 | kept | An interrupt and a timer |
| 441 | The receiver output goes to PB9; the internal pull-up saves a resistor, though a 10K could be added | kept | An interrupt and a timer |
| 441 | PB9 is set up as an external interrupt and decoded following NEC | kept | An interrupt and a timer |
| 441 | Roles: DS0 shows the program runs, the remote sends codes, the receiver gets them, serial port 1 prints them | kept | Zap!; no steady blink, DS0 changes with each key |
| 442 | What the software does: decode with the external interrupt, print, blink DS0 | kept | Zap!; no steady blink, DS0 changes with each key |
| 442 | Outline: PB9 clock and EXTI mapping, decoding function in the EXTI handler, main | kept | An interrupt and a timer and Zap! |
| 442 | Project "29 infrared remote" adds hwjs.c (decoder) and the library file stm32f10x_exti.c with its header path; EXTI functions live there | kept | An interrupt and a timer and Zap! |
| 442-443 | Code: Hwjs_Init: GPIOB and AFIO clocks, PB9 input with pull-up, map EXTI line 9, clear pending, falling-edge interrupt, NVIC channel EXTI9_5 with preemption 0 and sub priority 1 | kept | An interrupt and a timer |
| 443 | Text: the init sequence, noting that PB9 uses the EXTI9_5_IRQn channel | kept | An interrupt and a timer |
| 443 | Once initialized, each falling edge on PB9 fires the interrupt, which times the high levels to find the leader, the 0s and the 1s | kept | An interrupt and a timer, with the time from edge to edge |
| 443-444 | Code: EXTI9_5_IRQHandler: loop while the pin is high timing it: 250 or more ends; 200 to 249 is the leader; 60 to 89 is a 1; 10 to 49 is a 0; after the leader shift bits into hw_jsm, set hw_jsbz after 32 bits; clear the pending bit | kept | An interrupt and a timer, with the time from edge to edge |
| 444-445 | Code: HW_jssj: count the high time in steps of about 20 us, giving up at 250 | kept | An interrupt and a timer, with the time from edge to edge |
| 445 | The text explains the count, the leader test, that bits are stored in hw_jsm (said to be low bit first), and that hw_jsbz is set after 32 bits | kept | An interrupt and a timer, with the time from edge to edge |
| 445 | Tip: compare against a range around each nominal time, not an exact value, to tolerate noise | kept | An interrupt and a timer |
| 445-446 | Code: main: set up SysTick, priority group 2, LED, USART1 at 115200 and Hwjs_Init | kept | Zap! |
| 446 | Code: main loop: when hw_jsbz is set, clear it, print hw_jsm as 8 hex digits and clear it; toggle DS0 every 20 passes of 10 ms | kept | Zap!; no steady blink, DS0 changes with each key |
| 446 | The text repeats the flow of main | kept | Zap! |
| 446 | Result: DS0 blinks; pressing a remote key prints the decoded word (address, inverted address, command, inverted command) | kept | Zap!; no steady blink, DS0 changes with each key |
| 446 | To see the output: the serial assistant on the disc, USB cable to the USB to serial port, jumper caps on P4 | moved | 21: Your board says hello |
| 447 | Figure: serial terminal at 115200 showing the received code 00FF9867 | kept | Can you spot the bug?, the word 00FF9867 |
| 447 | On the supplied remote every key has the same address bytes; only the command and its inverse differ | kept | Zap! |
| 447 | Knowing the command gives its inverse, so to control other things compare the command | kept | Zap! |
| 447 | Homework: control the board's 2 LEDs and the buzzer with the remote; hint: compare the decoded data | kept | Your turn |
