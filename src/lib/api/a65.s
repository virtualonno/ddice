#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	format
format:
	KERNEL_JUMP(0xb0, 65)
