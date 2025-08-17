CC      = avr-gcc
CFLAGS += \
	-DF_CPU=16000000ULL \
	-O0 \
	-Wall \
	-Wextra \
	-Wpedantic \
	-g \
	-mmcu=atmega328p \
	-std=gnu17 \

.PHONY: all
all: main.elf

.PHONY: clean
clean:
	@rm -rvf *.d *.elf *.o

main.elf: main.c mpu6050.c TWI_Master_328p.c
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -MM -MF $*.d $<
	$(CC) $(CFLAGS) -c $<

-include $(wildcard *.d)
