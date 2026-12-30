LIBRARY = ../library/Libraries
DEVICE  = $(LIBRARY)/CMSIS/CM3/DeviceSupport/ST/STM32F10x
DRIVER  = $(LIBRARY)/STM32F10x_StdPeriph_Driver

SOURCES  = main.c startup.c led.c delay.c usart.c printf.c timer.c ethernet.c network.c web.c chat.c adc.c temperature.c
SOURCES += $(DEVICE)/system_stm32f10x.c
SOURCES += $(DRIVER)/src/misc.c
SOURCES += $(DRIVER)/src/stm32f10x_rcc.c
SOURCES += $(DRIVER)/src/stm32f10x_gpio.c
SOURCES += $(DRIVER)/src/stm32f10x_usart.c
SOURCES += $(DRIVER)/src/stm32f10x_adc.c
SOURCES += $(DRIVER)/src/stm32f10x_tim.c
SOURCES += $(DRIVER)/src/stm32f10x_fsmc.c
SOURCES += $(wildcard lwip/core/*.c lwip/core/ipv4/*.c lwip/netif/*.c)

DEFINES  = -DSTM32F10X_HD -DUSE_STDPERIPH_DRIVER
FOLDERS  = -I. -Ilwip/include -I$(LIBRARY)/CMSIS/CM3/CoreSupport -I$(DEVICE) -I$(DRIVER)/inc

CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m3 -mthumb -Og -g -Wall -Wextra -ffreestanding -fno-tree-loop-distribute-patterns
LDFLAGS = -nostartfiles --specs=nano.specs -u _printf_float -T linker.ld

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

main.elf: $(SOURCES) $(wildcard *.h) linker.ld
	$(CC) $(CFLAGS) $(DEFINES) $(FOLDERS) $(LDFLAGS) $(SOURCES) -lgcc -o main.elf
	arm-none-eabi-size main.elf

flash-usb: main.bin
	stm32flash -b 115200 -i "-rts&-dtr,,rts,dtr,-dtr,,:-rts,dtr,-dtr" -w main.bin -v $(PORT)

flash: main.elf
	openocd -f interface/cmsis-dap.cfg -c "transport select swd" -f target/stm32f1x.cfg -c "program main.elf verify reset exit"

clean:
	$(REMOVE) main.elf main.bin

.PHONY: flash-usb flash clean
