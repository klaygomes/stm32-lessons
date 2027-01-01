# Coverage: chapter 21

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 224 | Chapter 21 is called "USART serial communication" | kept | Title and opening |
| 224 | Recap: the STM32F1 has very many communication interfaces inside, and this chapter studies USART serial communication | kept | Title and opening |
| 224 | Goal of the chapter: the STM32F1 talks to a PC through USART1; data USART1 receives from the PC is sent back unchanged for the PC to display | kept | Title and opening |
| 224 | Reading to refer to: "STM32F10x Reference Manual (Chinese)", chapter 25, universal synchronous asynchronous receiver transmitter (USART) | kept | Five serial ports to choose from, link to the manual |
| 224 | Chapter map: 21.1 basic communication concepts, 21.2 the STM32F1 USART, 21.3 configuration steps, 21.4 hardware design, 21.5 software design, 21.6 what you see | dropped | The sidebar shows the sections |
| 225 | Before studying the chip's many communication interfaces, it is worth knowing the basic concepts of communication | kept | One wire, bit after bit and Two wires, crossed over, one idea at a time |
| 225 | Ways to classify communication: by how data is carried (serial or parallel), by how it is synchronised (asynchronous or synchronous), by direction (simplex, half duplex, full duplex) | kept | One wire, bit after bit and Two wires, crossed over, one idea at a time |
| 225 | Serial communication: one data line, data sent one bit after another, each bit lasting a fixed time | kept | One wire, bit after bit |
| 225 | Serial needs only a few wires to exchange information between systems, so it suits long distance links between computers, or computer and peripheral | kept | One wire, bit after bit |
| 225 | Figure: serial transfer. A sending device pushes 8 bits, D7 to D0, one after another along one line to a receiving device (D0 nearest the receiver) | kept | One wire, bit after bit |
| 225 | Serial traits: few wires, cheap over long distance, can use existing equipment such as the telephone network, but transfer control is more complex than parallel | kept | One wire, bit after bit |
| 225 | Parallel communication: the bits of a data byte travel at the same time on several data lines, usually 8, 16 or 32 bits together | kept | One wire, bit after bit |
| 225 | Figure: parallel transfer. 8 lines carry 8 bits at once from sender to receiver, plus an "enquiry" line and an "acknowledge" line going opposite ways | kept | One wire, bit after bit |
| 225 | Parallel traits: simple control and fast; with more wires it is expensive over long distance, the bits are hard to receive all at the same moment, and noise resistance is poor | kept | One wire, bit after bit |
| 226 | Asynchronous communication: sender and receiver each use their own clock; to stay coordinated the two clocks should match as closely as possible | kept | One wire, bit after bit and Do we speak at the same speed?, diagram |
| 226 | Asynchronous data travels character by character (one frame each). The gap between characters is arbitrary and need not be a whole number of bit times | kept | One wire, bit after bit and Do we speak at the same speed?, diagram |
| 226 | Inside one character every bit lasts a fixed time: distances between bits are whole multiples of the bit interval | kept | One wire, bit after bit and Do we speak at the same speed?, diagram |
| 226 | Figure: characters travelling from sender to receiver with arbitrary gaps between them; each starts with a 0 and ends with a 1, for example 0 10100100 1 | kept | One wire, bit after bit and Do we speak at the same speed?, diagram |
| 226 | Figure: one character frame. Idle, start bit (low), data bits from LSB to MSB, parity bit, stop bit, idle, then the next start bit (8 boxes are drawn: 7 data and 1 parity) | kept | One wire, bit after bit, diagram, without a parity bit |
| 226 | Asynchronous traits: clocks need not match strictly, easy to build, low equipment cost | kept | One wire, bit after bit, ten bits for one letter |
| 226 | Asynchronous cost: each character carries 2 to 3 extra bits for start and stop, and frames have gaps, so efficiency is not high | kept | One wire, bit after bit, ten bits for one letter |
| 226 | Synchronous communication: the sender's clock directly controls the receiver's clock so the two are fully synchronised | kept | Five serial ports to choose from, in one sentence |
| 226 | In synchronous transfer, bit distances are whole multiples of the bit interval and there are no gaps between characters: both bit and character synchronisation are kept | kept | Five serial ports to choose from, in one sentence |
| 226 | The sender can synchronise the receiver in two ways | dropped | No synchronous connection in this chapter |
| 226 | Figure: external synchronisation (computer A sends data on one line and clock on another to computer B) and self synchronisation (clock and data combined on one line) | dropped | No synchronous connection in this chapter |
| 227 | Simplex: data travels in one direction only, never back | dropped | One-way wires need no explanation |
| 227 | Figure: simplex, one sender to one receiver | dropped | One-way wires need no explanation |
| 227 | Half duplex: data can travel both ways, but at different times | kept | Two wires, crossed over |
| 227 | Figure: half duplex, one shared line switched between sender and receiver on each side, time 1 one way and time 2 the other | kept | Two wires, crossed over |
| 227 | Full duplex: data travels both ways at the same time | kept | Two wires, crossed over |
| 227 | Figure: full duplex, two lines, each side has its own sender and receiver | kept | Two wires, crossed over |
| 227 | Communication speed is a key performance measure, usually given as bit rate | kept | Do we speak at the same speed? |
| 227 | Bit rate is the number of binary digits sent per second, in bits per second (bps) | kept | Do we speak at the same speed? |
| 227 | Worked example: 240 characters per second, each 10 bits (1 start, 1 stop, 8 data), gives 10 x 240 = 2400 bps | kept | Before you go on, with another word |
| 227 | Baud rate (met later) is the number of symbols sent per second | kept | Do we speak at the same speed? |
| 227-228 | A symbol is a signalling concept: equal length time slots used to represent binary digits | kept | Do we speak at the same speed? |
| 228 | With 0 V for 0 and 5 V for 1, one symbol has two states, so one symbol is one bit and baud rate equals bit rate | kept | Do we speak at the same speed? |
| 228 | With 0, 2, 4 and 6 V meaning 00, 01, 10, 11, one symbol carries two bits, so the baud rate is half the bit rate | kept | Do we speak at the same speed? |
| 228 | Most common links use two-state symbols, so people often just say baud rate to mean bit rate | kept | Do we speak at the same speed? |
| 228 | Serial communication (the "serial port" kind): a peripheral and a computer exchange data bit by bit over signal wires and a ground wire; it is one form of serial transfer | kept | One wire, bit after bit |
| 228 | The serial port is an interface standard: it sets the electrical standard, not the plug cables or the protocol used | dropped | Only matters for the old connectors |
| 228 | Interface standards include RS-232C, RS-232, RS-422A and RS-485; the common ones are RS-232 and RS-485 | moved | 38: RS485; RS232 is mentioned here |
| 228 | The original says RS-232 is an improvement of RS-232C with the same principle; the chapter explains RS-232C, and RS-485 comes in a later chapter | dropped | Not right, and only history |
| 228 | RS-232C: from the EIA (Electronic Industries Association, USA), revised in 1969; it defines the physical interface between data terminal equipment (DTE) and data communication equipment (DCE) | dropped | Only for the old connectors, which we do not use |
| 228 | RS-232C specifies a 25 pin connector, DB25, with size and position of every pin defined | dropped | Only for the old connectors, which we do not use |
| 228 | Figure: front views of DB25 (pins 1, 13, 14, 25 marked) and DB9 (pins 1, 5, 6, 9 marked) | dropped | Only for the old connectors, which we do not use |
| 228 | There is also a non-standard 9 pin connector, DB9, which most serial links use | dropped | Only for the old connectors, which we do not use |
| 228 | DB25 and DB9 come as male (pins) and female (holes) | dropped | Only for the old connectors, which we do not use |
| 229 | Figure: photo of a 9 pin serial cable, female plug and male plug, with pins 1, 5, 6, 9 labelled on each | dropped | Only for the old connectors, which we do not use |
| 229 | Warning: male and female connectors number their pins in a different order, pay special attention | dropped | Only for the old connectors, which we do not use |
| 229 | Figure (table): RS-232C main pins, 25 pin number (9 pin number), name, function, direction. 1 PGND protective ground; 2(3) TXD DTE to DCE; 3(2) RXD DCE to DTE; 4(7) RTS; 5(8) CTS; 6(6) DSR; 7(5) SGND signal ground; 8(1) DCD carrier detect; 20(4) DTR; 22(9) RI ring indicator. Note: numbers in brackets are the 9 pin ones | dropped | Only for the old connectors, which we do not use |
| 229 | Usually only pins 2, 3 and 5 are used (the original names them TXD, RXD, SGND); it does not matter if the other pins are not understood | dropped | Only for the old connectors, which we do not use |
| 229 | RS-232C levels on data lines TXD and RXD: logic 1 is -3 to -15 V, logic 0 is +3 to +15 V | kept | Two wires, crossed over, sleepy cauliflower |
| 229 | RS-232C levels on control lines (RTS, CTS, DSR, DTR, DCD): active (ON) is +3 to +15 V, inactive (OFF) is -3 to -15 V | dropped | Only for the old connectors, which we do not use |
| 229 | RS-232C uses positive and negative voltages, the opposite convention to TTL high and low levels | kept | Two wires, crossed over, sleepy cauliflower |
| 229-230 | The STM32 uses TTL levels, so talking to a computer needs a TTL to RS-232C level converter, usually the MAX3232 chip | kept | Two wires, crossed over, sleepy cauliflower |
| 230 | Usually the PC has a male DB9 and the microcontroller board a female DB9, joined by a straight-through serial cable: cable female end to the PC, cable male end to the board, joining pins 2, 3, 5 directly | dropped | Only for the old connectors, which we do not use |
| 230 | Linking two computers needs a crossover cable (2 to 3, 3 to 2, 5 to 5), usually female at both ends | dropped | Only for the old connectors, which we do not use |
| 230 | Warning: the data lines must cross: computer TXD to microcontroller RXD, computer RXD to microcontroller TXD, with a shared GND | kept | Two wires, crossed over |
| 230 | Figure: computer A and computer B with TXD and RXD crossed and a ground line joining them | kept | Two wires, crossed over |
| 230 | Question and answer: if the cable is straight, where do TXD and RXD cross? On the board: the level converter's data pins are wired crossed to the female DB9 (shown in the hardware section) | kept | Two wires, crossed over |
| 230 | The RS232 protocol is simple and usually follows the "96-N-8-1" format | kept | Do we speak at the same speed?, 8N1 |
| 230 | "96" means 9600 baud. Serial links are usually asynchronous with no clock wire, so both devices must use the same baud rate; other common values are 4800 and "15200" | kept | Do we speak at the same speed?, 8N1 |
| 230 | "N" means no parity. Serial links are exposed to outside interference, so a parity bit can be added against data errors | kept | Do we speak at the same speed?, 8N1 |
| 230 | Parity kinds: odd, even, space (0), mark (1) and none; search online for details | kept | Do we speak at the same speed?, even and odd; the other two are not possible on this chip |
| 230 | "8" means 8 data bits, in the format described under asynchronous communication; data can also be 5, 6 or 7 bits | kept | Do we speak at the same speed?, 8N1 |
| 230 | "1" means 1 stop bit. A data packet runs from the start signal to the stop signal; the start is one data bit of logic 0 | kept | Do we speak at the same speed?, 8N1 |
| 230-231 | The stop signal can be 0.5, 1, 1.5 or 2 bit times of logic 1, as long as both sides agree | kept | Do we speak at the same speed?, one or two |
| 231 | USART means universal synchronous asynchronous receiver transmitter: flexible full duplex data exchange with external devices, using the industry standard NRZ asynchronous serial format | kept | Five serial ports to choose from |
| 231 | UART is a USART with the synchronous function removed; synchronous or asynchronous depends on whether a clock is provided outside. Everyday serial communication is basically UART | kept | Five serial ports to choose from |
| 231 | The STM32F103ZET6 has 3 USARTs and 2 UARTs, all able to do serial communication | kept | Five serial ports to choose from |
| 231 | USART also supports synchronous one-way and half duplex single-wire communication, LIN, smartcard, IrDA SIR ENDEC and modem signals (CTS/RTS) | kept | Five serial ports to choose from |
| 231 | It also supports multiprocessor communication and DMA (for high speed transfer) | kept | Five serial ports to choose from, link to the manual; DMA belongs to 33 |
| 231 | A fractional baud rate generator offers many baud rates | kept | Setting it up |
| 231 | The most common use of USART on the STM32 is printf debug output: print variables to a serial terminal program, which makes debugging much easier | moved | 22: printf |
| 231 | The many features come from the internal structure, shown in the block diagram | kept | Five serial ports to choose from, link to the manual |
| 232 | Figure: USART block diagram, four numbered areas. 1 pins (TX, RX, SW_RX, IrDA_OUT, IrDA_IN, nRTS, nCTS, SCLK); 2 data register (TDR, RDR, two shift registers, PWDATA and PRDATA buses); 3 transmitter control, wake-up unit, receiver control; 4 baud rate generator (PCLKx divided by USARTDIV then by 16, USART_BRR mantissa bits 15:4 and fraction bits 3:0). Also shows CR1, CR2, CR3, GTPR, SR bits and interrupt control | kept | Five serial ports to choose from, link to the manual |
| 232 | Area 1, pins: TX is the data output, RX the data input | kept | Two wires, crossed over |
| 232 | SW_RX: data receive pin used only in single-wire and smartcard modes; internal, with no external pin | dropped | A detail inside the USART that our program does not touch |
| 232 | nRTS (request to send, active low): with RTS flow control on, it goes low when the receiver is ready and high when the receive register is full; only for hardware flow control | kept | Setting it up, flow control in one sentence |
| 232 | nCTS (clear to send, active low): with CTS flow control on, the transmitter checks it before the next frame; low means send, high means stop after the current frame; only for hardware flow control | kept | Setting it up, flow control in one sentence |
| 232 | SCLK: transmitter clock output, synchronous mode only | dropped | A detail inside the USART that our program does not touch |
| 233 | The STM32F103ZET6 has 5 serial peripherals; find their pins in the datasheet or on the board schematic, where all pin functions are labelled | kept | Five serial ports to choose from |
| 233 | USART1 is on the APB2 bus, the others on APB1 | kept | Five serial ports to choose from |
| 233 | UART4 and UART5 are asynchronous only, so they have no SCLK, nCTS or nRTS | kept | Five serial ports to choose from |
| 233 | Figure (table): pins. TX/RX/SCLK/nCTS/nRTS: USART1 PA9/PA10/PA8/PA11/PA12; USART2 PA2/PA3/PA4/PA0/PA1; USART3 PB10/PB11/PB12/PB13/PB14; UART4 PC10/PC11; UART5 PC12/PD2 | dropped | We only use PA9 and PA10; the others are in the datasheet |
| 233 | Area 2, data register: only the low 9 bits of USART_DR are valid; the M bit of USART_CR1 decides 8 bit (M=0) or 9 bit (M=1) words; 8 bits is the usual choice | dropped | A detail inside the USART that our program does not touch |
| 233 | USART_DR is really two registers: TDR (write, for sending) and RDR (read, for receiving); writing DR goes to TDR, reading DR fetches RDR | kept | Sending and Listening, the data register |
| 233 | TDR and RDR sit between the system bus and the shift registers. Sending: TDR moves to the transmit shift register, which sends bit by bit. Receiving: bits collect in the receive shift register, then move to RDR | kept | Sending and Listening, the data register |
| 233 | USART supports DMA for fast transfers; DMA is covered in a later chapter | moved | 33: DMA |
| 233 | Area 3, controller: transmitter, receiver, wake-up unit, interrupt control and so on | dropped | A detail inside the USART that our program does not touch |
| 233 | Before using a USART, set the UE bit of USART_CR1; word length 8 or 9 is set by the M bit | dropped | A detail inside the USART that our program does not touch |
| 233-234 | Transmitter: sends 8 or 9 bit data; with TE set, the shift register contents go out on TX, and in synchronous mode the clock pulses go out on SCLK | dropped | A detail inside the USART that our program does not touch |
| 234 | Receiver: setting RE in USART_CR1 makes it search RX for a start bit, then collect bits in the receive shift register | dropped | A detail inside the USART that our program does not touch |
| 234 | When reception completes, data moves to RDR and RXNE in USART_SR is set; an interrupt can follow if RXNEIE is set (the original says it is in USART_CR2) | dropped | A detail inside the USART that our program does not touch |
| 234 | Figure (table): interrupt events, flag and enable bit: TXE/TXEIE, CTS/CTSIE, TC/TCIE, RXNE and ORE/RXNEIE, IDLE/IDLEIE, PE/PEIE, LBD/LBDIE, noise, overrun or framing error in multibuffer mode (NF, ORE, FE)/EIE | dropped | A detail inside the USART that our program does not touch |
| 234 | All USART interrupt events are joined to the same interrupt vector | kept | Sending and Listening, one interrupt for all |
| 234 | Figure: interrupt mapping logic diagram: each flag ANDed with its enable bit, all ORed into one USART interrupt (FE, NE, ORE ORed then gated by EIE and DMAR) | kept | Sending and Listening, one interrupt for all |
| 234 | For details see section 25.4, USART interrupts, of the Chinese reference manual | kept | Five serial ports to choose from, link to the manual |
| 235 | Area 4, baud rate generation: in everyday serial work baud rate is treated as bit rate; the higher it is, the faster the transfer | kept | Do we speak at the same speed? |
| 235 | Receiver and transmitter are both set to the same baud rate | kept | Do we speak at the same speed? |
| 235 | Figure (formula): Tx/Rx baud = fCK / (16 x USARTDIV) | kept | Setting it up, without the formula |
| 235 | fCK is the USART clock; USARTDIV is an unsigned fixed point number held in USART_BRR: DIV_Mantissa[11:0] is the whole part, DIV_Fraction[3:0] the fraction | kept | Setting it up, without the formula |
| 235 | Common baud rates are 4800, 9600, 115200 | kept | Do we speak at the same speed? |
| 235 | If the description above is hard to follow, do not worry: the steps with library functions come next and must be known to write the program | kept | Setting it up |
| 235 | The USART library functions are in stm32f10x_usart.c and stm32f10x_usart.h | kept | Your board says hello |
| 235 | Step 1: enable the USART clock and the GPIO port clock. USART1 is on APB2, USART2 to 5 on APB1; USART1 uses PA9 and PA10 | kept | Setting it up |
| 235 | Code: RCC_APB2PeriphClockCmd for GPIOA and for USART1 | kept | Setting it up |
| 235 | Step 2: set the pins to their serial (alternate) function: TX as alternate function push-pull, RX as floating input so the data is decided entirely from outside | kept | Setting it up |
| 235-236 | Code: PA9 as AF_PP at 50 MHz, PA10 as IN_FLOATING (the comment calls it "analog input") | kept | Setting it up |
| 236 | Step 3: initialise the serial parameters (baud rate, word length, parity and so on) with USART_Init(USARTx, USART_InitStruct) | kept | Setting it up |
| 236 | The first argument picks the serial port; the second is a pointer to a USART_InitTypeDef structure | kept | Setting it up |
| 236 | Code: USART_InitTypeDef structure: USART_BaudRate, USART_WordLength, USART_StopBits, USART_Parity, USART_Mode, USART_HardwareFlowControl | kept | Setting it up |
| 236 | USART_BaudRate: common values 4800, 9600, 115200; the library computes USARTDIV from it and sets USART_BRR | kept | Setting it up |
| 236 | USART_WordLength: 8 or 9 bits, the M bit of USART_CR1. Without parity use 8; with parity generally set 9 | dropped | We never use parity |
| 236 | USART_StopBits: 0.5, 1, 1.5 or 2, the STOP[1:0] bits of USART_CR2; usually 1 | kept | Do we speak at the same speed? and the struct |
| 236 | USART_Parity: USART_Parity_No, _Even or _Odd; sets PCE and PS in USART_CR1 | kept | Do we speak at the same speed? and the struct |
| 236 | USART_Mode: USART_Mode_Rx and USART_Mode_Tx, both can be chosen with OR; sets RE and TE in USART_CR1 | kept | Setting it up |
| 236-237 | USART_HardwareFlowControl: matters only with hardware flow control; None, RTS, CTS or RTS_CTS | kept | Setting it up |
| 237 | Code: configuring USART1: 115200, 8 bit, 1 stop, no parity, no flow control, Rx and Tx, then USART_Init | kept | Setting it up |
| 237 | Step 4: enable the serial port with USART_Cmd(USARTx, NewState); code: USART_Cmd(USART1, ENABLE) | kept | Setting it up |
| 237 | Step 5: choose and enable interrupt types with USART_ITConfig(USARTx, USART_IT, NewState): port, interrupt type, enable or disable | kept | Setting it up |
| 237 | Code: enable the receive interrupt (RXNE, read data register not empty): USART_ITConfig(USART1, USART_IT_RXNE, ENABLE) | kept | Setting it up |
| 237 | Code: an interrupt when sending completes: USART_ITConfig(USART1, USART_IT_TC, ENABLE) (printed with full-width commas) | dropped | We only use one interrupt |
| 237-238 | Code: interrupt type defines from stm32f10x_usart.h: PE, TXE, TC, RXNE, IDLE, LBD, CTS, ERR, ORE, NE, FE with their values | dropped | We only use one interrupt |
| 238 | Step 6: set the priority and enable the interrupt channel. Any interrupt use needs NVIC_Init(), introduced in the interrupts chapter | kept | Setting it up and Listening |
| 238 | Step 7: write the interrupt service function; its name is in the startup file: USART1_IRQHandler | kept | Setting it up and Listening |
| 238 | There are many serial interrupt types, so the handler first reads the status to find which one happened, using USART_GetITStatus(USARTx, USART_IT) | kept | Listening |
| 238 | Code: if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) { ... } | kept | Listening |
| 238 | If a receive interrupt happened the function returns 1 and the block runs; otherwise the original says the interrupt handler is not entered | kept | Listening |
| 238 | At the end of a serial handler one usually calls a flag clearing function, USART_ClearFlag(USARTx, USART_FLAG) | dropped | Not needed: reading the letter clears the flag |
| 238-239 | Code: flag names from stm32f10x_usart.h: CTS, LBD, TXE, TC, RXNE, IDLE, ORE, NE, FE, PE (no values printed) | dropped | Not needed: reading the letter clears the flag |
| 239 | Example: on a receive interrupt, read the data, send it back to the PC, wait for sending to finish, then clear USART_FLAG_TC | kept | Your board says hello, the whole line instead of each letter |
| 239 | Code: USART1_IRQHandler echo version: ReceiveData, SendData, wait for TC, then USART_ClearFlag(TC) | kept | Your board says hello, the whole line instead of each letter |
| 239 | Receive function: uint16_t USART_ReceiveData(USARTx) | kept | Sending and Listening |
| 239 | Send function: void USART_SendData(USARTx, Data) | kept | Sending and Listening |
| 239 | Status read function: USART_GetFlagStatus(USARTx, USART_FLAG) | kept | Sending and Listening |
| 239 | Difference: USART_GetITStatus first checks that the interrupt is enabled and only then reads the flag; USART_GetFlagStatus reads the flag directly | dropped | The second pair of functions is explained by its use |
| 239 | With all these steps done, serial interrupts work normally | kept | Your board says hello |
| 239 | The board has one USB-to-serial port and two RS232 serial ports, shown in schematics 1 and 2 | kept | Two wires, crossed over |
| 240 | USB-to-serial: used for program download, serial port 1 communication and power | kept | Two wires, crossed over |
| 240 | Figure: schematic "USB USART": Mini USB socket USB2, CH340C (U4), capacitors C30 and C31, jumper header P4 to PA9/PA10, auto-download transistors TP1 (BOOT0) and TP2 (RESET) with R10, R11, R17 | kept | Two wires, crossed over, in words |
| 240 | Figure: MCU pin extract: PA9 pin 101 USART1_TX, PA10 pin 102 USART1_RX | kept | Two wires, crossed over, in words |
| 240 | RS232 ports: usable for RS232 communication on serial ports 2 and 3 | kept | Two wires, crossed over, sleepy cauliflower |
| 240 | Figure: schematic "RS232": SP3232 (U5), female DB9 COMM for USART2, male DB9 COMG for USART3, header P10 | dropped | Only for the old connectors, which we do not use |
| 240 | Figure: the same picture also shows the "USB Slave" socket (USB1), not part of this chapter | dropped | Only for the old connectors, which we do not use |
| 240 | Figure: schematic "RS485": SP3485 (U7), terminal P8, header P6 choosing USART2 between RS232 and RS485 | dropped | Only for the old connectors, which we do not use |
| 241 | Figure: MCU pin extracts: PA2 pin 36 USART2_TX, PA3 pin 37 USART2_RX, PB10 pin 69 USART3_TX, PB11 pin 70 USART3_RX | dropped | Only for the old connectors, which we do not use |
| 241 | Schematic 1: the CH340 chip connects the STM32F103's serial port 1 to the PC's USB port | kept | Two wires, crossed over |
| 241 | TX and RX must cross, and this is already handled at the header (the original calls it P5) | kept | Two wires, crossed over |
| 241 | With the 2 jumper caps removed, that block is a stand-alone USB-to-TTL module, for downloading to other microcontrollers or debugging serial modules | moved | 4: Letting your computer press the buttons |
| 241 | P4 leaves the factory with caps on pins 1-2 and 3-4; the user need not change it | kept | Two wires, crossed over |
| 241 | The rest of the circuit is the auto-download circuit, which controls the BOOT start mode and reset | moved | 4: how a program gets onto the chip |
| 241 | Schematic 2: serial ports 2 and 3 are used: PA2, PA3 and PB10, PB11 | dropped | Only for the old connectors, which we do not use |
| 241 | Built to the RS232 standard with one male and one female DB9; level converter MAX3232, compatible with SP3232 | kept | Two wires, crossed over, sleepy cauliflower |
| 241 | The female DB9 is for the board as the lower machine talking to the PC; the male DB9 lets the board act as host to other female devices, or talk to a computer's male port using a crossover cable | dropped | Only for the old connectors, which we do not use |
| 241 | P10 selects male DB9 or WiFi/Bluetooth/GPS modules; factory default is the male DB9: 4-6 and 3-5 | dropped | Only for the old connectors, which we do not use |
| 241 | P6 selects female DB9 (RS232) or RS485; factory default RS232: 3-5 and 4-6 | dropped | Only for the old connectors, which we do not use |
| 241 | For RS485, put P6 caps on 1-3 and 2-4 | dropped | Only for the old connectors, which we do not use |
| 241 | Female RS232 use needs a USB-to-RS232 serial cable to the PC, and the board must be powered separately because RS232 supplies no power | dropped | Only for the old connectors, which we do not use |
| 241 | This experiment uses USART1 through the USB-to-serial module: one USB data cable is all that is needed | kept | Two wires, crossed over |
| 241-242 | What the program does: USART1 talks to the PC, sends received data back unchanged, and DS0 keeps blinking to show the system is running | kept | Your board says hello |
| 242 | Program outline: initialise USART1 and enable the receive interrupt, write the USART1 handler, write main | kept | Your board says hello |
| 242 | Open the project "\4--experiment programs\1--basic\13-USART serial communication" | dropped | Our own files |
| 242 | The project's Public group has usart.c, and StdPeriph_Driver has stm32f10x_usart.c | kept | Your board says hello |
| 242 | Using a serial port requires adding stm32f10x_usart.c and including the matching header path | kept | Your board says hello |
| 242 | The serial interrupt must be configured before use | kept | Setting it up |
| 242-243 | Code: USART1_Init(u32 bound): clocks, PA9 and PA10, USART settings (8N1, no flow control, Rx and Tx), USART_Cmd, clear TC, enable RXNE interrupt, NVIC channel USART1_IRQn with preemption 3 and sub-priority 3 | kept | Setting it up |
| 243 | Explanation: enable clocks, set GPIO, fill the structure, enable the port and receive interrupt, set up the NVIC | kept | Setting it up |
| 243 | TC is cleared so that the old transmit status flag has no effect | dropped | Not needed, because we wait for TXE before we send |
| 243 | Preemption priority 3 and response (sub) priority 3 | kept | Setting it up |
| 243 | USART1_Init takes the baud rate as parameter bound so it is easy to change | kept | Setting it up |
| 244 | After initialisation the receive interrupt is on; when the PC sends data the receive register is not empty and the interrupt fires | kept | Listening |
| 244 | Code comment tip: reading USARTx->SR avoids mysterious errors | kept | Listening, why the box is always emptied |
| 244 | Code: globals USART1_RX_BUF[USART1_REC_LEN] (receive buffer) and USART1_RX_STA (bit 15 complete, bit 14 got 0x0D, bits 13 to 0 count of valid bytes) | kept | Listening, with a simpler way to find the end of a line |
| 244-245 | Code: USART1_IRQHandler: read the byte; if the line is not complete, after 0x0D expect 0x0A (else restart), otherwise store the byte and count it; restart if the count exceeds USART1_REC_LEN - 1 | kept | Listening, with a simpler way to find the end of a line |
| 245 | Explanation: GetITStatus confirms a receive interrupt, the data is saved in r, then sent out again, and GetFlagStatus ends the while loop when sending completes (the printed handler above does none of the sending) | kept | Listening, with a simpler way to find the end of a line |
| 245 | A small receive protocol: the handler, an array and a status variable manage reception | kept | Listening, with a simpler way to find the end of a line |
| 245 | The buffer size is USART1_REC_LEN, so one reception can be at most that many bytes | kept | Listening, with a simpler way to find the end of a line |
| 245 | Figure (table): USART1_RX_STA bits: 15 receive complete flag, 14 got 0x0D flag, 13 to 0 number of valid bytes | kept | Listening, with a simpler way to find the end of a line |
| 245 | Design: received data goes into the buffer and the valid bytes are counted in USART1_RX_STA | kept | Listening, with a simpler way to find the end of a line |
| 245 | Enter is two bytes, 0x0D and 0x0A. After 0x0D the count stops and 0x0A is awaited; if it does not come, this reception failed and a new one starts | kept | Listening, with a simpler way to find the end of a line |
| 245 | When 0x0A arrives, bit 15 is set: one reception is done, and it waits for other code to clear it before the next one | kept | Listening, with a simpler way to find the end of a line |
| 245 | If 0x0D never comes and the data passes USART1_REC_LEN, the earlier data is thrown away and reception restarts | kept | Listening, with a simpler way to find the end of a line |
| 245-246 | Code: main: includes, SysTick_Init(72), priority group 2, USART1_Init(115200), LED_Init; loop: when bit 15 is set, send the buffered bytes one by one, waiting for TC each time, then clear RX_STA; toggle LED1 every 20 passes of 10 ms | kept | Your board says hello |
| 246 | Explanation of main: initialise, set 115200 baud, watch the top bit of USART1_RX_STA, get the length, send the data back, and blink the LED every 200 ms | kept | Your board says hello |
| 247 | Tip: once you can use USART1, the other serial ports are similar | kept | Five serial ports to choose from |
| 247 | Result: after compiling and downloading, DS0 blinks, showing the program runs | kept | Your board says hello |
| 247 | Open the serial terminal program in "\5--development tools\4-helper software\serial assistant (DingDing)", set baud rate and other parameters, type data, press Send, and the chip's reply appears | kept | Your board says hello |
| 247 | Warning: connect first: USB cable from the computer to the USB download port of the USB-to-serial module, and the P4 jumper caps fitted | kept | Your board says hello |
| 247 | Figure: SSCOM V5.13.1 window: COM3 USB-SERIAL CH340, 115200, 8, 1, no parity, no flow control, "add CR LF" ticked, DTR and RTS unticked; www.prechin.net sent and echoed (sent 17 bytes, received 15) | kept | Your board says hello, as text |
| 247 | Homework 1: talk to the PC through the female RS232 connector (USART2) at 115200 | dropped | Needs a cable that most readers do not have, see What we changed |
| 247 | Homework hint: set the P6 jumpers to the COMM (female DB9) side; in software "just change USART1 to USART2" | dropped | Needs a cable that most readers do not have, see What we changed |
