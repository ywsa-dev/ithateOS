OUTPUT_FORMAT("binary")
ENTRY(start)

SECTIONS
{
    . = 0x8000;

    .text : {
        entry.o(.text)
        *(.text*)
    }

    .rodata : {
        *(.rodata*)
    }

    .data : {
        *(.data*)
    }

    .bss : {
        *(COMMON)
        *(.bss*)
    }
}
