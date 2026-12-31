#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	ExitCriticalSection
ExitCriticalSection:
	SYSCALL(2)
