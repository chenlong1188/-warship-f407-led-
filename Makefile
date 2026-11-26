CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy

CFLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
          -Os -std=gnu90 -Wall -ffunction-sections -fdata-sections -IInc
LDFLAGS := -nostartfiles --specs=nosys.specs -T GCC/stm32f407zg.ld -Wl,--gc-sections

SRCS := $(wildcard Src/*.c)
OBJS := $(SRCS:%.c=build/%.o)

all: build/led_blink.hex

build/led_blink.hex: build/led_blink.elf
	$(OBJCOPY) -O ihex $< $@

build/led_blink.elf: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

.PHONY: all clean
