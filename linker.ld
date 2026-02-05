/* linker.ld - for QEMU RISC-V virt */
OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
  rom (rxa!w) : ORIGIN = 0x80000000,   LENGTH = 8M
  ram (wxa!r) : ORIGIN = 0x80800000,   LENGTH = 48M
}

REGION_ALIAS("ROM", rom)
REGION_ALIAS("RAM", ram)

__STACK_SIZE = 2K;
__HEAP_SIZE  = 2K;

SECTIONS
{
    . = ORIGIN(ROM);
    .text.boot : { *(.text.boot) }
    .text : ALIGN(8) {
        *(.text._start)
        *(.text .text.*)
        . = ALIGN(8);
    } >ROM

    .rodata : ALIGN(8) {
        *(.rodata .rodata.*)
        . = ALIGN(8);
    } >ROM

    /* --- Data section --- */
    .data : ALIGN(8) {
        *(.sdata .sdata.*)
        *(.data .data.*)
        . = ALIGN(8);
    } >RAM

    /* --- BSS (uninitialized data) --- */
    .bss (NOLOAD) : ALIGN(8) {
        __bss_start = .;
        *(.sbss .sbss.*)
        *(.bss .bss.*)
        . = ALIGN(8);
        _end = .;
    } >RAM

    .heap (NOLOAD)   : ALIGN(16) {
      /* --- 堆空间（2KB）--- */
      . = ALIGN(16);
      PROVIDE(__heap_start = .);
      . += __HEAP_SIZE;
      PROVIDE(__heap_end = .);
    } >RAM
    
    .stack : ALIGN(16) {
      __stack_end   = ORIGIN(RAM) + LENGTH(RAM);      /* RAM 顶部 */
      __stack_start = __stack_end - __STACK_SIZE;     /* 栈底 */
      PROVIDE(_stack_top = __stack_end);
    }

    /DISCARD/ : {
        *(.eh_frame)
        *(.note*)
        *(.comment)
        *(.debug*)
    }
}