CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m3 -mthumb -Og -g -Wall -Wextra -ffreestanding -fno-tree-loop-distribute-patterns
LDFLAGS = -nostdlib -T linker.ld

ifeq ($(OS),Windows_NT)
SHELL   = cmd.exe
PORT   ?= COM3
REMOVE  = del /Q
else
PORT   ?= $(firstword $(wildcard /dev/cu.*usbserial* /dev/ttyUSB*))
REMOVE  = rm -f
endif

main.bin: main.elf
	arm-none-eabi-objcopy -O binary main.elf main.bin

main.elf: main.c startup.c registers.h linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c startup.c -lgcc -o main.elf
	arm-none-eabi-size main.elf

flash-usb: main.bin
	stm32flash -b 115200 -i "-rts&-dtr,,rts,dtr,-dtr,,:-rts,dtr,-dtr" -w main.bin -v $(PORT)

flash: main.elf
	openocd -f interface/cmsis-dap.cfg -c "transport select swd" -f target/stm32f1x.cfg -c "program main.elf verify reset exit"

clean:
	$(REMOVE) main.elf main.bin

.PHONY: flash-usb flash clean
