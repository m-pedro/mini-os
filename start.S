.section .text.boot
.global _start

_start:
    /* Set up the stack pointer */
    la sp, _stack_top

    /* Jump into C */
    call kernel_main

/* If kernel_main ever returns, park the CPU */
halt:
    wfi
    j halt
