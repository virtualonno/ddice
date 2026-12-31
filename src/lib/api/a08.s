#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	OpenEvent
OpenEvent:
	KERNEL_JUMP(0xb0, 8)
