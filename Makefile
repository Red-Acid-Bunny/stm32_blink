CROSS = arm-none-eabi-
CC    = $(CROSS)gcc
OBJCOPY = $(CROSS)objcopy
OBJDUMP = $(CROSS)objdump

TARGET  = build/main
CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -g3 -O0 -Wall -Wextra -ffunction-sections -fdata-sections
LDFLAGS = -T linker.ld -nostdlib -Wl,--gc-sections -specs=nosys.specs

all: $(TARGET).bin $(TARGET).hex $(TARGET).lst

$(TARGET).elf: src/main.c src/startup.s linker.ld | build
	$(CC) $(CFLAGS) src/main.c src/startup.s $(LDFLAGS) -o $@

build:
	mkdir -p build

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(TARGET).lst: $(TARGET).elf
	$(OBJDUMP) -d -S $< > $@

flash: $(TARGET).bin
	openocd -f openocd.cfg -c "program build/main.bin 0x08000000 verify reset exit"

#debug: $(TARGET).elf
#	openocd -f board/st_nucleo_f4.cfg

clean:
	rm -rf build/

.PHONY: all flash debug clean
