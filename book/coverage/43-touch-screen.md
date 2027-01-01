# Coverage: chapter 43

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 597 | Chapter 43 is called "Touch screen experiment" | kept | The title and the introduction |
| 597 | The LCD gives output; a touch screen is a good input device, as in phones and tablets | kept | The title and the introduction |
| 597 | The board has no touch controller of its own; touch comes with an external LCD module that has a touch panel | kept | The title and the introduction |
| 597 | What the program does: a drawing board using the resistive or capacitive panel of the TFTLCD module | kept | The introduction and Paint! |
| 597 | Reading: touch chip datasheets on the disc | dropped | We tell what's needed here |
| 597 | Chapter map: 43.1 touch screens, 43.2 hardware, 43.3 software, 43.4 results | dropped | Our page has its own contents list |
| 598 | A touch panel turns a touch position into coordinates; two main types, resistive and capacitive | kept | A sandwich that you can press |
| 598 | Resistive panel turns the (X, Y) position into voltages; used on the vendor's 2.0 to 7.0 inch modules; needs some pressure | kept | A sandwich that you can press |
| 598 | Film plus glass, facing sides coated with ITO (conductive and clear); pressing makes them touch, a circuit and processor compute X and Y | kept | A sandwich that you can press |
| 598 | Figure: resistive panel layers (PET, optical glue, upper ITO, spacer, lower ITO, back plate, FPC) | kept | A sandwich that you can press, in words |
| 598 | Layer description: glass base, spacer layer, resin top with conductive layer, hard scratch-proof plastic; tiny spacers; text says the controller reads currents from four corners; layers 2.5 micrometres apart | kept | A sandwich that you can press |
| 598-599 | One layer carries an even voltage field along an axis; the contact gives a voltage, the ADC compares it with the reference to get that coordinate, then the other axis | kept | A sandwich that you can press |
| 599 | Advantages: accurate, cheap, noise resistant, stable. Drawbacks: scratches, lower light transmission, no multitouch | kept | A sandwich that you can press, the pressing and the single finger |
| 599 | An ADC is needed; the module uses a four-wire resistive panel | kept | A sandwich that you can press |
| 599 | Controllers ADS7843, ADS7846, TSC2046, XPT2046, AK4182 share the driver and are pin compatible | kept | Paint!, Broccoli |
| 599 | The module's controller is XPT2046: four-wire touch controller over SPI, 12-bit SAR ADC at 125 kHz, I/O 1.5 to 5.25 V | kept | A sandwich that you can press and Reading the touch chip |
| 599 | XPT2046 also: two conversions give a position, can measure pressure, has temperature and battery (0 to 6 V) monitoring | dropped | Not used by our program |
| 599 | Figure: XPT2046 16-pin package pinout (VCC, XP, YP, XN, YN, GND, VBAT, AUX, VREF, IOVDD, PENIRQ, DOUT, BUSY, DIN, CS, DCLK) | dropped | The chip is already on the back of the screen |
| 599-600 | Figure (table): pin functions across QFN, TSSOP and VFBGA; DIN latched on rising DCLK, DOUT shifted on falling DCLK, PENIRQ is the pen interrupt | dropped | The chip is already on the back of the screen |
| 600 | Full XPT2046 details in the datasheet on the disc | dropped | The chip is already on the back of the screen |
| 600 | Capacitive screens are on almost all phones; they sense the body by the induced current, with little or no pressure | kept | A sandwich that you can press |
| 600 | Some 3.5, 4.3, 4.5 and 7 inch modules of the vendor are capacitive | dropped | Not needed to use the screen |
| 600 | Surface capacitive: ITO film and electric field, only one finger | dropped | The phone-like glass is only named, see What we changed |
| 600 | Projected capacitive: multitouch | dropped | The phone-like glass is only named, see What we changed |
| 600 | Capacitive pros: clear, fast, long life. Cons: drifts with temperature and humidity, needs recalibration, no ordinary gloves | dropped | The phone-like glass is only named, see What we changed |
| 601 | Projected capacitive sends out electric field lines; two kinds: self and mutual capacitance | dropped | The phone-like glass is only named, see What we changed |
| 601 | Self capacitance: electrode to ground; a finger adds capacitance; rows and columns scanned in turn; laptop touchpads | dropped | The phone-like glass is only named, see What we changed |
| 601 | Mutual capacitance: capacitance at each crossing, finds every crossing, slower (X*Y), used in phones | dropped | The phone-like glass is only named, see What we changed |
| 601 | The vendor's panel is projected mutual capacitance: drive and receive electrodes, the finger shunts signal to ground, less charge received | dropped | The phone-like glass is only named, see What we changed |
| 601 | Capacitive panels need a controller IC, usually read over I2C | dropped | The phone-like glass is only named, see What we changed |
| 601 | The 4.3 inch panel uses FT5336, 5 points; check the back of your screen; the text then says FT5536 is used as the example | dropped | The phone-like glass is only named, see What we changed |
| 602 | FT5336 is made by FocalTech (Taiwan), up to 13*24 (314) channels, SPI or I2C, used with I2C | dropped | The phone-like glass is only named, see What we changed |
| 602 | Four wires in I2C mode: SDA, SCL, RST (active low), INT; details in the datasheet and the code | dropped | The phone-like glass is only named, see What we changed |
| 602 | Hardware used: DS0, KEY_UP, TFTLCD with touch panel, AT24C02 | kept | Touch the cross, please and The file with the school maths; the blinking DS0 is dropped, our program uses no LED |
| 602 | Figure: LCD connector with T_SCK, T_MOSI, T_MISO, T_CS, T_PEN on pins 5, 7, 9, 11, 13 beside the FSMC lines | kept | Reading the touch chip, in the code |
| 602 | Figure: MCU pins PF9 T_MOSI, PF10 T_PEN, PF11 T_CS | kept | Reading the touch chip, in the code |
| 603 | T_MOSI PF9, T_MISO PB2, T_SCK PB1, T_CS PF11, T_PEN PF10 | kept | Reading the touch chip, in the code |
| 603 | Resistive: these go to the XPT2046 SPI port and pen interrupt. Capacitive: T_PEN = INT, T_CS = RST, T_CLK = SCL, T_MOSI = SDA | kept | Reading the touch chip, only the simpler glass |
| 603 | FT5336 is polled, INT unused; the wire is kept for drivers that need it to set their I2C address | dropped | The phone-like glass is only named, see What we changed |
| 603 | DS0 shows the system runs; KEY_UP forces recalibration (resistive only); AT24C02 stores calibration; LCD shows touches | kept | Paint!; the blinking DS0 is dropped, our program uses no LED |
| 603 | Program outline: init, scan, calibrate, main | kept | The order of the sections |
| 603 | Resistive uses bit-banged SPI, capacitive uses I2C | kept | Reading the touch chip |
| 603 | Project 35 adds touch.c, ctiic.c, gt5663.c; add the include path | kept | The file with the school maths |
| 604-605 | Code: TP_Init: LCD model macros pick the resistive path; PB1 and PF9, PF11 outputs, PB2 and PF10 pull-up inputs; first read, AT24CXX init, calibrate and save if no data | kept | Reading the touch chip and Touch the cross, please |
| 604-605 | Code: TP_Init for NT35510: GT5663_Init, return 0 | dropped | The phone-like glass is only named, see What we changed |
| 605 | The LCD model macro selects the resistive or capacitive driver at compile time | dropped | The phone-like glass is only named, see What we changed |
| 605 | Calibration status is read from AT24C02 address 213; if the flag is not 0x0A, calibrate and save | kept | Touch the cross, please |
| 605 | The tp_dev struct (touch.h) holds factors and state; capacitive panels need no calibration | kept | The file with the school maths |
| 605-606 | Code: TP_Adjust setup: variables, message, first target at (20,20), clear the flags | kept | Touch the cross, please |
| 606-607 | Code: TP_Adjust loop: wait for press and release, record four corner points, move the target | kept | Touch the cross, please |
| 607-608 | Code: checks that opposite sides and diagonals agree within 5 percent; on failure show the data and restart | kept | The file with the school maths, the three points must not be in one line |
| 608 | Code: compute xfac, xoff, yfac, yoff from the points 20 pixels in from the corners | kept | The file with the school maths |
| 608-609 | Code: if a factor's size is above 2 the axes are swapped: toggle touchtype, swap the read commands 0x90 and 0xD0, retry | kept | The file with the school maths, our calculation covers turned glass |
| 609 | Code: success message, save; give up after about 10 s without a touch and reload the old data; nothing to do for capacitive | kept | Touch the cross, please and What we changed |
| 609-610 | Mouse positions are relative, touch is absolute; readings vary between samples (drift); systems calibrate at start | dropped | Not needed to use the screen |
| 610 | LCD coordinates are pixels, for example (20,20) to (220,300); raw touch values differ in direction, scale and offset | kept | The touch panel doesn't know the screen and The file with the school maths |
| 610 | Formula: LCDx = xfac*Px + xoff, LCDy = yfac*Py + yoff | kept | The touch panel doesn't know the screen and The file with the school maths |
| 610 | Press four known points, solve for the four values, save them and apply to every reading | kept | The touch panel doesn't know the screen and The file with the school maths |
| 610-611 | Code: TP_Scan: pen low reads coordinates (raw or mapped), tracks press and release state (also x[4], y[4] for the first point), capacitive path calls GT5663_Scan | kept | Reading the touch chip and Paint! |
| 611-612 | Code: TP_Read_XY: reads with CMD_RDX and CMD_RDY | kept | Reading the touch chip |
| 612 | Code: TP_Read_XY2: two readings must agree within ERR_RANGE 50, then average | kept | Reading the touch chip |
| 612 | Filtering: take many samples and drop the extremes, or drop a pair that differs too much (removes stray points) | kept | Reading the touch chip |
| 612-613 | CMD_RDX 0xD0 and CMD_RDY 0x90 are the XPT2046 read commands, defined in touch.c | kept | Reading the touch chip |
| 613 | Figure (table): XPT2046 input selection by A2 A1 A0 and which drivers are on | dropped | We tell the two questions that we need |
| 613 | Figure: XPT2046 timing (CS, DCLK, DIN control byte S A2 A1 A0 MODE SER/DFR PD1 PD0, BUSY, DOUT 12 bits then zeros) | dropped | We tell the two questions that we need |
| 613 | One conversion takes 24 clocks (3 bytes): 8 for the command, 1 to convert (add a delay), 12 result bits, 4 useless | kept | Reading the touch chip |
| 613-614 | Code: TP_Read_AD: send command, wait 6 us, one clock to clear BUSY, clock in 16 bits, keep the top 12 | kept | Reading the touch chip |
| 614-615 | Code: TP_Scan listed again under "scan function" | kept | Reading the touch chip |
| 615 | Explanation: argument picks raw or screen coordinates, returns 1 when touched, tp_dev is global, LCD model picks the panel type | kept | Reading the touch chip |
| 615-617 | Code: GT5663_Scan: poll less often when idle, read the status register and count points, clear the flag, read up to 5 points, swap axes for landscape, discard out-of-range data, clear state on release | dropped | The phone-like glass is only named, see What we changed |
| 617 | Explanation: a static counter saves CPU while idle; read status for the number of points (text says up to 10), then coordinates, rotate by screen direction, handle bad data; other functions are in the source | dropped | The phone-like glass is only named, see What we changed |
| 617-619 | Code: main: splash screen for 2 s, "RST" button, six color boxes along the bottom, init | kept | Paint! |
| 619-620 | Code: main loop: KEY_UP recalibrates, a touch on a color box picks the pen color, elsewhere draws a small square, top right clears, DS0 toggles (delay commented out) | kept | Paint!; the blinking DS0 is dropped, our program uses no LED |
| 620 | Explanation of main; DS0 is said to blink every 200 ms | kept | Paint!; the blinking DS0 is dropped, our program uses no LED |
| 620 | Result: download, DS0 blinks, touch interface appears | kept | Paint!; the blinking DS0 is dropped, our program uses no LED |
| 621 | Figure: photo of colored handwriting with color boxes and RST | kept | Paint!, with our simulated painting |
| 621 | Draw on the resistive screen; touch RST to clear; press KEY_UP and follow the prompts if inaccurate | kept | Paint! |
| 621 | Homework: two on-screen buttons to switch the buzzer on and off; hint: draw them with the LCD functions and test the coordinates | kept | Can you spot the bug? and Your turn |
