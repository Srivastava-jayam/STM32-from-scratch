# Jayam Srivastava

DEMOS = gpio clock timer uart i2c spi dma
DEMO ?= gpio

CC = arm-none-eabi-gcc
SIZE = arm-none-eabi-size
GDB = arm-none-eabi-gdb
OPENOCD = openocd -f board/st_nucleo_f4.cfg

CPU = -mcpu=cortex-m4 -mthumb
CFLAGS = $(CPU) -std=gnu11 -O2 -g -Wall -Wextra -MMD \
	-ffunction-sections -fdata-sections -Icore $(DEMOS:%=-I%)
LDFLAGS = $(CPU) -nostartfiles --specs=nano.specs -T core/f446.ld -Wl,--gc-sections

SRC = core/startup.c $(filter-out %/demo.c,$(wildcard $(DEMOS:%=%/*.c)))
OBJ = $(SRC:%.c=build/%.o)

all: $(DEMOS:%=build/%.elf)

build/%.elf: build/%/demo.o $(OBJ) core/f446.ld
	$(CC) $(LDFLAGS) $< $(OBJ) -o $@
	$(SIZE) $@

build/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

flash: build/$(DEMO).elf
	$(OPENOCD) -c "program $< verify reset exit"

openocd:
	$(OPENOCD)

gdb: build/$(DEMO).elf
	$(GDB) $< -ex "target extended-remote :3333" -ex "monitor reset halt" -ex load

clean:
	rm -rf build

.PHONY: all flash openocd gdb clean
.SECONDARY:

-include $(wildcard build/*/*.d)
