# Hello, LED

Blinks **DS0** using only registers. Based on chapter 8 (PDF pages 77-92), with register addresses from chapter 6 (pages 59-66) and boot modes from chapter 4 (pages 43-45).

## The circuit

```mermaid
flowchart LR
  V[3.3 V] --> R[R12, 1K] --> L[DS0] --> P[PB5]
```

The LED sits between 3.3 V and PB5. **PB5 low turns it on**, PB5 high turns it off (schematic, page 85).

## The program

```mermaid
flowchart TD
  A[Turn on the GPIOB clock] --> B[Make PB5 an output]
  B --> C[PB5 low: LED on] --> D[Wait]
  D --> E[PB5 high: LED off] --> F[Wait] --> C
```

| File | Job |
|---|---|
| `main.c` | The program |
| `registers.h` | Names for the hardware addresses we use |
| `startup.c` | Runs first, prepares memory, calls `main` |
| `linker.ld` | Says where flash and RAM are |
| `Makefile` | Builds and flashes |

`volatile` appears in two places. It tells the compiler that a register access or a waiting loop must not be optimized away.

## Run it

```bash
make              # build
make flash-usb    # write through the USB2 port
make flash        # or write through a CMSIS-DAP debugger
```

## If nothing blinks after a reset

The chip chooses where to start from the BOOT0 pin.

```mermaid
flowchart TD
  A[Reset] --> B{BOOT0}
  B -->|low| C[Flash: your program]
  B -->|high, BOOT1 low| D[ST bootloader: no blinking]
```

1. Connect the **USB2** port and switch the board on.
2. Check that the BT0 and BT1 jumpers are both on the GND side.
3. Press reset.

USB2 matters when the board gets its power only from a debugger. The CH340 chip's RTS line also controls BOOT0 through transistor TP1 (page 43), and the CH340 has no power of its own then. On our Z500, a reset landed in the bootloader. With USB2 connected, the program started normally. The 5 V socket feeds the CH340 too (page 42), so it should also work with that alone, but we have not tested it.

## How USB flashing works

| CH340 line | Released | Active |
|---|---|---|
| RTS | BOOT0 low: start from flash | BOOT0 high: start the bootloader |
| DTR | Chip runs | Chip is held in reset |

`make flash-usb` releases both lines, activates RTS, pulses DTR to reset into the bootloader, and writes the program. It then releases RTS and pulses DTR again to start it. The first release matters on macOS, which activates both lines when the port opens.
