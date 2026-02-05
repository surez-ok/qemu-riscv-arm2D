.section ".text.boot"

.globl _start
_start:
	la sp, _stack_top

	/* goto C */
	tail kernel_main
