# mini-os operating system

A minimal, from-scratch 64-bit **RISC-V** (`rv64gc`) operating system kernel written in C and assembly, booted directly on QEMU's `virt` machine with zero external libraries or BIOS/bootloader dependencies.

## Features

- **Bare-metal RISC-V entry (`start.S`)**: Initializes a 64 KB kernel stack and hands control to C (`kernel_main`).
- **Custom linker script (`linker.ld`)**: Places the kernel at `0x80000000` (QEMU `virt` RAM base) with explicit `.text.boot`, `.text`, `.rodata`, `.data`, `.bss`, and stack layout.
- **Polling UART driver (`kernel.c`)**: Bidirectional serial I/O (`uart_putc` / `uart_getc`) over memory-mapped I/O at `0x10000000` using the Line Status Register (`LSR`).
- **Minimal `kprintf`**: Supports `%s`, `%c`, `%d`, `%u`, `%x`, `%p`, and `%%` without libc.
- **Interactive kernel shell (`mini-os> `)**: Line editing with backspace and built-in commands (`help`, `echo`, `clear`, `halt`).
- **Clean QEMU poweroff**: `halt` writes `0x5555` to the QEMU `virt` SiFive test finisher (`0x100000`).

## Project Structure

```text
mini-os/
├── Makefile        # Cross-compiles with Clang + lld and boots in QEMU
├── linker.ld       # Memory layout (0x80000000 base, 64 KB stack)
├── start.S         # Assembly entry point (_start)
├── kernel.c        # UART driver, kprintf, interactive shell, and kernel_main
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

Type `halt` at the `mini-os> ` prompt to shut down QEMU cleanly (or press **`Ctrl-A`**, release, then **`X`**).

To remove build artifacts (`*.o`, `kernel.elf`):

```bash
make clean
```

## Shell Commands (to enter shell type `make run`)

| Command | Description |
| :--- | :--- |
| `help` | List available shell commands |
| `echo <text>` | Print text back to the console |
| `clear` | Clear the terminal screen |
| `halt` | Power off QEMU cleanly |

## How It Boots

1. QEMU (`-machine virt -bios none`) loads `kernel.elf` into RAM at `0x80000000` and jumps to `_start`.
2. `_start` in `start.S` loads `_stack_top` into the stack pointer (`sp`) and calls `kernel_main`.
3. `kernel_main` in `kernel.c` prints the boot banner via `kprintf` and enters the interactive `run_shell()` loop.
