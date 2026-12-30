# Coverage: chapter 51

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 769 | Chapter 51 "Music player experiment": MP3 players were once everywhere; the board's VS1053 decodes MP3, OGG, WMA, WAV, FLAC, AAC, MIDI and more | kept | The introduction and Somebody who only does music |
| 769 | What the program does: check the SD card, VS1053 RAM test and sine test, then play the MUSIC folder (must be in the card root) in a loop | kept | The player; the RAM test is a task in Your turn |
| 769 | Screen shows song name, elapsed time, total time, number of songs and current number; DS0 shows the program runs | kept | The player, in the serial window; DS0 changes every second |
| 769 | Keys: KEY0 next, KEY2 previous, KEY_UP and KEY1 volume | kept | The player |
| 769 | Chapter map 51.1 to 51.4: VS1053, hardware, software, result | dropped | Our page has its own contents list |
| 770 | VS1053 by VLSI (Netherlands), successor of VS1003; decodes many formats and encodes ADPCM and OGG | kept | Somebody who only does music (the company is Finnish, see errata.md) |
| 770 | Inside: VS_DSP core, 16K instruction RAM, 0.5K data RAM, SPI control, 8 GPIO, a UART, variable-rate stereo ADC (mic, mic plus line, or 2 line), stereo DAC, headphone amplifier | kept | Somebody who only does music, the parts that we use |
| 770 | Features: decoding list (FLAC needs a patch); OGG (patch) or IMA ADPCM encoding of mic or line input; bass and treble; EarSpeaker spatial effect | kept | Somebody who only does music and the sleepy cauliflower |
| 770 | Features: single clock 12 to 13 MHz, internal PLL, low power, DAC with no phase error between channels, zero-cross smooth volume, 30 ohm headphone driver | dropped | Data of the chip that we never need; the datasheet has it |
| 770 | Features: separate analog, digital and I/O supplies, 16 KB RAM for user code, I2S for external DAC, SPI, slave use, SPI flash boot, debug UART, extensible by software and GPIO | dropped | Data of the chip that we never need; the datasheet has it |
| 771 | Versus VS1003: more formats (OGG, FLAC, OGG encoding), 8 GPIO not 4, 16 KiB instruction RAM not 5.5, I2S, EarSpeaker, better DAC and sound | dropped | Data of the chip that we never need; the datasheet has it |
| 771 | Pin compatible with VS1003, but CVDD is 1.8 V instead of 2.5 V, so the regulator must change | dropped | Data of the chip that we never need; the datasheet has it |
| 771 | Takes the audio stream over SPI; can be a slave or a stand-alone master; used as a slave here; decodes what it is fed, listen on headphones | kept | Somebody who only does music |
| 771 | The board carries a VS1053; its schematic follows | kept | The photo in the introduction, and Good morning! for the crystal; the headphone warning comes from this schematic |
| 772 | Schematic figure: U9 VS1053B, U10 AMS1117-1.8 for CVDD, 12.288 MHz crystal, microphone bias network, LINE_IN and PHONE sockets, output RC filters | kept | The photo in the introduction, and Good morning! for the crystal; the headphone warning comes from this schematic |
| 772 | Seven wires to the STM32: MISO PA6, MOSI PA7, SCK PA5, XCS PF7, XDCS PF6, DREQ PC13, RST PE6 | kept | One bus, two doors |
| 772 | RST is the active-low reset; DREQ tells the host whether the chip can take data; the SPI bus is SPI1, used with XCS and XDCS for different operations | kept | One bus, two doors |
| 772-773 | Two SPI modes: VS1002 native ("new", the default, the only one covered) and VS1001 compatible | kept | One bus, two doors, NEW_WAY |
| 773 | Figure: signal table in new mode: XDCS and XCS chip selects (high forces standby, SO high impedance; SM_SDISHARE shares XCS, not advised), SCK may be paused while selected | kept | One bus, two doors |
| 773 | Figure: SI sampled on the rising SCK edge (change it on the falling edge); SO changes on the falling edge and is high impedance during writes | dropped | It is the normal way of SPI that SPI_StructInit gives us |
| 773 | SDI carries audio data, SCI carries commands; SDI is plain SPI gated by DREQ: when high, send up to 32 bytes | kept | One bus, two doors and The hungry chip |
| 773 | SCI frame: instruction byte (read 0x03, write 0x02), address byte, 16-bit word, MSB first | kept | Slowly in the office, quickly in the kitchen |
| 773 | Figure and text: SCI read: XCS low, 0x03, address, data comes out on SO, SI ignored | kept | Slowly in the office, quickly in the kitchen |
| 773-774 | Figure and text: SCI write: XCS low, 0x02, address, data on SI, SO stays low | kept | Slowly in the office, quickly in the kitchen |
| 774 | DREQ pulses low after each SCI operation (execution time): wait for DREQ high before an SCI access | kept | Slowly in the office, quickly in the kitchen |
| 774 | Figure: table of the 16 SCI registers 0x0 to 0xF with type, reset value and purpose (MODE 0x0800, STATUS 0x000C, rest 0); only some are explained | kept | One bus, two doors, the registers that we use |
| 775 | MODE: the key control register, reset value 0x0800 (new mode) | kept | One bus, two doors |
| 775 | Figure: MODE bits 0 to 7: DIFF, LAYER12, RESET, CANCEL, EARSPEAKER_LO, TESTS, STREAM, EARSPEAKER_HI | kept | One bus, two doors, the bits that we use |
| 775 | Figure: MODE bits 8 to 15: DACT, SDIORD, SDISHARE, SDINEW, ADPCM, unused, LINE1 (mic or line), CLK_RANGE (12 to 13 or 24 to 26 MHz) | kept | One bus, two doors, the bits that we use |
| 775 | SM_RESET (bit 2) gives a soft reset, advised after every song; SM_SDINEW (bit 11) stays 1; other bits default, see datasheet | kept | The end of a song |
| 775 | BASS register figure: treble amplitude bits 15:12 (1.5 dB steps, -8 to 7, 0 off), treble limit bits 11:8 (1000 Hz steps) | kept | The sleepy cauliflower, without the bits |
| 775 | BASS register figure: bass boost bits 7:4 (1 dB steps, 0 to 15, 0 off), bass limit bits 3:0 (10 Hz steps, 2 to 15) | kept | The sleepy cauliflower, without the bits |
| 775 | Set tone to taste with BASS; EarSpeaker is controlled in MODE | kept | The sleepy cauliflower, without the bits |
| 775-776 | CLOCKF figure: SC_MULT bits 15:13 (CLKI = XTALI x (SC_MULT x 0.5 + 1)), SC_ADD bits 12:11 (x 0.5), SC_FREQ bits 10:0 | kept | Good morning! |
| 776 | SC_FREQ = (XTALI - 8000000) / 4000, only when the crystal is not 12.288 MHz | dropped | Our crystal has 12.288 MHz |
| 776 | With the 12.288 MHz crystal, CLOCKF = 0x9800, described as 3 times the input clock plus 1.0 times | kept | Good morning!, with the right numbers for this chip (see errata.md) |
| 776 | DECODE_TIME: decoded seconds; it accumulates, so clear it before each song | kept | Good morning! |
| 776 | HDAT0 and HDAT1: stream header data, meaning depends on format; used to get the bit rate and so the total length | kept | What are you playing?, for the kind of file; we do not show the bit rate |
| 776 | VOL: left and right separately, 0 to 254 per channel, 0.5 dB attenuation per step, so smaller is louder; 0x0000 loudest, 0xFEFE quietest | kept | Louder! No, softer! |
| 776 | Warning: writing 0xFFFF to VOL powers the chip down | kept | The second guess |
| 776 | Pointer to the VS1053 datasheet for more | kept | The sleepy cauliflower |
| 776-777 | Playing step 1, reset: hardware (RST low) and software (SM_RESET); do both before every song | kept | Good morning! and The end of a song |
| 777 | Step 2: set MODE, CLOCKF, BASS, VOL and so on | kept | Good morning! |
| 777 | Step 3: feed any supported file, the chip recognises it; whenever DREQ goes high send 32 bytes, until the end | kept | The hungry chip |
| 777 | Hardware used: DS0, KEY_UP, KEY2, KEY1, KEY0, serial port 1, TFTLCD, SD card, external flash, VS1053; role of each | kept | The player, and the introduction for the headphones |
| 777-778 | Note: you need a TF card with a MUSIC folder of songs, and headphones in the PHONE socket of the MP3 module | kept | The player, and the introduction for the headphones |
| 778 | Restated goals; project 43 adds vs10xx.c, mp3player.c and vs10xx.h, mp3player.h, flac.h; only key parts shown | dropped | We show every new file |
| 778-779 | Code: VS_Soft_Reset: wait DREQ, dummy byte 0xFF, write MODE 0x0804 until it reads 0x0800, wait 2 ms (at least 1.35), up to 100 tries | kept | Good morning! |
| 778-779 | Code: VS_Soft_Reset (cont.): wait DREQ, write CLOCKF 0x9800 until read back, delay 20 ms | kept | Good morning! |
| 779 | Code: VS_WR_Cmd: wait DREQ, slow SPI, XDCS high, XCS low, send 0x02, address, high and low byte, XCS high, fast SPI | kept | Slowly in the office, quickly in the kitchen |
| 779 | Writes are faster than reads (CLKI/4 against CLKI/7); CLKI/4 failed for register writes in tests, so write slowly and send audio at CLKI/4 | kept | Slowly in the office, quickly in the kitchen |
| 779-780 | Code: VS_RD_Reg: same framing with 0x03, read two bytes into a 16-bit value; never read at the fast speed | kept | Slowly in the office, quickly in the kitchen |
| 780 | The rest of vs10xx.c, vs10xx.h and flac.h is not printed; flac.h holds the FLAC decoding patch | dropped | Our files are complete, and we do not play FLAC |
| 780 | Code: mp3_play_song: return codes 0 done, 1 next, 2 previous, 0xFF error; allocate a FIL and a 4096-byte buffer | kept | The player, play |
| 780 | Code: mp3_play_song: VS_Restart_Play, VS_Set_All, reset decode time, load the patch if the type is FLAC (0x4C) | kept | The player, without FLAC |
| 781 | Code: mp3_play_song: open the file, read 4096 bytes, send in 32-byte pieces with VS_Send_MusicData; end when fewer than 4096 read | kept | The player |
| 781 | Code: while the chip is busy, scan keys (KEY0 next, KEY2 previous) and refresh the song information | kept | The player |
| 781 | Code: volume keys step mvol by 5 within 100 to 250; shown as (mvol - 100) / 5, that is 0 to 30 | kept | The player, in percent |
| 782 | Code: close the file, free the buffers, return the result | kept | The player |
| 782 | Explanation: the core of the player: patch if FLAC, feed 32 bytes per DREQ to the end, handle keys and show bit rate, time and total time; other source not covered | kept | The player |
| 782-783 | Code: main setup: SysTick, interrupt group, LED, USART1, LCD, keys, flash, VS_Init, memory pool, FatFs, mount "0:" and "1:" | kept | The player |
| 783 | Code: main: wait for the fonts, print titles and key help | dropped | We need no fonts |
| 783 | Code: main loop: VS_Ram_Test printed over serial, VS_Sine_Test, then mp3_play | kept | The player; the RAM test is a task in Your turn |
| 783-784 | Explanation of main: after the two tests, play the MUSIC folder | kept | The player; the RAM test is a task in Your turn |
| 784 | Result: the card needs a MUSIC folder with files (.mp3, .wav and so on); playback starts on its own | kept | The player |
| 784 | Figure and text: screen shows titles, song name, elapsed and total time, bit rate, song number and volume (photo: 00:20/04:40, 192 Kbps, 001/003, VOL 24); DS0 blinks with playback | kept | The player |
| 784 | Headphones in the module socket; KEY0 and KEY2 change song, KEY_UP louder, KEY1 quieter | kept | The player |
| 784 | Closing: a simple MP3 player that can be improved into a practical one; imagine your own | dropped | We have smaller tasks |
| 784 | Homework heading is present but no task is given | dropped | Nothing to keep; we wrote our own tasks |
