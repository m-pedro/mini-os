LLVM_BIN := $(shell brew --prefix llvm)/bin
CC       := $(LLVM_BIN)/clang
LD       := $(LLVM_BIN)/ld.lld

CFLAGS   := --target=riscv64 -march=rv64gc -mabi=lp64d \
            -ffreestanding -nostdlib -mcmodel=medany \
            -O2 -Wall -Wextra

.PHONY: all run clean

all: kernel.elf

start.o: start.S
	$(CC)$(CFLAGS) -c $< -o$@

kernel.o: kernel.c
	$(CC)$(CFLAGS) -c $< -o$@

kernel.elf: start.o kernel.o linker.ld
	$(LD) -T linker.ld -o$@ start.o kernel.o

run: kernel.elf
	qemu-system-riscv64 -machine virt -bios none -nographic -kernel kernel.elf

clean:
	rm -f *.o kernel.elf
