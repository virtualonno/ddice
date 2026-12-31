#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.word	0x19007350, 0x00415bb3	/* "Ps", a byte that differs by library, then five more; nothing reads them */
	.globl	_96_remove
_96_remove:
	KERNEL_JUMP(0xa0, 114)
	nop
	nop
