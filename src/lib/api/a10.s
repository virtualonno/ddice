#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	WaitEvent
WaitEvent:
	KERNEL_JUMP(0xb0, 10)
