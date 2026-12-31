#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	DisableEvent
DisableEvent:
	KERNEL_JUMP(0xb0, 13)
