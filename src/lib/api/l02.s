#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	SysEnqIntRP
SysEnqIntRP:
	KERNEL_JUMP(0xc0, 2)
