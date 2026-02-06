.section ".text.boot"

#define MSTATUS_FS          0x00006000
#define MSTATUS_FS_INITIAL  0x00002000

.globl _start
_start:
	la sp, _stack_top
  /* Enable FPU and Vector Unit if f/d/v exist in march */
#if defined(__riscv_flen) && __riscv_flen > 0
    /* Enable FPU, and set state to initial */
    li t0, MSTATUS_FS
    csrc mstatus, t0
    li t0, MSTATUS_FS_INITIAL
    csrs mstatus, t0
#endif

	/* goto C */
	tail main
