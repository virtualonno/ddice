#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	ChangeClearPAD
ChangeClearPAD:
	KERNEL_JUMP(0xb0, 91)
