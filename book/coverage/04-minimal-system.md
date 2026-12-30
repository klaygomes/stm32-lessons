# Coverage: chapter 04

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 38 | Chapter 4 is called "STM32 minimal system". The chip cannot work alone: it needs surrounding circuits. The simplest, most basic set that lets an STM32 work is called the minimal system | kept | Opening |
| 38 | Why learn it: in later projects the other hardware differs every time, but the minimal system stays the same, so some readers will build their own. The chapter gives the theory for doing that | kept | Opening |
| 38 | Chapter map: 4.1 what the minimal system is made of, 4.2 boot modes | dropped | The sidebar shows the sections |
| 39 | For the system to run properly, the minimal system must work stably. Its parts: (1) crystal circuit, (2) reset circuit, (3) power circuit, (4) download circuit | kept | Opening and the first lines of each section |
| 39 | Strictly, the minimal system is only the first three. The guide adds the fourth because with three the chip runs but cannot be given a new program; with the fourth you can program it as often as you like | kept | Opening and the first lines of each section |
| 39 | Role of the crystal: it gives the chip its clock, like a person's heart | kept | Opening and the first lines of each section |
| 39 | Role of reset: restarts the system, using the reset button, when it misbehaves or freezes | kept | Opening and the first lines of each section |
| 39 | Role of power: the chip has voltage requirements. Too high burns the chip, too low and the system will not run, so a suitable, stable supply circuit is very important | kept | Opening and the first lines of each section |
| 39 | An STM32 needs a clock to work and has its own internal high speed and low speed clock sources, but usually a crystal is added on the main crystal pins instead | kept | A heartbeat: the clock |
| 39 | On the STM32F103ZET6 the main crystal pins are pins 23 and 24 | kept | A heartbeat: the clock |
| 39 | The crystal value depends on the microcontroller. The STM32F103ZET6 runs at 0 to 72 MHz, and 8 MHz is the recommended crystal because it makes the clock calculations for the peripherals easy | kept | A heartbeat: the clock |
| 39 | If the crystal is wired straight to the pins the system is unstable, "because the crystal produces some inductance at start-up", so a capacitor is added at each end to remove the interference (this explanation is wrong: they are the load capacitors the oscillator needs) | kept | A heartbeat: the clock, corrected |
| 39 | The capacitors must be non-polarised, and their other ends go to a common ground | dropped | Only matters when you choose the parts yourself |
| 39-40 | The capacitor value depends on the crystal chosen, usually 10 to 33 pF. The board uses 22 pF. That completes the crystal circuit (the value follows the crystal's specified load capacitance, not its frequency) | kept | A heartbeat: the clock |
| 40 | Only if the crystal circuit is stable can the microcontroller keep working | kept | A heartbeat: the clock |
| 40-41 | Tip for reading schematics (in red, given twice): wires with the same net label are connected. Examples: the OSC_IN label at chip pin 23 and pin 2 of the 8 MHz crystal; the RESET pin of resistor R19 and pin 25 of the chip | kept | A heartbeat: the clock |
| 40 | Figure, 8 MHz circuit: crystal Y1 8 MHz, pin 2 on OSC_IN and pin 1 on OSC_OUT; resistor R7 1M across the crystal; capacitors C28 and C29, marked 22, from each side to ground (R7 is never mentioned in the text) | kept | A heartbeat: the clock, in words, without R7 |
| 40 | Same figure, chip side: VBAT pin 6, OSC_IN pin 23, OSC_OUT pin 24, NRST pin 25 (net RESET); OSC_IN and OSC_OUT boxed in red | kept | A heartbeat: the clock, without the VBAT pin |
| 40-41 | Same figure, not mentioned in the text: backup supply for VBAT. D1 1N4148 from VCC3.3 and D2 1N4148 from battery BAT1 both feed pin 6 (the higher source wins); C3, marked 104, from pin 6 to ground; BAT1 negative to ground | dropped | The original never explains them either; not needed to use the board |
| 40-41 | Same figure, not mentioned in the text: analog supply. VCC3.3 through R5 10R feeds Vref+ (pin 32) and VDDA (pin 33), with C5 and C6, both 104, to ground; Vref- (pin 31) and VSSA (pin 30) to ground | dropped | The original never explains them either; not needed to use the board |
| 40 | The RTC (real-time clock) is another part of the chip that needs a crystal. A later chapter covers it, so ignore it for now. It usually gets an external 32.768 kHz crystal | kept | A heartbeat: the clock, in words |
| 40 | Figure, 32.768 kHz circuit: crystal Y2 32.768 kHz, pin 1 on OSC32_IN and pin 2 on OSC32_OUT; C26 and C27, marked 10, from each side to ground. OSC32_IN is PC14 (pin 8), OSC32_OUT is PC15 (pin 9), boxed in red | kept | A heartbeat: the clock, in words |
| 40 | Same figure, incidental detail around the crystal: the chip is labelled STM32F103ZET6; BOOT0 is pin 138; several VSS pins (16, 38, 51, 61, 71 and more, cut off) tied together to ground; small capacitors C11, C12 (104) and more across the supply; the PD0 to PD15 pins with their board net names | dropped | Incidental details of the drawing |
| 41 | Why reset is needed: even with the clock running, the system can crash or hang. Comparison: a sick person sees a doctor and takes medicine to get well; reset is how the chip "comes back to life" | kept | Starting over: the reset |
| 41 | The STM32 has a reset pin, NRST. Reset is active low: hold the pin low for a short time | kept | Starting over: the reset |
| 41 | Two usual ways: manual reset with a button, and power-on reset, which happens by itself when power is applied | kept | Starting over: the reset |
| 41 | Manual reset is made of a button, a capacitor and a resistor. Pressing the button connects NRST straight to GND; releasing it disconnects GND and the resistor pulls NRST high again | kept | Starting over: the reset |
| 41 | Power-on reset uses RC charging: at power-on the capacitor passes GND straight to NRST, then charges slowly; when full, the resistor holds NRST high | kept | Starting over: the reset |
| 41 | The guide says "here we use manual reset", and that we hardly ever press it unless the system crashes (the drawn circuit also gives power-on reset, and the chip has its own built in) | kept | Starting over: the reset, corrected |
| 41 | Figure, reset circuit: R19 10K from VCC3.3 to net RESET; button RST from RESET to ground; capacitor C32, marked 104, from RESET to ground. Beside it, the chip pins again with RESET at pin 25 (NRST) boxed | kept | Figure fig-reset |
| 41 | Every electronic device needs a suitable power supply, as a person needs food; without it the system does not work | kept | Opening and Food: the power supply |
| 41-42 | The STM32 operating voltage is 1.8 to 3.3 V (wrong: 2.0 to 3.6 V). Usually 3.3 V DC is used, connected to the chip's power pins | kept | Food: the power supply, corrected |
| 42 | Figure, power circuit, input side: jack DC_IN (also labelled POWER), pin 1 on VCC, pins 2 and 3 on ground; double-pole power switch POWER, both poles from VCC, both "on" contacts joined to VCC5, the other two contacts unused | kept | Figure fig-power, simplified |
| 42 | Figure, regulator: V1 1117-3.3, IN pin 3 on VCC5, ground pin 1, OUT pins 2 and 4 on VCC3.3; C8 (104) on the input; C7 (10 uF) and C9 (104) on the output | kept | Figure fig-power, without its capacitors |
| 42 | Figure, power light: LED D3 (drawn green) in series with R6 1K from VCC3.3 to ground | kept | Figure fig-power, simplified |
| 42 | Figure, power headers: J3 pins 2, 4, 6 are VCC5 and pins 1, 3, 5 ground; J4 pins 2, 4, 6 are VCC3.3 and pins 1, 3, 5 ground | kept | Food: the power supply, without the pin numbers |
| 42 | DC_IN is the power input. Plug in the supply and switch on POWER to get 5 V (the jack has no regulator of its own, so the supply must itself be 5 V, which the chapter never warns about) | kept | Food: the power supply, with a warning about 5 V |
| 42 | The V1 regulator turns the 5 V into 3.3 V DC for the STM32 system and external parts | kept | Food: the power supply |
| 42 | J3 (5 V) and J4 (3.3 V) are spare terminals for powering external modules | kept | Food: the power supply |
| 42 | The board has two "MiniUSB" connectors, USB1 and USB2 (they are micro-USB) | kept | Food: the power supply |
| 42 | USB1 has two uses: 5 V power input, and the STM32's own USB device ("Slave USB") port | kept | Food: the power supply and the tips |
| 42-43 | USB2 has two uses: 5 V power input, and the program download port (USB to serial) | kept | Food: the power supply and the tips |
| 42 | Figure "USB Slave", USB1: pin 1 VBUS to VCC (boxed); pin 2 D- through R3 10R to USB_D-; pin 3 D+ through R2 10R to USB_D+, with R1 1.5K from D+ to VCC3.3; pin 4 GND and the two shell pins (both numbered 5) to ground | dropped | Pin details of the connectors |
| 42 | Figure, USB2 beside it: pin 1 VBUS to VCC (boxed), pin 2 D-, pin 3 D+, pin 4 not connected, pin 5 ground | dropped | Pin details of the connectors |
| 42 | Both connectors' power is the net VCC. After the switch it is VCC5, and the 3.3 V regulator makes 3.3 V for the system and surrounding circuits. So either connector can power the board | kept | Figure fig-power |
| 42 | The reason for the download circuit was given earlier. Programs are written by a PC and its software, which send the xxx.HEX file made by the compiler into the chip through its serial port | kept | Where do I start? |
| 43 | Laptops today have no RS232 port, so a USB to TTL serial chip makes the data path between PC and microcontroller | moved | 2: that chapter introduces the USB to serial chip |
| 43 | The usual chips are CH340G or CH340C (called "level conversion"). CH340G needs an external 12 MHz crystal; CH340C has its clock built in. The board uses the CH340C | dropped | How the translator chip gets its clock does not matter to the reader |
| 43 | Figure "USB USART": USB2 to CH340C (U4). Pin 1 GND, 2 TXD, 3 RXD, 4 V3 with capacitor C3 (103) to ground, 5 UD+ on D+, 6 UD- on D-, 16 VCC on VCC with C30 (104) to ground; pins 7 to 12 and 15 unconnected (XI, XO, CTS#, DSR#, RI#, DCD#, R232) | dropped | Pin details of the translator chip |
| 43 | Same figure, auto download: RTS# (pin 14) through R10 10K to the base of PNP transistor TP1 (marked 2TY), emitter VCC3.3, collector BOOT0, with R11 1M from BOOT0 to ground. DTR# (pin 13) through R17 10K to the base of TP2 (2TY), emitter RESET, collector ground | kept | The cat on the keyboard and fig-auto-load, in words |
| 43 | Same figure, jumper header P4 (USART1): pin 1 USART1_RX (PA10), pin 2 CH340 TXD; pin 3 USART1_TX (PA9), pin 4 CH340 RXD | kept | The cat on the keyboard |
| 43 | USB2 is the download port. Its D- and D+ go to the CH340's D- and D+, and the CH340's TXD and RXD go to STM32 serial port 1 (PA9, PA10) | kept | The cat on the keyboard |
| 43 | The connection is not direct: it goes through header P4. So the board's USB can download programs, and also act as a stand-alone USB to TTL module, to program other microcontrollers or debug external serial devices such as Wi-Fi, Bluetooth and GPS | kept | The cat on the keyboard |
| 43 | Important too: with P4, STM32 serial port 1 can be kept free of interference from the CH340 | kept | The cat on the keyboard |
| 43 | USB2 is a download port and also a serial communication port (serial download is serial communication) | moved | 2: USB2 and its three jobs |
| 43 | USB2 can power the board: its pin 1 is 5 V, so a USB cable is enough | moved | 2: USB2 and its three jobs |
| 43 | Tip: if the supplied USB cable is faulty, an Android phone data cable works, the connectors are compatible | moved | 2: Plug it in, about cables |
| 43 | When the power switch is on, the power light comes on, showing the supply is fine | moved | 2: Plug it in |
| 43 | BOOT0 and RESET are connected through transistors to the CH340's RTS and DTR pins, so that the PC software can reset the chip and run the program automatically when downloading. This needs the boot modes, explained later | kept | The cat on the keyboard |
| 43 | Besides serial download, the STM32 also supports JTAG/SWD. The chip has the JTAG/SWD pins built in, and with a matching debug probe you can download programs and debug on the running chip | kept | The other way: a debugger |
| 43-44 | JTAG uses 5 pins and SWD only 2. The 2 SWD pins are among the JTAG ones, so the board has a standard 2x10 pin JTAG connector | kept | The other way: a debugger |
| 44 | Figure "JTAG", connector JTAG1: 1 and 2 VDD to VCC3.3; 3 TRST (JTRST), 5 TDI (JTDI), 7 TMS/SWDIO (JTMS), 9 TCK/SWCLK (JTCK), 13 TDO/SWO (JTDO), 15 RESET# (RESET); 11, 17, 19 not connected; even pins 4 to 20 ground | dropped | Pin tables for a debugger; the text names the wires that matter |
| 44 | Same figure, resistors: RP2 (four 10K) pulls JTRST, JTDI and JTMS up to VCC3.3 and JTCK down to ground; R22 10K pulls JTDO up | dropped | Pin tables for a debugger; the text names the wires that matter |
| 44 | Figure, chip pins for debug (boxed): JTMS PA13 (pin 105), JTCK PA14 (109), JTDI PA15 (110), JTDO PB3 (133), JTRST PB4 (134). The pins are shared with other board signals: W_LED and MPU_INT on PA15, FIFO_WEN on PB3, FIFO_RCLK on PB4 | dropped | Pin tables for a debugger; the text names the wires that matter |
| 44 | Same figure: the neighbouring pins show BOOT1 on PB2 (pin 48), shared with T_MISO, and RESET on NRST (pin 25) | dropped | Pin tables for a debugger; the text names the wires that matter |
| 44 | All the marked pins except RESET are standard JTAG pins | dropped | A detail of the JTAG standard |
| 44 | Question: if your probe has only SWD, how do you connect it to the board's JTAG connector? Answer: the back of the board labels the SWD pins; wire those to the probe (the text does not mention that ground must be connected too) | kept | The other way: a debugger |
| 44 | Why also wire RESET: so the program resets and runs by itself after downloading with a probe. This needs a setting under the "magic wand" button in Keil5, explained in a later chapter | kept | Broccoli note in The other way: a debugger, without the Keil setting |
| 44 | Advice: when making your own minimal system, follow the board's circuits for a better chance of success | kept | Opening |
| 44-45 | STM32F1 has three boot modes, selected by the BOOT[1:0] pins | kept | Where do I start? and fig-boot |
| 45 | Table: BOOT1 X, BOOT0 0: main Flash is the boot area. BOOT1 0, BOOT0 1: system memory is the boot area. BOOT1 1, BOOT0 1: internal SRAM is the boot area | kept | Where do I start? and fig-boot |
| 45 | To download over serial, BOOT0 must be 1 and BOOT1 0 | kept | Where do I start? and fig-boot |
| 45 | To have code run as soon as reset is pressed, BOOT0 must be 0; BOOT1 can be anything | kept | Where do I start? and fig-boot |
| 45 | The board has a one-key download circuit: the serial DTR and RTS signals set BOOT0 and RST automatically, so the user switches nothing by hand; the download software does it | kept | The cat on the keyboard |
| 45 | The board also has a circuit for switching the BOOT levels by hand | kept | Where do I start? |
| 45 | Figure "BOOT": 6-pin header. Pins 1 and 2 ground, pins 5 and 6 VCC3.3; pin 4 through R20 10K to BOOT0; pin 3 through R21 2K to BOOT1 | kept | Where do I start? |
| 45 | As shipped, BOOT1 and BOOT0 are both jumpered to GND (on the figure: caps on 1-3 and 2-4), so the STM32 runs from Flash by default | kept | Where do I start? |
| 45 | During a download with the guide's software, the CH340 drives RTS low, which makes BOOT0 high, and serial download takes place. Afterwards RTS goes high, BOOT0 goes low, and the chip runs from Flash (the text leaves out the DTR reset pulse that both steps need) | kept | Figure fig-auto-load, corrected |
| 45 | Homework: the page has a "homework" heading with nothing under it | dropped | The original has no homework here; we added our own |
