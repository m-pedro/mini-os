OUTPUT_ARCH(riscv)
ENTRY(_start)

SECTIONS {
    /* QEMU's virt machine loads -bios none kernels at 0x80000000 */
    . = 0x80000000;

    .text : {
        *(.text.boot)
        *(.text .text.*)
    }

    .rodata : {
        *(.rodata .rodata.*)
    }

    .data : {
        *(.data .data.*)
    }

    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    }

    . = ALIGN(16);
    . += 0x10000; /* 64 KB kernel stack */
    _stack_top = .;
}
