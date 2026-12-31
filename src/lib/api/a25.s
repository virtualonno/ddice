#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	HookEntryInt
HookEntryInt:
	KERNEL_JUMP(0xb0, 25)
