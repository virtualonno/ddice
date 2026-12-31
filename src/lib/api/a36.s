#include <asm.h>
#include <psyq/kernel_call.h>

	.set	noreorder
	.text
	.globl	EnterCriticalSection
EnterCriticalSection:
	SYSCALL(1)
