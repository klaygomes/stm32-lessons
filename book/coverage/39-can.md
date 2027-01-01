# Coverage: chapter 39

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 460 | Chapter 39 is called "CAN communication experiment" | kept | The title, the introduction and Find a friend |
| 460 | The chip's own CAN controller links two development boards; keys choose the mode and send data | kept | The title, the introduction and Find a friend |
| 460 | What the program does: KEY_UP switches the CAN mode, KEY1 sends, mode and sent and received data are printed over the serial port, DS0 blinks to show the system runs | kept | Talk to yourself first; the blinking DS0 is dropped, our program only uses DS1 for the alarm |
| 460 | Reading: the bxCAN chapter of the Chinese reference manual (chapter 22), especially the registers, and a "CAN introduction tutorial" if CAN is unfamiliar | kept | Linked from the tip of CAN |
| 460 | Chapter map: 39.1 CAN, 39.2 setup steps, 39.3 hardware, 39.4 software, 39.5 results | dropped | Our page has its own contents list |
| 461 | CAN means Controller Area Network, an ISO standard serial protocol | kept | The introduction |
| 461 | History: cars gained many electronic systems and many buses and wires; to use fewer wires and move much data fast, Bosch developed CAN in 1986; standardised as ISO11898 and ISO11519; the standard car network in Europe | kept | The introduction |
| 461 | CAN is also used in industrial automation, ships, medical and industrial equipment; one of the field buses, giving real-time reliable communication for distributed control | kept | The introduction |
| 461 | Two wires, CAN_H and CAN_L; the voltage difference gives the bus level, dominant or recessive, always one of the two; the sender sends by changing the level | kept | What if two talk at once? |
| 461 | Feature: multi-master; any unit may send when the bus is idle; simultaneous senders are ranked by the identifier, which is a priority and not a destination address; bit by bit arbitration, the loser stops and receives | kept | What if two talk at once? |
| 461 | Feature: flexible; units have no address, so adding one needs no change to the others' hardware, software or application layer | kept | Nobody has an address |
| 461-462 | Feature: fast and far; up to 1 Mbps below 40 m, up to 10 km below 5 kbps | dropped | We use one speed |
| 462 | Feature: error detection, error notification and recovery; a sender that detects an error aborts and keeps resending until it succeeds | kept | Did anybody hear me? |
| 462 | Feature: fault confinement; CAN tells temporary errors (noise) from lasting ones (broken unit, driver, wire) and isolates a unit causing lasting errors | kept | Did anybody hear me? |
| 462 | Feature: many nodes; no theoretical limit, but delay and electrical load limit it; slower speed allows more units | dropped | Praise and limits that a beginner does not meet |
| 462 | Because of these features CAN suits industrial process monitoring and is seen as one of the most promising field buses | dropped | Praise and limits that a beginner does not meet |
| 462 | Figure (table): ISO11898 (high speed) against ISO11519-2 (low speed): speed, length, node count (30 and 20), CAN_H, CAN_L and difference voltages min/nom/max for each level, twisted pair, closed or open bus, impedance, resistance per metre, delay, termination (120 ohm or 2.2 kohm), capacitances | dropped | The board only does one of the two kinds |
| 463 | Figure: the two physical layers: closed bus with 120 ohm ends (125 k to 1 Mbps) and open bus with 2.2 kohm resistors (10 k to 125 kbps), with waveforms | dropped | The board only does one of the two kinds |
| 463 | ISO11898 makes a fast short closed-loop network: 40 m, 1 Mbps, 120 ohm at both ends to reduce reflections | kept | Find a friend |
| 463 | ISO11519-2 makes a slow long open network: 1 km, 125 kbps, the two wires not looped, each with a 2.2 kohm resistor in series | dropped | The board only does one of the two kinds |
| 463 | This experiment uses ISO11898: dominant is logic 0 (CAN_H minus CAN_L about 2.5 V), recessive is logic 1 (difference 0 V) | kept | What if two talk at once?, without the voltages |
| 463 | Dominant wins: if any unit drives dominant the bus is dominant; recessive only if all are recessive (like the wired AND of I2C SDA) | kept | What if two talk at once?, without the voltages |
| 463 | Figure: network of nodes 1 to n; inside a node, MCU application, CAN controller, CAN transceiver, CANTX and CANRX, CAN high and low to the bus | kept | The introduction, in words |
| 463 | A transceiver is needed between controller and bus; the board uses a TJA1040 | kept | The tip of TJA1040 |
| 463-464 | Five frame types: data, remote, error, overload, interframe space | kept | sleepy cauliflower, the two that matter |
| 464 | Data and remote frames come in standard format (11-bit ID) and extended format (29-bit ID) | kept | sleepy cauliflower |
| 464 | Figure (table): purpose of each frame type (send data, request data with the same ID, report an error, receiver not ready, separate frames) | dropped | The chip builds the message; the reader never sees these bits |
| 464 | Only the data frame is explained; its 7 fields: start of frame, arbitration, control, data (0 to 8 bytes), CRC, ACK, end of frame | kept | Nobody has an address and Did anybody hear me?, in plain words |
| 464 | Figure: complete data frame in standard and extended format with field widths and bit names; D is dominant, R is recessive | dropped | The chip builds the message; the reader never sees these bits |
| 465 | Start of frame: one dominant bit, same in both formats | dropped | The chip builds the message; the reader never sees these bits |
| 465 | Figure: arbitration field in both formats | dropped | The chip builds the message; the reader never sees these bits |
| 465 | Standard ID: 11 bits, ID28 to ID18 sent in order; the top 7 bits must not all be recessive | kept | What if two talk at once?, in the diagram |
| 465 | Extended ID: 29 bits, base ID28 to ID18 (same as standard) plus ID17 to ID0; the base ID top 7 bits must not all be recessive | dropped | The chip builds the message; the reader never sees these bits |
| 465 | RTR: 0 data frame, 1 remote frame; IDE: 0 standard, 1 extended; SRR is a recessive bit that takes the place of RTR | dropped | The chip builds the message; the reader never sees these bits |
| 465-466 | Control field: 6 bits giving the data length; figure of standard and extended versions | dropped | The chip builds the message; the reader never sees these bits |
| 466 | r0 and r1 are reserved, sent dominant, but the receiver accepts any combination | dropped | The chip builds the message; the reader never sees these bits |
| 466 | Figure (table): DLC3 to DLC0 levels for 0 to 8 data bytes | dropped | The chip builds the message; the reader never sees these bits |
| 466 | Data length is 0 to 8; a receiver does not treat DLC 9 to 15 as an error | kept | Say something, the code takes at most 8 |
| 466-467 | Data field: 0 to 8 bytes, most significant bit first, same in both formats; figure | dropped | The chip builds the message; the reader never sees these bits |
| 467 | CRC field: 15-bit CRC sequence and 1 delimiter bit, same in both formats; figure | dropped | The chip builds the message; the reader never sees these bits |
| 467 | The CRC covers start of frame, arbitration, control and data; the receiver computes it too and reports a mismatch | kept | Did anybody hear me? |
| 467 | ACK field: ACK slot and ACK delimiter, same in both formats; figure | kept | Did anybody hear me? |
| 467 | The sender sends both bits recessive; receivers that got a good message (no stuff, form or CRC error) drive the slot dominant; units that are bus-off or asleep, and the sender, do not acknowledge | kept | Did anybody hear me? |
| 468 | End of frame: 7 recessive bits, same in both formats; figure | dropped | The chip builds the message; the reader never sees these bits |
| 468 | Other frame types: see the CAN tutorial on the disc | dropped | The chip builds the message; the reader never sees these bits |
| 468 | Bit rate is the number of bits per second sent without resynchronisation | kept | 500,000 bits, cut into slices |
| 468 | A bit has four segments: synchronisation (SS), propagation (PTS), phase buffer 1 (PBS1), phase buffer 2 (PBS2) | dropped | The slices are enough, without their names |
| 468 | Segments are built from time quanta (Tq); the number per bit and per segment can be chosen, so units can sample together and the sample point can be set | kept | 500,000 bits, cut into slices |
| 469 | Figure (table): role of each segment and its Tq count (SS 1, PTS 1 to 8, PBS1 1 to 8, PBS2 2 to 8, total 8 to 25) and the resynchronisation jump width SJW (1 to 4 Tq) | dropped | We explain the one splitting that we use |
| 469 | Figure: example of a 10 Tq bit with three splits showing how the sample point moves | dropped | We explain the one splitting that we use |
| 469 | The sample point, where the level is read as the bit value, is at the end of PBS1; the baud rate is computed from this timing | kept | 500,000 bits, cut into slices |
| 470 | Arbitration: the first to send on an idle bus wins; simultaneous senders compare from the first arbitration bit, and the one with more consecutive dominant levels carries on | kept | What if two talk at once?, in the diagram |
| 470 | Figure: arbitration of unit 1 and unit 2 with the bus level | kept | What if two talk at once?, in the diagram |
| 470 | In the example unit 1 sends recessive where unit 2 sends dominant; unit 1 loses, switches to receiving, unit 2 keeps the bus | kept | What if two talk at once?, in the diagram |
| 470 | STM32F1 has bxCAN (Basic Extended CAN), CAN 2.0A and B, built to handle many messages with little CPU load, priorities for sending, and time-triggered support for safety-critical use | kept | 500,000 bits, cut into slices and Say something |
| 471 | bxCAN features: 2.0A and B active, up to 1 Mbps, time-triggered communication, 3 transmit mailboxes, 2 receive FIFOs 3 deep | dropped | We tell what our program uses |
| 471 | Filter banks: 28 shared by CAN1 and CAN2 on connectivity line chips, 14 on other STM32F103 | kept | Who's allowed in?, the 14 filters |
| 471 | The STM32F103ZET6 has one CAN controller; STM32F105/107 have two | dropped | About other chips |
| 471 | Figure: dual bxCAN block diagram with numbered regions 1 to 5 | dropped | A detail of the registers, the library takes care of it |
| 471-472 | CAN1 is master and CAN2 slave; only CAN1 controls the storage access controller, so CAN1's clock must be on to use CAN2 | dropped | A detail of the registers, the library takes care of it |
| 472 | Block 1, control core: control and status registers, mainly CAN_MCR and CAN_BTR are explained | dropped | A detail of the registers, the library takes care of it |
| 472-473 | Figure: CAN_MCR layout, offset 0x00, reset 0x00010002 | dropped | A detail of the registers, the library takes care of it |
| 472 | CAN_MCR bits DBF, RESET, TTCM, ABOM (manual text) | dropped | A detail of the registers, the library takes care of it |
| 473 | CAN_MCR bits AWUM, NART, RFLM, TXFP, SLEEP, INRQ (manual text) | dropped | A detail of the registers, the library takes care of it |
| 473-474 | CAN_BTR: test mode, bit rate and segments; figure of layout, offset 0x1C, reset 0x01230000; fields SILM, LBKM, SJW, TS2, TS1, BRP with their time formulas | dropped | A detail of the registers, the library takes care of it |
| 474 | Test modes: SILM and LBKM in CAN_BTR select normal, silent, loop back, or loop back with silent | kept | Talk to yourself first |
| 474 | Normal mode: requested by clearing INRQ; the controller waits for 11 recessive bits to synchronise; hardware confirms by clearing INAK | dropped | We use two of the four modes |
| 474-475 | Silent mode (SILM=1): receives valid data and remote frames, sends only recessive, cannot start a transmission; dominant bits it needs are routed internally; for watching bus traffic | dropped | We use two of the four modes |
| 475 | Figure: silent mode connection | dropped | We use two of the four modes |
| 475 | Loop back mode (LBKM=1): own messages are treated as received (after filtering); ignores ACK errors and the CANRX pin; frames can be watched on CANTX; for self test; figure | kept | Talk to yourself first |
| 475-476 | Loop back with silent: "hot self test" without disturbing a live bus, CANRX disconnected and CANTX held recessive; figure | dropped | We use two of the four modes |
| 476 | The modes need no wiring change: the loop is inside the chip, not through CAN_Tx/Rx or the transceiver (the text says STM32F767) | kept | Talk to yourself first |
| 476 | STM32 merges propagation and phase segment 1: a bit has SYNC_SEG, BS1 and BS2; figure of bit timing | kept | 500,000 bits, cut into slices |
| 476 | SYNC_SEG: where the edge should occur, fixed 1 quantum | kept | 500,000 bits, cut into slices |
| 476 | BS1: defines the sample point, includes PROP_SEG and PHASE_SEG1, 1 to 16 quanta, can lengthen automatically | kept | 500,000 bits, cut into slices |
| 476 | BS2: defines the transmit point, PHASE_SEG2, 1 to 8 quanta, can shorten automatically | kept | 500,000 bits, cut into slices |
| 477 | BTR may only be written in a special mode (the text says standby) to avoid programming errors; TS1 and TS2 set BS1 and BS2 | dropped | A detail of the registers, the library takes care of it |
| 477 | Figure: baud rate formula (nominal bit time = 1 tq + tBS1 + tBS2; tq = (BRP+1) x tPCLK) | kept | 500,000 bits, cut into slices |
| 477 | tPCLK is the APB1 clock, 36 MHz by default | kept | 500,000 bits, cut into slices |
| 477 | Worked example: TS1=7, TS2=8, BRP=3 gives 54000/[(8+9+1)x4] = 500 kbps | kept | 500,000 bits, cut into slices, with our own numbers |
| 477 | Block 2, transmit mailboxes: 3 mailboxes; a scheduler decides which goes first; mailbox registers are in the manual | kept | Say something |
| 477 | Block 3, acceptance filters: 28 banks on connectivity chips, 14 on ours; keep wanted messages, drop the rest; each bank has two 32-bit registers CAN_FxR1 and CAN_FxR2 | kept | Who's allowed in? |
| 477-478 | Filter scale: one 32-bit filter (STDID, EXTID, IDE, RTR) or two 16-bit filters (STDID, RTR, IDE, EXTID[17:15]) | dropped | We use one filter |
| 478 | Mask mode: one register is the ID, the other says which bits must match; list mode: both are IDs and every bit must match | kept | Who's allowed in?, the mask |
| 478 | Figure: CAN_FMR bank layouts for the four combinations of scale and mode, with filter numbers | dropped | A detail of the registers, the library takes care of it |
| 478 | Use mask mode to pass a group of IDs, list mode to pass one ID; leave unused banks disabled | kept | Who's allowed in? |
| 479 | Filters are numbered from 0; the highest number depends on mode and scale | dropped | We use one filter |
| 479 | Example: bank 0, 32-bit mask mode, FR1=0xFFFF0000 and FR2=0xFF00FF00 accepts only 0xFFxx00xx | dropped | We use one filter |
| 479 | Block 4, receive FIFOs: two FIFOs of three mailboxes each, managed by hardware | kept | Who's allowed in? |
| 479 | FIFO states: empty, pending_1 (FMP=01), read the output mailbox then release with RFOM; pending_2 (10), pending_3 (11) | dropped | A detail of the registers, the library takes care of it |
| 479-480 | Overrun: a fourth message sets FOVR; with RFLM=0 the newest overwrites the last one, with RFLM=1 the new one is dropped and the oldest three stay | dropped | A detail of the registers, the library takes care of it |
| 480 | FIFO interrupts in CAN_IER: FMPIE (message pending), FFIE (full, FULL flag), FOVIE (overrun) | dropped | A detail of the registers, the library takes care of it |
| 480 | Block 5: CAN2 is like CAN1, shares the filters and needs CAN1's clock | dropped | About other chips |
| 480 | CAN registers are not explained further; see the manual; it is fine to skip hard parts because the library only needs simple setup | kept | Linked from the tip of CAN |
| 480 | 39.2: it is fine to learn the software first and come back to the theory; library files stm32f10x_can.c and .h | kept | Talk to yourself first |
| 480 | Step 1: enable the clocks (CAN is on APB1, plus the port), set the pins to their alternate function; only CAN1 here: PA11 = CAN1_RX, PA12 = CAN1_TX | kept | 500,000 bits, cut into slices |
| 481 | Code: GPIOA and CAN1 clocks; PA11 input with pull-up; PA12 alternate push-pull 50 MHz | kept | 500,000 bits, cut into slices |
| 481 | Step 2: CAN_Init(CANx, struct) sets mode and baud rate | kept | 500,000 bits, cut into slices |
| 481 | Code: CAN_InitTypeDef with its eleven members | kept | 500,000 bits, cut into slices |
| 481-482 | Members CAN_Prescaler (text: 1 is added before writing BRP), CAN_Mode (normal, loop back, silent, silent loop back; only the first two used), CAN_SJW (1 to 4 tq), CAN_BS1 (1 to 16), CAN_BS2 (1 to 8) | kept | 500,000 bits, cut into slices |
| 482 | Members CAN_TTCM (time triggered), CAN_ABOM (automatic bus-off recovery), CAN_AWUM (automatic wake up on bus activity) | dropped | We only need the coming back after mistakes |
| 482 | Members CAN_NART (text: automatic retransmission until success), CAN_RFLM (locked FIFO drops new data, otherwise overwrite), CAN_TXFP (send in request order, otherwise by ID priority) | kept | What we changed, corrected |
| 482 | Formula: baud = Fpclk1 / ((BS1 + BS2 + 1) x Prescaler) | kept | 500,000 bits, cut into slices |
| 482-483 | Code: example setup for normal mode, stated as 500 kbps: all options disabled except NART, SJW 1tq, BS1 7tq, BS2 6tq, prescaler 6 | kept | 500,000 bits, cut into slices |
| 483 | Step 3: set the filter with CAN_FilterInit(struct) | kept | Who's allowed in? |
| 483 | Code: CAN_FilterInitTypeDef with its nine members | kept | Who's allowed in? |
| 483-484 | Members FilterIdHigh, FilterIdLow, FilterMaskIdHigh, FilterMaskIdLow: meaning in 32-bit and 16-bit, mask and list modes | kept | Who's allowed in? |
| 484 | Members FIFOAssignment (FIFO0 or 1), FilterNumber (0 to 27), FilterMode (list or mask), FilterScale (32 or 16 bit), FilterActivation | kept | Who's allowed in? |
| 484 | Code: filter 0, 32-bit mask mode, ID and mask all zero, to FIFO0, enabled | kept | Who's allowed in? |
| 484-485 | Step 4: optional interrupts with CAN_ITConfig(CANx, CAN_IT, state) | kept | Your turn |
| 485 | Figure: list of CAN_IT_ constants in stm32f10x_can.h | kept | Your turn |
| 485 | Example: CAN_IT_FMP0 (message pending in FIFO0), then NVIC priority and a handler such as CAN1_RX0_IRQHandler; the experiment leaves the interrupt off | kept | Your turn |
| 485 | Step 5: send with CAN_Transmit(CANx, CanTxMsg) | kept | Say something |
| 485-486 | CanTxMsg members: StdId (11 bits, 0 to 0x7FF), ExtId (29 bits), IDE (CAN_ID_STD or CAN_ID_EXT picks which), RTR (data or remote; remote has no data), DLC (0 to 8, text: 0 for remote), Data[8] | kept | Say something |
| 486 | Code: example of filling CanTxMsg and calling CAN_Transmit | kept | Say something |
| 486-487 | Receive with CAN_Receive(CANx, FIFO, CanRxMsg); code: CanRxMsg members including FMI | kept | Say something |
| 487 | Step 6: status; check the FIFO and call CAN_Receive; CAN_TransmitStatus, CAN_MessagePending, CAN_GetFlagStatus | kept | Say something |
| 487 | 39.3 hardware used: DS0, KEY_UP and KEY1, serial port 1, CAN controller, TJA1040 transceiver | kept | Talk to yourself first; the blinking DS0 is dropped, our program only uses DS1 for the alarm |
| 487 | Figure: CAN schematic: U8 TJA1040 (TXD 1, GND 2, VCC 3 to VCC5, RXD 4, VREF 5 unconnected, CAN_L 6, CAN_H 7, S 8 to GND), C42 104, C43 and C44 30 pF, R18 120 ohm, terminal P7 (1 CANH, 2 CANL) | kept | Find a friend |
| 487 | Figure: header P9: 6 CAN_RX, 5 CAN_TX, 4 PA11, 3 PA12, 2 USB_D-, 1 USB_D+ | kept | Find a friend |
| 488 | Figure: chip pin strip: PA11 pin 103 (USART1_CTS/CAN_RX/TIM1_CH4/USBDM), PA12 pin 104 (USART1_RTS/CAN_TX/TIM1_ETR/USBDP) | kept | Find a friend |
| 488 | PA11 and PA12 are shared by USB and CAN1, so P9 selects; jumper to the CAN side (the text also calls it header P2) | kept | Find a friend |
| 488 | Figure: board layout around P7, U8, R18, C42 to C44 and P9 with the two caps between CRX/PA11 and CTX/PA12 | kept | Find a friend, in words |
| 488 | R18 is the 120 ohm terminator; remove it if the board is not at an end of the bus | kept | Find a friend |
| 488 | Join CANH to CANH and CANL to CANL between two boards, do not cross them | kept | Find a friend |
| 488 | DS0 shows the system runs, KEY_UP switches mode, KEY1 sends, serial port 1 prints | kept | Talk to yourself first; the blinking DS0 is dropped, our program only uses DS1 for the alarm |
| 488-489 | Program outline: initialise CAN1 (mode, baud, filter), write send and receive functions, write main | kept | The order of the sections |
| 489 | Project 31 (CAN experiment) adds can.c in APP and stm32f10x_can.c in the library group; include the header path | kept | Talk to yourself first |
| 489-491 | Code: CAN_Mode_Init(tsjw, tbs2, tbs1, brp, mode): comments with ranges, formula and example 36M/((8+9+1)x4)=500 kbps, clocks, pins, init struct, filter 0 accept all, optional FIFO0 interrupt with NVIC on USB_LP_CAN1_RX0_IRQn (priority 1, 0) | kept | 500,000 bits, cut into slices |
| 491 | The function's parameters let the user change baud rate and mode; they are documented at the top | kept | Talk to yourself first, the mode |
| 491-492 | Code: CAN_Send_Msg(msg, len): standard data frame ID 0x12, transmit, wait while status is failed up to 0xFFF, return 0 ok or 1 failed | kept | Say something |
| 491-492 | Code: CAN_Receive_Msg(buf): return 0 if FIFO0 empty, else copy the data and return DLC | kept | Say something |
| 492 | Send sets ID, length and data and requests transmission; receive copies data into buf | kept | Say something |
| 492-494 | Code: main: init at 72 MHz, priority group 2, LED, USART 115200, keys, CAN normal 500 kbps; KEY_UP toggles mode and prints it; KEY1 sends bytes 0 to 7 and prints them or "Send Failed!"; prints received bytes; DS0 toggles every 200 ms | kept | Talk to yourself first and Find a friend; the blinking DS0 is dropped, our program only uses DS1 for the alarm |
| 494 | Explanation of main, including that the starting mode is called loop back CAN_Mode_Normal and that DS0 blinks every 200 ms | kept | Talk to yourself first and Find a friend; the blinking DS0 is dropped, our program only uses DS1 for the alarm |
| 494-495 | Result: DS0 blinks; in normal mode two boards with the same program exchange data with KEY1; with only one board switch to loop back with KEY_UP and see sent and received data | kept | Talk to yourself first and Find a friend; the blinking DS0 is dropped, our program only uses DS1 for the alarm |
| 495 | Open the serial assistant on the disc; USB cable to the board's USB download port, P4 jumper caps fitted | moved | 21: Your board says hello |
| 495 | Figure: serial assistant showing LoopBack Mode, sent data and received data | kept | Talk to yourself first, with our own output |
| 495 | With one board, normal mode shows only sending; receiving needs the other board to press KEY1; loop back shows both | kept | Talk to yourself first |
| 495 | Warning (red): put P9 to the CAN side (PA11 to CRX, PA12 to CTX); figure repeated | kept | Find a friend |
| 496 | Homework: change the CAN baud rate to 250 kbps (hint: use the formula) | kept | Before you go on, take a guess |
