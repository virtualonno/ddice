#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	ChangeClearRCnt
ChangeClearRCnt:
	KERNEL_JUMP(0xc0, 10)
