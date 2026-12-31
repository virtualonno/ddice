#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	EnableEvent
EnableEvent:
	KERNEL_JUMP(0xb0, 12)
