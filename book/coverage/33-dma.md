# Coverage: chapter 33

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 367 | Chapter 33 is called "DMA experiment" | kept | The title and the introduction |
| 367 | DMA was mentioned in earlier chapters; this one teaches it | kept | The title and the introduction |
| 367 | Goal: KEY_UP starts a DMA transfer over serial port 1; DS1 blinks until the transfer ends; DS0 blinks to show the system runs | kept | Do something else in the meantime |
| 367 | Reading: STM32F10x Reference Manual (Chinese), DMA controller chapter (numbered 10 there), especially the registers | kept | Linked from the tip of DMA |
| 367 | Chapter map: 33.1 introduction, 33.2 configuration steps, 33.3 hardware design, 33.4 software design, 33.5 results | dropped | Our page has its own contents list |
| 368 | DMA means direct memory access: efficient transfer between peripheral and memory, or memory and memory | kept | The introduction |
| 368 | It is efficient because the CPU does not move the data and is free for other work | kept | The introduction |
| 368 | Hardware view: a path between RAM and I/O devices; "peripheral" usually means a data register (ADC, SPI, I2C, DCMI and so on); "memory" means SRAM, external memory or Flash | kept | What the DMA needs to know and Who asks the DMA? |
| 368 | Up to 2 DMA controllers (DMA2 only in high density parts): DMA1 has 7 channels, DMA2 has 5; each channel serves requests from one or more peripherals; an arbiter settles priority | kept | Who asks the DMA? |
| 368 | Feature list: 12 independently configurable channels (7 + 5) | kept | Who asks the DMA? |
| 368 | Feature list: each channel is wired to hardware DMA requests and also supports software triggering | kept | Who asks the DMA? |
| 368 | Feature list: four software priority levels (very high, high, medium, low) within a controller; ties are settled by hardware (request 0 before request 1) | kept | Who asks the DMA? |
| 368 | Feature list: independent source and destination widths (byte, half word, word) with packing and unpacking; addresses aligned to the width | dropped | We use the same width on both sides, and say in What we changed that it can differ |
| 368 | Feature list: circular buffer management | kept | What the DMA needs to know, diagram |
| 368 | Feature list: three event flags per channel (half transfer, complete, error), ORed into one interrupt request | kept | Variables that fill themselves, sleepy cauliflower |
| 368 | Feature list: memory to memory transfer | kept | Set up the transfer and Variables that fill themselves |
| 368 | Feature list: peripheral to memory and memory to peripheral | kept | Set up the transfer and Variables that fill themselves |
| 369 | Feature list: Flash, SRAM, peripheral SRAM, APB1, APB2 and AHB peripherals can be source or destination | kept | What the DMA needs to know, in general |
| 369 | Feature list: programmable transfer count, at most 65535 | kept | What the DMA needs to know |
| 369 | The DMA controller is a peripheral separate from the core; three parts of its block diagram are enough for programming | kept | The introduction |
| 369 | Figure: DMA block diagram (core, bus matrix, Flash, SRAM, DMA1 and DMA2 with channels and arbiters, request lines from APB peripherals, Ethernet MAC, USB OTG FS), red boxes 1 to 3 | dropped | The DMA section tells the story; the roads are in 3 |
| 369 | Block 1, request: the peripheral sends a request, the controller answers with an acknowledge, and the transfer starts after the handshake | kept | Who asks the DMA? |
| 369 | DMA1 has 7 channels and DMA2 has 5, and each channel is tied to different peripheral requests | kept | Who asks the DMA? |
| 370 | Figure: DMA1 request table (channels 1 to 7: ADC1, SPI1 and SPI2, USART1 to 3, I2C1 and 2, TIM1 to TIM4); USART1_TX is channel 4 | kept | Who asks the DMA?, linked to ST's table |
| 370 | Figure: DMA2 request table (channels 1 to 5: ADC3, SPI3, UART4, SDIO, TIM5, TIM6 and DAC channel 1, TIM7 and DAC channel 2, TIM8) | kept | Who asks the DMA?, linked to ST's table |
| 370 | Note: the ADC3, SDIO and TIM8 requests exist only in high density parts | kept | Who asks the DMA?, linked to ST's table |
| 370 | Block 2, channel: 12 programmable channels; a channel can take requests from several peripherals but only one at a time | kept | Who asks the DMA? |
| 370 | Block 3, arbiter: orders simultaneous requests in two stages; stage one is software priority in DMA_CCRx with four levels | kept | Who asks the DMA? |
| 371 | Stage two is hardware: at equal software priority the lower channel number wins (the original says channel 0 beats channel 1) | kept | Who asks the DMA? |
| 371 | In high density and connectivity line parts DMA1 has priority over DMA2 | dropped | A detail for rare cases |
| 371 | Configuring data: source, destination, unit, amount, and one shot or circular | kept | What the DMA needs to know |
| 371 | Three directions: peripheral to memory, memory to peripheral, memory to memory | kept | What the DMA needs to know |
| 371 | DIR, bit 4 of DMA_CCR: 0 reads from the peripheral, 1 from memory; DMA_CPAR holds the peripheral address, DMA_CMAR the memory address | dropped | The library takes care of the registers |
| 371 | Peripheral to memory, ADC example: peripheral address is the ADC data register, memory address is our variable, the peripheral is the source | kept | Variables that fill themselves |
| 371 | Memory to peripheral, serial example: peripheral address is the serial data register, memory address is our buffer, the peripheral is the destination | kept | What the DMA needs to know |
| 371 | Memory to memory, Flash to SRAM example: Flash takes the peripheral address as source, our buffer the memory address, and MEM2MEM (bit 14) must be 1 | kept | Set up the transfer, in one sentence |
| 372 | The amount is set in DMA_CNDTR (called a 32 bit register), at most 65535 items at once | kept | What the DMA needs to know |
| 372 | Claim: source and destination widths must match; the serial data register is 8 bits so the data must be 8 bits | kept | What we changed, corrected |
| 372 | PSIZE[1:0] and MSIZE[1:0] in DMA_CCR select 8, 16 or 32 bits for each side | kept | What the DMA needs to know |
| 372 | Pointer increment is set by PINC and MINC; sending over serial increments the memory pointer and keeps the peripheral address fixed | kept | What the DMA needs to know, diagram |
| 372 | Completion is found by polling a flag or by interrupt: half, complete and error flags per channel; details in DMA_ISR | kept | Variables that fill themselves, sleepy cauliflower |
| 372 | One shot mode stops after one pass; to go again the channel must be disabled and set up again | kept | Set up the transfer |
| 372 | Circular mode (CIRC bit) reloads the initial setup and repeats | kept | What the DMA needs to know and Variables that fill themselves |
| 372 | DMA registers are not covered for lack of space; see section 10.4 of the reference manual, skip if unclear since the library is used | kept | Linked from the tip of DMA |
| 373 | Configuration steps with the library; the functions are in stm32f10x_dma.c and stm32f10x_dma.h | kept | Do something else in the meantime |
| 373 | Step 1: enable the DMA controller clock (the original says through AHB1ENR); RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE) | kept | Set up the transfer and broccoli |
| 373 | Step 2: initialise the channel (channel, peripheral and memory addresses, priority, count) with DMA_Init | kept | Set up the transfer |
| 373 | First argument picks the channel; the original gives the range DMA1_Channel_0 to 7 and DMA2_Channel_0 to 5; second is a DMA_InitTypeDef pointer | kept | Set up the transfer |
| 373 | Code listing: DMA_InitTypeDef with its eleven members, pages 373 to 374 | kept | Set up the transfer |
| 374 | DMA_PeripheralBaseAddr (DMA_CPAR): usually the data register address such as &USART1->DR; in memory to memory mode one of the memory areas | kept | Set up the transfer |
| 374 | Memory base address (DMA_CMAR, written here as DMA_Memory0BaseAddr): start of our buffer, for example an array name | kept | Set up the transfer |
| 374 | DMA_DIR: direction (original: DIR[1:0] and three choices); here memory to peripheral, written DMA_DIR_MemoryToPeripheral | kept | Set up the transfer |
| 374 | DMA_BufferSize (DMA_CNDTR): the number of items in one transfer | kept | Set up the transfer |
| 374 | DMA_PeripheralInc (PINC): usually disabled because a peripheral has one data register | kept | Set up the transfer |
| 374 | DMA_MemoryInc (MINC): enabled, since the buffer holds many items | kept | Set up the transfer |
| 374 | DMA_PeripheralDataSize (PSIZE): byte, half word or word; byte here | kept | Set up the transfer |
| 374 | DMA_MemoryDataSize (MSIZE): byte here, to match the array | kept | Set up the transfer |
| 374 | DMA_Mode (CIRC), pages 374 to 375: normal or circular; a 64 byte example would repeat from the start in circular mode; normal is used | kept | Set up the transfer |
| 375 | DMA_Priority (PL[1:0]): four levels, only meaningful with several channels in use, medium chosen (the paragraph is printed twice) | kept | Set up the transfer |
| 375 | DMA_M2M (bit 14 MEM2MEM): used for memory to memory mode | kept | Set up the transfer |
| 375 | Code listing: the DMA_InitTypeDef filling (PeripheralDST, memory increment, byte widths, normal, medium, M2M off) and DMA_Init | kept | Set up the transfer |
| 375 | Step 3: enable the DMA request in the peripheral (from the request map) | kept | Set up the transfer and Your turn |
| 376 | Code: USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE); use USART_DMAReq_Rx for receive; other peripherals have their own DMA enable functions | kept | Set up the transfer and Your turn |
| 376 | Step 4: enable the channel with DMA_Cmd; USART1_TX is DMA1_Channel4, taken from the request map | kept | Set up the transfer |
| 376 | Code: DMA_Cmd(DMA1_Channel4, ENABLE); | kept | Set up the transfer |
| 376 | Step 5: check the transfer state with DMA_GetFlagStatus, for example DMA1_FLAG_TC4 | dropped | We count what is left instead of the flag |
| 376 | DMA_GetCurrDataCounter returns how many items are left, for example of DMA1_Channel4 | kept | Set up the transfer |
| 376 | DMA_SetCurrDataCounter sets the number of items | kept | Set up the transfer |
| 377 | Hardware used: DS0 and DS1, KEY_UP, serial port 1, DMA | kept | Do something else in the meantime |
| 377 | LEDs, button and serial circuit were covered earlier; DMA is inside the chip and needs only software | kept | Do something else in the meantime |
| 377 | Each press of KEY_UP sends an array in memory to USART1, seen on the serial port; DS1 blinks during the transfer to show the CPU doing other work, so DMA does not need the CPU | kept | Do something else in the meantime |
| 377 | Software goal restated (here DS1 blinking is said to show that the system runs) | kept | Set up the transfer and Do something else in the meantime |
| 377 | Program outline: (1) set up the DMA "stream" for USART1_TX, (2) write main | kept | Set up the transfer and Do something else in the meantime |
| 377 | Open project "4 experiment programs / 1 basic experiments / 25 DMA"; APP gains dma.c, StdPeriph_Driver gains stm32f10x_dma.c | dropped | We use our own projects |
| 377 | Using DMA requires adding stm32f10x_dma.c and the header path; only important functions are analysed | kept | Do something else in the meantime |
| 378 | Code listing: DMAx_Init(channel, par, mar, ndtr) with its header comment, pages 378 to 379 | kept | Set up the transfer |
| 378 | Code: enable the DMA1 clock; DMA_DeInit is commented out | kept | Set up the transfer |
| 378 | Code: fill the structure from the parameters and call DMA_Init | kept | Set up the transfer |
| 379 | Explanation: clock, structure, init; channel, peripheral address, memory address and count are parameters so they are easy to change | kept | Set up the transfer |
| 379 | Code listing: DMAx_Enable(channel, ndtr): disable the channel, set the count, enable it | kept | Set up the transfer |
| 379 | Explanation: disable, set count, enable; parameters make channel and count easy to choose | kept | Set up the transfer |
| 380 | Code listing: main program, pages 380 to 381 | kept | Do something else in the meantime |
| 380 | Code: send_buf_len defined as 5000 and u8 send_buf of that size | kept | Do something else in the meantime |
| 380 | Code: Send_Data fills the whole buffer with the character '5' | kept | Do something else in the meantime |
| 380 | Code: SysTick (72), priority group 2 | kept | Do something else in the meantime |
| 381 | Code: LED, USART1 115200, buttons; DMAx_Init(DMA1_Channel4, &USART1->DR, send_buf, 5000); Send_Data | kept | Do something else in the meantime |
| 381 | Code: on KEY_UP enable the USART1 transmit DMA request and start a transfer with DMAx_Enable | kept | Do something else in the meantime |
| 381 | Code: wait for DMA1_FLAG_TC4, clear it and leave; meanwhile toggle LED2 every 300 ms; a real program could do other work here | kept | Do something else in the meantime |
| 381 | Code: outside the wait, toggle LED1 every 20 passes of a 10 ms loop | dropped | DS1 shows enough here |
| 381 | Explanation: init calls; USART1_TX is on DMA1 channel 4 | kept | Set up the transfer and Do something else in the meantime |
| 382 | &USART1->DR is the peripheral address (called the receive data register); the array name is the memory address; 5000 bytes, all '5' | kept | Set up the transfer and Do something else in the meantime |
| 382 | The loop polls KEY_UP, starts one transfer, blinks DS1 until done; DS0 blinks at 200 ms intervals | dropped | Our program answers the button; it has no second blinking LED |
| 382 | Result: DS0 blinks; KEY_UP sends the array to serial port 1 while DS1 blinks until done | kept | Do something else in the meantime |
| 382 | Tip: the serial terminal is in "5 development tools / 4 common software / serial debug assistant" | moved | 21: Your board says hello |
| 382 | Warning: USB cable to the USB download port of the USB to serial module, with the P4 jumper caps fitted | moved | 21: Your board says hello |
| 382 | Figure: serial terminal screenshot at 115200 filled with the character 5, 5000 bytes received | kept | Do something else in the meantime, in words |
| 383 | Homework: move the ADC experiment to DMA; hint: pick the DMA "stream" and channel of ADC1, direction peripheral to memory | kept | Variables that fill themselves |
