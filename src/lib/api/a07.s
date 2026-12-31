#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	DeliverEvent
DeliverEvent:
	KERNEL_JUMP(0xb0, 7)
