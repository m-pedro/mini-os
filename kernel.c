#include <stdint.h>

/* QEMU virt machine NS16550A UART base address */
#define UART0_BASE 0x10000000UL

static inline void uart_putc(char c) {
    volatile uint8_t *uart = (volatile uint8_t *)UART0_BASE;
    *uart = (uint8_t)c;
}

static void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r');
        }
        uart_putc(*s++);
    }
}

void kernel_main(void) {
    uart_puts("==============================\n");
    uart_puts("  Welcome to mini-os (RISC-V) \n");
    uart_puts("==============================\n");
    uart_puts("Kernel booted at 0x80000000.\n");
    uart_puts("Press Ctrl-A then X to exit QEMU.\n");

    while (1) {
        __asm__ volatile("wfi");
    }
}
