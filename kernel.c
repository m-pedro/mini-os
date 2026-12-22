#include <stdarg.h>
#include <stdint.h>

/* QEMU virt machine NS16550A UART registers */
#define UART0_BASE  0x10000000UL
#define UART_RBR    0  /* Receive Buffer Register (read) */
#define UART_THR    0  /* Transmit Holding Register (write) */
#define UART_LSR    5  /* Line Status Register */
#define LSR_DR      (1 << 0)  /* Data Ready */
#define LSR_THRE    (1 << 5)  /* Transmit Holding Register Empty */

/* QEMU virt SiFive test finisher (writing 0x5555 powers off QEMU) */
#define SIFIVE_TEST_BASE 0x100000UL
#define FINISHER_PASS    0x5555

static inline volatile uint8_t *uart_reg(uint64_t offset) {
    return (volatile uint8_t *)(UART0_BASE + offset);
}

static void uart_putc(char c) {
    while ((*uart_reg(UART_LSR) & LSR_THRE) == 0) {
        /* wait for TX FIFO */
    }
    *uart_reg(UART_THR) = (uint8_t)c;
}

static char uart_getc(void) {
    while ((*uart_reg(UART_LSR) & LSR_DR) == 0) {
        /* wait for incoming byte */
    }
    return (char)(*uart_reg(UART_RBR));
}

static void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r');
        }
        uart_putc(*s++);
    }
}

/* ---------- Minimal kprintf ---------- */

static void print_uint(uint64_t val, unsigned int base) {
    static const char digits[] = "0123456789abcdef";
    char buf[24];
    int i = 0;

    if (val == 0) {
        uart_putc('0');
        return;
    }
    while (val > 0) {
        buf[i++] = digits[val % base];
        val /= base;
    }
    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

static void kprintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            if (*p == '\n') {
                uart_putc('\r');
            }
            uart_putc(*p);
            continue;
        }
        p++;
        switch (*p) {
            case 's': {
                const char *s = va_arg(args, const char *);
                uart_puts(s ? s : "(null)");
                break;
            }
            case 'c':
                uart_putc((char)va_arg(args, int));
                break;
            case 'd': {
                int64_t v = va_arg(args, int);
                if (v < 0) {
                    uart_putc('-');
                    print_uint((uint64_t)(-v), 10);
                } else {
                    print_uint((uint64_t)v, 10);
                }
                break;
            }
            case 'u':
                print_uint((uint64_t)va_arg(args, unsigned int), 10);
                break;
            case 'x':
                print_uint((uint64_t)va_arg(args, unsigned int), 16);
                break;
            case 'p':
                uart_puts("0x");
                print_uint((uint64_t)va_arg(args, void *), 16);
                break;
            case '%':
                uart_putc('%');
                break;
            default:
                uart_putc('%');
                uart_putc(*p);
                break;
        }
    }

    va_end(args);
}

/* ---------- String helpers ---------- */

static int str_eq(const char *a, const char *b) {
    while (*a && *b) {
        if (*a++ != *b++) return 0;
    }
    return *a == *b;
}

static int str_starts_with(const char *s, const char *prefix) {
    while (*prefix) {
        if (*s++ != *prefix++) return 0;
    }
    return 1;
}

/* ---------- Interactive Shell ---------- */

#define LINE_BUF_SIZE 128

static void read_line(char *buf, int max_len) {
    int len = 0;
    while (1) {
        char c = uart_getc();
        if (c == '\r' || c == '\n') {
            uart_puts("\n");
            buf[len] = '\0';
            return;
        } else if (c == '\b' || c == 0x7f) {
            if (len > 0) {
                len--;
                uart_puts("\b \b");
            }
        } else if (c >= 0x20 && c < 0x7f && len < max_len - 1) {
            buf[len++] = c;
            uart_putc(c);
        }
    }
}

static void poweroff(void) {
    kprintf("Halting mini-os...\n");
    volatile uint32_t *finisher = (volatile uint32_t *)SIFIVE_TEST_BASE;
    *finisher = FINISHER_PASS;
    while (1) {
        __asm__ volatile("wfi");
    }
}

static void run_shell(void) {
    char line[LINE_BUF_SIZE];

    while (1) {
        kprintf("mini-os> ");
        read_line(line, LINE_BUF_SIZE);

        if (line[0] == '\0') {
            continue;
        } else if (str_eq(line, "help")) {
            kprintf("Available commands:\n");
            kprintf("  help        - show this message\n");
            kprintf("  echo <text> - print text back\n");
            kprintf("  clear       - clear the terminal\n");
            kprintf("  halt        - shut down QEMU\n");
        } else if (str_eq(line, "clear")) {
            kprintf("\x1b[2J\x1b[H");
        } else if (str_eq(line, "echo")) {
            kprintf("\n");
        } else if (str_starts_with(line, "echo ")) {
            kprintf("%s\n", line + 5);
        } else if (str_eq(line, "halt")) {
            poweroff();
        } else {
            kprintf("Unknown command: %s (type 'help')\n", line);
        }
    }
}

void kernel_main(void) {
    kprintf("==============================\n");
    kprintf("  Welcome to mini-os (RISC-V) \n");
    kprintf("==============================\n");
    kprintf("Kernel loaded at %p\n", (void *)kernel_main);
    kprintf("Type 'help' for commands.\n\n");

    run_shell();
}
