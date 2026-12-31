#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	_card_info
_card_info:
	KERNEL_JUMP(0xa0, 171)
