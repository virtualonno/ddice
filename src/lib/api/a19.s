#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	StartPAD2
StartPAD2:
	KERNEL_JUMP(0xb0, 19)
