#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	read
read:
	KERNEL_JUMP(0xb0, 52)
