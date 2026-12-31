#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	InitHeap
InitHeap:
	KERNEL_JUMP(0xa0, 57)
