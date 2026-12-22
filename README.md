# mini-os

A minimal, from-scratch 64-bit **RISC-V** (`rv64gc`) operating system kernel written in C and assembly, booted directly on QEMU's `virt` machine with zero external libraries or BIOS/bootloader dependencies.

## Features

- **Bare-metal RISC-V entry (`start.S`)**: Initializes a 64 KB kernel stack and hands control to C (`kernel_main`).
- **Custom linker script (`linker.ld`)**: Places the kernel at `0x80000000` (QEMU `virt` RAM base) with explicit `.text.boot`, `.text`, `.rodata`, `.data`, `.bss`, and stack layout.
- **NS16550A UART driver (`kernel.c`)**: Writes characters directly to memory-mapped I/O at `0x10000000` for serial console output.

## Project Structure

```text
mini-os/
├── Makefile        # Cross-compiles with Clang + lld and boots in QEMU
├── linker.ld       # Memory layout (0x80000000 base, 64 KB stack)
├── start.S         # Assembly entry point (_start)
├── kernel.c        # Bare-metal UART driver and kernel_main
└── README.md
```

## Prerequisites (macOS)

Install QEMU, LLVM (Clang), and LLD via Homebrew:

```bash
brew install qemu llvm lld
```

## Build & Run

Build `kernel.elf` and boot it in QEMU:

```bash
make run
```

To exit QEMU, press **`Ctrl-A`**, release, then press **`X`**.

To remove build artifacts (`*.o`, `kernel.elf`):

```bash
make clean
```

## How It Boots

1. QEMU (`-machine virt -bios none`) loads `kernel.elf` into RAM at `0x80000000` and jumps to `_start`.
2. `_start` in `start.S` loads `_stack_top` into the stack pointer (`sp`) and calls `kernel_main`.
3. `kernel_main` in `kernel.c` prints the boot banner over UART0 (`0x10000000`) and parks the CPU in a low-power `wfi` loop.
