#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	ResetEntryInt
ResetEntryInt:
	KERNEL_JUMP(0xb0, 24)
