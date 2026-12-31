#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	write
write:
	KERNEL_JUMP(0xb0, 53)
