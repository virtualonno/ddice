#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	nextfile
nextfile:
	KERNEL_JUMP(0xb0, 67)
