#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	firstfile
firstfile:
	KERNEL_JUMP(0xb0, 66)
