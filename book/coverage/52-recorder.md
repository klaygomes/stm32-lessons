# Coverage: chapter 52

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 785 | Chapter 52 "Recorder experiment": building on the music player, record WAV | kept | The introduction |
| 785 | What the program does: check the SD card, VS1053 RAM and sine tests, record and play; show file name, time and AGC | kept | The recorder, in the serial window; the tests of the chip are in the chapter before |
| 785 | Keys: KEY_UP and KEY1 AGC, KEY2 save, KEY0 pause or start, touch key plays the latest recording; DS0 program status, DS1 recording status | kept | The recorder; KEY2 plays instead of the touch key |
| 785 | Chapter map 52.1 to 52.4: WAV, hardware, software, result | dropped | Our page has its own contents list |
| 786 | WAV (WAVE): Microsoft's waveform format for Windows, extension .wav, follows RIFF, widely supported | kept | The introduction and First the header, then the sound |
| 786 | Supports compression such as MSADPCM and CCITT A-law, several bit depths, rates and channels; at 44.1 kHz 16-bit it matches CD quality | kept | Numbers, 8000 times per second, and the diagram |
| 786 | The VS1053 records WAV as PCM (raw samples, no compression) or IMA ADPCM (4:1 compression) | kept | Numbers, 8000 times per second and the sleepy cauliflower |
| 786 | This chapter records PCM: 16-bit, 8 kHz, mono | kept | Numbers, 8000 times per second |
| 786 | A WAVE file is chunks: RIFF WAVE, format, optional fact, data | kept | First the header, then the sound; the fact part is named at the end |
| 786 | Figure: each chunk is a 4-byte ASCII identifier, a 4-byte size, then data | kept | First the header, then the sound, in the diagram |
| 786 | The size excludes the 8 bytes of identifier and size, so the real chunk is size plus 8 | kept | First the header, then the sound, in the diagram |
| 786-787 | RIFF chunk and code: "RIFF" (0x46464952), size = file size - 8, format "WAVE" (0x45564157) | kept | First the header, then the sound, in the diagram |
| 787 | Format chunk identifier "fmt " (note the space); usually 16 bytes, some programs write 18 with 2 extra bytes | kept | First the header, then the sound, in the diagram and the struct |
| 787 | Code: ChunkFMT: id 0x20746D66, size, audio format, channels, sample rate (0x1F40 = 8000), byte rate, block align, bits per sample (4 for ADPCM) | kept | First the header, then the sound, in the diagram and the struct |
| 787 | Fact chunk: optional, identifier "fact", usually follows the format chunk in non-PCM files | dropped | Only for squeezed files; named at the end |
| 787 | Code: ChunkFACT: id 0x74636166, size 4, size of the data once converted to PCM; not used here | dropped | Only for squeezed files; named at the end |
| 787 | Data chunk: identifier "data", size, then the samples; the bit layout depends on channels and depth | kept | First the header, then the sound |
| 788 | Figure: sample layout for 8 and 16 bit, mono and stereo (left then right, low byte then high) | kept | First the header, then the sound, the diagram has one or two channels |
| 788 | Here 16-bit mono: 2 bytes per sample, low byte first | kept | Fetching the numbers |
| 788 | Code: ChunkDATA: id 0x61746164 and size (comment says file size - 60) | kept | First the header, then the sound (see errata.md) |
| 788 | Figure: registers for PCM recording: MODE bits 2, 12, 14; AICTRL0 rate 8000 to 48000 Hz; AICTRL1 gain (1024 = 1x, 0 = automatic) | kept | "Listen!" |
| 788 | Figure (cont.): AICTRL2 maximum automatic gain (65535 = 64x); AICTRL3 bits 1:0 channel (joint, dual, left, right), bit 2 ADPCM or linear PCM, rest zero | kept | "Listen!" |
| 788 | AICTRL0 = 8000 for 8 kHz | kept | "Listen!" |
| 788 | AICTRL1 sets the gain; about 4 (4 x 1024) is suggested | kept | "Listen!"; ours is adjustable as well |
| 788 | AICTRL2 = 0 means maximum 64x; AICTRL3 = 6 for microphone, linear PCM, mono | kept | "Listen!"; ours is adjustable as well |
| 788-789 | Warning: the VS1053 has a PCM recording bug; without VLSI's patch it outputs no PCM data | kept | A chip with a small mistake, and we tried it without |
| 789 | While recording, HDAT0 and HDAT1 change role: a 1024-word buffer; HDAT1 says how many words can be read from HDAT0 | kept | Fetching the numbers |
| 789 | Data not read in time overflows and returns an empty state; if HDAT1 is 896 or more, better let it overflow to avoid aliasing | kept | Fetching the numbers, with the limit from the datasheet |
| 789 | Read loop: when HDAT1 is non-zero, read that many words from HDAT0, repeat | kept | Fetching the numbers |
| 789 | Step 1: set the PCM parameters (linear, 8 kHz, 16-bit, mono, microphone, AGC); they define the file | kept | "Listen!" |
| 789 | Step 2: activate PCM mode and load the patch | kept | "Listen!" and A chip with a small mistake |
| 789 | Step 3: create the WAV file and write the header first | kept | First the header, then the sound and The recorder |
| 789 | Step 4: keep reading HDAT0 into the file, counting the size | kept | The recorder |
| 789-790 | Step 5: compute the sizes, rewrite the header, close the file | kept | The recorder, stop |
| 790 | A file is only really recorded in the file system after f_close | kept | The recorder, stop |
| 790 | Hardware used: DS0, DS1, KEY_UP, KEY2, KEY1, KEY0, touch key, serial port 1, TFTLCD, SD card, external flash, VS1053; role of each | kept | The recorder |
| 790 | Note: you need a TF card and headphones in the PHONE socket | kept | The recorder, and the note at the start |
| 791 | Restated goals; project 44 adds recorder.c and its header; only key functions shown | dropped | We show every new file |
| 791 | Code: recoder_enter_rec_mode comments: agc scale; IMA ADPCM rate formula CLKI/256/d (example 16 kHz); for linear PCM write the rate itself | dropped | For the squeezed kind, which we do not use |
| 791 | Code: recoder_enter_rec_mode: BASS 0, AICTRL0 8000, AICTRL1 agc, AICTRL2 0, AICTRL3 6 (left channel, mic mono) | kept | "Listen!" |
| 791 | Code: CLOCKF 0x2000 (2x, no add, 12.288 MHz), MODE 0x5804 (commented "mic, recording on"), wait 5 ms (at least 1.35), load wav_plugin (40 words) | kept | "Listen!", with the microphone (see errata.md) |
| 791 | Explanation: 8 kHz 16-bit mono linear PCM with AGC from the parameter; the patch fixes the recording bug | kept | A chip with a small mistake |
| 792 | Code: recoder_wav_init: RIFF and fmt fields, size 16, PCM format 1, 1 channel, 8000 Hz, byte rate 16000, align 2, 16 bits, data id; both sizes 0 for now | kept | First the header, then the sound |
| 792 | Code: __WaveHeader is the packed RIFF, fmt and data chunks, with no fact chunk for linear PCM | kept | First the header, then the sound |
| 792 | Code: recoder_play: files go in the SD RECORDER folder | kept | The recorder, our arrays have a fixed size |
| 793 | Code: recoder_play variables: state byte (bit 7 recording, bit 0 paused), elapsed seconds, default AGC 4 | kept | The recorder, our arrays have a fixed size |
| 793 | Code: open 0:/RECORDER, creating it if missing; allocate FIL, header, 512-byte buffer and 30-byte path name | kept | The recorder, our arrays have a fixed size |
| 793 | Code: enter record mode, wait until HDAT1 is below 256, show time and AGC | kept | The recorder; old sound is thrown away all the time |
| 793-794 | Code: KEY2 stops and saves: RIFF size = sectors x 512 + 36, data size = sectors x 512, seek to 0, rewrite header, close, reset counters and screen | kept | The recorder, stop |
| 794 | Code: KEY0: resume, pause, or start: new file name, show it, init the header, create the file, write the header; 0xFE if creation fails | kept | The recorder, start |
| 794 | Code: DS1 (LED2) shows the paused state | kept | The recorder |
| 794-795 | Code: KEY_UP and KEY1 change AGC, limited to 0 to 15 (0 automatic), write AICTRL1 live | kept | The recorder, the gain |
| 795 | Code: while recording, if 256 <= HDAT1 < 896 read 256 words, low byte first, and write 512 bytes; count sectors (about 32 ms each); print errors | kept | Seven seconds, and only two arrived; now done by an interrupt |
| 795-796 | Code: otherwise the touch key plays the last file (rec_play_wav), then re-enters record mode | kept | The recorder, with KEY2 |
| 796 | Code: blink LED1 as a heartbeat; time = sectors x 4 / 125 seconds; free memory on exit | kept | The recorder, DS0 is on while it records |
| 796-798 | Code: main: setup including Touch_Key_Init(6) and VS_Init, mounts, wait for fonts, print key help | kept | The recorder |
| 797-798 | Code: main loop: RAM test over serial, sine test, then recoder_play | kept | The two tests are in the chapter before |
| 798 | Explanation of main: check the fonts, two tests, then record and play | kept | The two tests are in the chapter before |
| 798 | Result (highlighted): an SD card must be inserted; figure: screen with key help, REC00056.wav, TIME 00:10, AGC 04 | kept | The recorder |
| 798 | KEY0 starts, showing name and length; KEY0 again pauses or resumes, DS1 shows paused | kept | The recorder |
| 798 | Tip: higher AGC is more sensitive, but too high may distort | kept | The recorder |
| 798 | KEY2 stops and saves; the touch key then plays the latest recording | kept | The recorder, with KEY2 |
| 798-799 | Figure: the file's properties on a PC (REC00056.wav, 00:00:43, 128 kbps, 680 KB, in RECORDER) | kept | The introduction, and the diagram opens your own file |
| 799 | PC players play the file directly; quality tested as quite good | kept | The introduction, and the diagram opens your own file |
| 799 | Homework heading is present but no task is given | dropped | Nothing to keep; we wrote our own tasks |
