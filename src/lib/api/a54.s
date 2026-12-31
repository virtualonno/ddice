#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	close
close:
	KERNEL_JUMP(0xb0, 54)
