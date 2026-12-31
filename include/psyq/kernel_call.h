/* Address halves (HI/LO) and PlayStation BIOS A/B/C kernel dispatch macros. */
#ifndef _PSYQ_KERNEL_CALL_H_
#define _PSYQ_KERNEL_CALL_H_

/* An address's halves: HI for a lui, LO the signed low half the next instruction adds to it. */
#define HI(a)	(((a)+32768)>>16)
#define LO(a)	((a)-(HI(a)<<16))

/* PlayStation BIOS vector entry points (A0/B0/C0 jump tables in kseg0). */
#define BIOS_A0_TABLE		0xa0
#define BIOS_B0_TABLE		0xb0
#define BIOS_C0_TABLE		0xc0

/* Calls into the kernel: a dispatcher at 0xa0, 0xb0 or 0xc0 takes the function's number in t1. */
#define KERNEL_JUMP(table, function) addiu t2, zero, table; jr t2; addiu t1, zero, function; nop
#define SYSCALL(number) addiu a0, zero, number; syscall 0; jr ra; nop

/* B0 table queries returning pointers to the BIOS C0 and B0 handler arrays. */
#define GetC0Table	86
#define GetB0Table	87

/* Entries of those tables, as byte offsets. */
#define C0TBL_EXCEPTION		(6*4)
#define B0TBL_CHANGECLEARPAD	(91*4)

/* Syscall numbers invoked through SYSCALL(). */
#define SYS_ENTER_CRITICAL	1
#define SYS_EXIT_CRITICAL	2
#define SYS_SW_INT		3

#endif /* _PSYQ_KERNEL_CALL_H_ */
