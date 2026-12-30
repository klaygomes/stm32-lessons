LIBRARY = ../library/Libraries
DEVICE  = $(LIBRARY)/CMSIS/CM3/DeviceSupport/ST/STM32F10x
DRIVER  = $(LIBRARY)/STM32F10x_StdPeriph_Driver

SOURCES  = main.c startup.c led.c delay.c timer.c usart.c
SOURCES += $(DEVICE)/system_stm32f10x.c
SOURCES += $(DRIVER)/src/misc.c
SOURCES += $(DRIVER)/src/stm32f10x_rcc.c
SOURCES += $(DRIVER)/src/stm32f10x_gpio.c
SOURCES += $(DRIVER)/src/stm32f10x_tim.c
SOURCES += $(DRIVER)/src/stm32f10x_usart.c

DEFINES  = -DSTM32F10X_HD -DUSE_STDPERIPH_DRIVER
FOLDERS  = -I. -I$(LIBRARY)/CMSIS/CM3/CoreSupport -I$(DEVICE) -I$(DRIVER)/inc

CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m3 -mthumb -Og -g -Wall -Wextra -ffreestanding -fno-tree-loop-distribute-patterns
LDFLAGS = -nostdlib

ifeq ($(OS),Windows_NT)
SHELL   = cmd.exe
REMOVE  = del /Q
else
REMOVE  = rm -f
endif

all: flash.bin ram.bin

%.bin: %.elf
	arm-none-eabi-objcopy -O binary $< $@

%.elf: %.ld $(SOURCES) $(wildcard *.h)
	$(CC) $(CFLAGS) $(DEFINES) $(FOLDERS) $(LDFLAGS) -T $< $(SOURCES) -lgcc -o $@
	arm-none-eabi-size $@

clean:
	$(REMOVE) flash.elf flash.bin ram.elf ram.bin

.PHONY: all clean
