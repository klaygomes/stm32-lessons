# Coverage: chapter 57

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 857 | Chapter 57 "LwIP Ethernet experiment": use the board's network port and LwIP for a TCP server, TCP client, UDP and a web server | kept | The introduction, Your very own web page and Chatting over TCP and UDP |
| 857 | Chapter map 57.1 to 57.5: TCP/IP and LwIP, DM9000, hardware, software, result | dropped | Our page has its own contents list |
| 858 | TCP/IP (Transmission Control Protocol / Internet Protocol) is the basic Internet protocol, built from IP at the network layer and TCP at the transport layer; it sets how devices join and how data moves | kept | Envelopes in envelopes |
| 858 | Four-level structure, each using the one below; TCP detects problems and asks for resending until data arrives correctly; IP gives each device an address | kept | Envelopes in envelopes |
| 858 | TCP/IP is not just the two protocols but the whole family; layers: network interface, network, transport, application | kept | Envelopes in envelopes |
| 858 | OSI has seven layers: physical, data link, network, transport, session, presentation, application, with their TCP/IP equivalents | dropped | A list of seven names that nobody needs here; the envelopes show the same idea (see errata.md) |
| 858 | Figure: table comparing OSI and TCP/IP (OSI numbered 1 = application to 7 = physical) | dropped | A list of seven names that nobody needs here; the envelopes show the same idea (see errata.md) |
| 858 | Here the DM9000 is the PHY and MAC, LwIP provides network and transport, the user writes the application | kept | Someone who knows all the rules and The chip that knows the cable |
| 858 | LwIP: small open-source TCP/IP stack by Adam Dunkels and others at SICS in Sweden; runs with or without an operating system; aims to keep TCP features while saving RAM | kept | Someone who knows all the rules, with version 2.2.1 |
| 859 | Needs a dozen or so KB of RAM and about 40K of ROM; latest version 2.1.2, this course uses 1.4.1 because most material is based on it | kept | Someone who knows all the rules, with version 2.2.1 |
| 859 | Project site savannah.nongnu.org/projects/lwip | kept | Someone who knows all the rules, with version 2.2.1 |
| 859 | Features: ARP; IPv4 and IPv6 with fragmentation, reassembly and forwarding; ICMP; IGMP multicast; UDP; TCP with congestion control, RTT estimation, fast recovery and retransmit | kept | Someone who knows all the rules, the parts that we use, and the sleepy cauliflower |
| 859 | Features: raw/callback, sequential and BSD socket APIs; DNS; SNMP; DHCP; AUTOIP; PPP and PPPoE | kept | Someone who knows all the rules, the parts that we use, and the sleepy cauliflower |
| 859 | Figure: lwip-1.4.1 download with folders doc, src, test and five other files | kept | Someone who knows all the rules, which folders we need |
| 860 | Important documents in doc: rawapi.txt (raw API) and sys_arch.txt (porting notes); src is the source; test holds test programs | kept | Someone who knows all the rules, which folders we need |
| 860 | Figure: src tree (api, core with ipv4, ipv6, snmp; include; netif with ppp) | kept | Someone who knows all the rules, which folders we need |
| 860 | src folders: api (Netconn and socket APIs, need an OS), core, include, netif (low-level interface) | kept | Someone who knows all the rules, which folders we need |
| 860 | Porting is left to a separate vendor tutorial on LwIP | kept | Bring the two together |
| 860 | DM9000: integrated single-chip fast Ethernet controller with a general processor interface, a 10/100M PHY and 4K double words of SRAM, low power, 3.3 V and 5 V I/O | kept | The chip that knows the cable |
| 860 | 8 or 16 bit access to internal memory; 10 Mbps over Cat 3, 4, 5 UTP | dropped | It does all of that by itself |
| 861 | 100 Mbps over Cat 5, IEEE 802.3u; auto-negotiation; IEEE 802.3x flow control | dropped | It does all of that by itself |
| 861 | Features: byte or word I/O commands; AUTO-MDIX 10/100M transceiver; back pressure in half duplex; 802.3x in full duplex; wake-up frame, link change and remote wake-up | dropped | It does all of that by itself |
| 861 | Features: 16K bytes SRAM; 3.3 V to 2.5 V regulator; IP/TCP/UDP checksum generation and checking; EEPROM loading of vendor and product ID; optional EEPROM | kept | The chip that knows the cable |
| 861 | Features: low power modes (cable detect reduction, power down, 1:1 or 1.25:1 transformer ratio); 3.3 V and 5 V compatible | dropped | We do not need these details |
| 861 | Figure: DM9000 block diagram (PHY, AUTO-MDIX, MAC with TX and RX machines, registers, internal SRAM, processor interface, EEPROM, LED) | dropped | We do not need these details |
| 861 | 100-pin and 48-pin versions; the board uses the 48-pin DM9000CEP and the text applies to it only | dropped | We do not need these details |
| 862 | INT (pin 34) is active high by default; pulling EECK (pin 20) high makes it active low; R56 pulls EECK up, so INT is active low on this board (warning) | dropped | We ask the chip, and do not use its interrupt pin |
| 862 | EECS (pin 21) sets bus width: pulled up means 8 bit, else 16; R55 is not fitted, so the board is 16 bit | kept | The chip that knows the cable, 16 wires |
| 862 | DMA-like access: write the internal address, a dummy read or write command loads data, the address then auto-increments by the bus width | kept | Out and in and The chip that knows the cable |
| 862 | 16K memory: first 3K transmit buffer, other 13K receive buffer | kept | Out and in and The chip that knows the cable |
| 862 | With IMR bit 7 set, a write past 3K wraps to address 0 and a read past 16K wraps to 0x0C00 | kept | Out and in and The chip that knows the cable |
| 862 | Transmit: two packets, index 1 and 2, in TX SRAM; control register 02h handles CRC and padding; status in registers 03h and 04h | kept | Out and in, with one packet at a time |
| 863 | Transmit steps: start address 0x00, index 1 is default after reset; write data, write the byte count, set bit 0 of register 02h; load index 2 meanwhile, then repeat for it | kept | Out and in, with one packet at a time |
| 863 | Receive: RX SRAM is a ring starting at 0x0C00 after reset | kept | Out and in (see errata.md) |
| 863 | Each received packet has a CRC field, data and a 4-byte header (01h, status, byte count low, byte count high), aligned to the bus width | kept | Out and in (see errata.md) |
| 863 | Figure: Ethernet schematic (DM9000 U11, 25 MHz crystal, R54 bias, R55 and R56 options, D4 diode on INT, RJ45 with LEDs and terminations) | kept | The chip that knows the cable |
| 864 | Figure: MCU pins: FSMC D0-D15, NOE, NWE, NE2 (PG9), A7 (PF13), DM9000_RST on PD7, DM9000_INT on PG6 | kept | The chip that knows the cable |
| 864 | The DM9000 sits on the FSMC with a 16-bit bus; chip select is FSMC_NE2, CMD is FSMC_A7; like the TFTLCD connection; 22 I/O pins in total | kept | The chip that knows the cable |
| 864 | Warning: DM9000_RST is shared with RS485_RE, so RS485 and Ethernet cannot be used together | kept | The romanesco |
| 864 | Warning: DM9000_INT is shared with NRF_IRQ, so the NRF module and Ethernet cannot be used together | dropped | We do not use the interrupt pin |
| 864 | Hardware used: DS0, DS1, serial port 1, TFTLCD, KEY_UP, KEY0, KEY1, KEY2, DM9000; bring your own network cable | kept | Plug it in |
| 865 | Start-up: init LwIP (DM9000, memory, DHCP, add and open the interface), wait for DHCP, show the address | kept | Bring the two together |
| 865 | If DHCP fails use static IP 192.168.1.122; start the web server and wait for keys | kept | Bring the two together, with an address that it finds by itself |
| 865 | KEY0 TCP server test, KEY1 TCP client test, KEY2 UDP test | kept | Chatting over TCP and UDP, all at the same time |
| 865 | TCP server: board address (DHCP or static), port 8088; PC tool in TCP client mode connects; the screen shows the client IP; KEY0 sends, received data shows on the LCD, KEY_UP quits | kept | Chatting over TCP and UDP |
| 865 | TCP client: set the remote IP with KEY0/KEY2, confirm with KEY_UP, port 8087; board keeps trying to connect; PC tool in TCP server mode; then as the server test | kept | Chatting over TCP and UDP |
| 865 | UDP: set the PC's IP with KEY0/KEY2, port 8089, confirm with KEY_UP; PC tool in UDP mode; press KEY0 on the board first so data can then flow both ways; KEY_UP quits | kept | Chatting over TCP and UDP |
| 865 | Web server: type the board's IP into a browser to control the LEDs and view ADC1 channel 5 and more | kept | Your very own web page, with the temperature (see errata.md) |
| 866 | DS0 shows the program runs | dropped | The LEDs belong to the web page |
| 866 | The chapter combines the UDP, TCP client, TCP server and web server experiments; code is in LWIP\lwip_app | dropped | Our own files, all shown in the chapter |
| 866 | Figure and text: five folders: lwip_comm (helper code) and four demos | dropped | Our own files, all shown in the chapter |
| 866 | Figure: project tree (Malloc, LWIP_APP with lwip_comm, the demos, fs, httpd, httpd_cgi_ssi; LWIP_NETIF with etharp, ethernetif; LWIP_CORE, ARCH, API) | dropped | Our own files, all shown in the chapter |
| 866 | All features are in the LWIP_APP files; see the source | dropped | Our own files, all shown in the chapter |
| 867 | Code step: main.c includes (memory, RTC, beeper, ADC, temperature, SRAM, timer, DM9000, LwIP and demo headers), extern udp_demo_flag | kept | Plug it in |
| 867 | Code step: lwip_test_ui(mode): bit 0 draws the title part, bit 1 the status part | kept | Plug it in, in the serial window |
| 868 | Code step: status part shows "lwIP Init Successed", DHCP or static IP, speed 10M or 100M from DM9000_Get_SpeedAndDuplex, and the three key hints | kept | Plug it in, in the serial window |
| 868 | Code step: init SysTick, priority group 2, LED, USART1 115200, LCD, keys, beeper, RTC, ADC, temperature sensor | kept | Plug it in |
| 868 | Code step: TIM3_Init(999,719) gives 100 Hz; init external SRAM and both memory pools | kept | Bring the two together, a clock with 1000 Hz |
| 868 | Code step: retry lwip_comm_init until it succeeds, showing "LWIP Init Falied!" and "Retrying..." | kept | Plug it in, it says that the chip does not answer |
| 869 | Code step: show success and "DHCP IP configing..."; with LWIP_DHCP loop on lwip_periodic_handle and lwip_pkt_handle until status 2 (got address) or 0xFF (timed out) | kept | Plug it in |
| 869 | Code step: draw the status, httpd_init, then the main loop: keys call the three tests and redraw the screen | kept | Plug it in |
| 869 | Code step: every 2 ms handle LwIP; blink "Please choose a mode!" and toggle LED1 every 200 loops | kept | Plug it in |
| 869 | Timer 3 provides the LwIP clock | kept | Bring the two together |
| 870 | lwip_comm_init initialises the DM9000, allocates memory, enables DHCP and adds and opens the interface | kept | Bring the two together |
| 870 | Warning: auto-negotiation retries for a long time and returns an error if it fails, so plug in the cable first | kept | Bring the two together, ours can wait for the cable |
| 870 | After DHCP the address is shown and the HTTP service starts | kept | Plug it in |
| 870 | The main loop offers the tests and calls the two handlers to run LwIP and poll for received data | kept | Plug it in |
| 870 | Result setup: with a router, connect both board and PC to it | kept | Plug it in |
| 870 | Without a router connect the cable straight to the PC and set its IPv4 properties (figure of the Windows dialogs) | kept | Bring the two together, no settings needed |
| 871 | PC settings: IP 192.168.1.106 (not .122 or .1), mask 255.255.255.0, gateway 192.168.1.1, DNS not needed | kept | Bring the two together, no settings needed |
| 871 | Figure and result: LCD shows title, lwIP Init Successed, Static IP 192.168.1.122, 100M, three key hints (direct cable case) | kept | Bring the two together, no settings needed |
| 871 | Test the link first with ping 192.168.1.122 from a command prompt (figure of replies) | kept | The broccoli |
| 872 | Ping succeeding means the connection is good | kept | The broccoli |
| 872 | Web server test needs no key: browse to 192.168.1.122 | kept | Plug it in |
| 872 | Figure: web page titled STM32F4x7 Webserver Demo with tabs Home, LED control, ADC status bar | kept | Your very own web page (see errata.md) |
| 872 | Three pages; home page (default) describes the STM32F4 series; LED Control: tick boxes and press Send | kept | Your very own web page (see errata.md) |
| 873 | Figure: LED control page (LED1, LED2, OFF, Send) and ADC page showing a converted value in mV from ADC1 channel 5, refreshed every second | kept | Your very own web page (see errata.md) |
| 873 | ADC page: turning the potentiometer changes the shown voltage | kept | Your turn 2, with other sensors |
| 873 | TCP server test: KEY0; LCD shows server IP and fixed port 8088 (photo) | kept | Chatting over TCP and UDP and Plug it in, with nc |
| 874 | PC tool: the network debugging assistant on the vendor disc (NetAssist) | kept | Chatting over TCP and UDP and Plug it in, with nc |
| 874 | Step: protocol TCP Client, server 192.168.1.122, port 8088, connect; LCD shows Client IP 192.168.1.106; tool shows connected (figure with "Hello World!" and board messages) | kept | Chatting over TCP and UDP and Plug it in, with nc |
| 874 | KEY0 sends to the PC, the PC can send to the board; after disconnecting, KEY_UP returns to the menu | kept | Chatting over TCP and UDP and Plug it in, with nc |
| 874 | TCP client test: KEY1, first set the server IP with KEY0/KEY2 to the PC's 192.168.1.106 | kept | Chatting over TCP and UDP and Plug it in, with @ and the address |
| 875 | Figure: LCD TCP client screen (local, remote IP, port 8087, STATUS Connected) | kept | Chatting over TCP and UDP and Plug it in, with @ and the address |
| 875 | KEY_UP confirms; the screen first shows Disconnected; PC tool: TCP Server, local 192.168.1.106, port 8087, open (figure) | kept | Chatting over TCP and UDP and Plug it in, with @ and the address |
| 875 | After a moment the LCD shows Connected | kept | Chatting over TCP and UDP and Plug it in, with @ and the address |
| 876 | Figure: LCD showing Connected and received "Hello World!" | kept | Chatting over TCP and UDP and Plug it in, with @ and the address |
| 876 | Data goes both ways, KEY0 sends from the board, KEY_UP returns to the menu | kept | Chatting over TCP and UDP and Plug it in, with @ and the address |
| 876 | UDP test: KEY2, set the remote IP as for the client; figure of the UDP screen (also lists KEY1:Connect) | kept | Chatting over TCP and UDP |
| 876 | Port 8089; UDP has no connection so the screen shows Connected at once | kept | Chatting over TCP and UDP |
| 877 | Step and figure: PC tool in UDP mode, local 192.168.1.106, port 8089, open; target 192.168.1.122:8089, ports must match | kept | Plug it in, ours answers every datagram |
| 877 | Press KEY0 once on the board so the tool learns its address, then send both ways; KEY_UP returns to the menu | kept | Plug it in, ours answers every datagram |
| 877 | Homework heading is present but no task is given; this is the last page of the PDF, no appendix follows | dropped | Nothing to keep; we wrote our own tasks |
