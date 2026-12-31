#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	CloseEvent
CloseEvent:
	KERNEL_JUMP(0xb0, 9)
