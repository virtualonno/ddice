; LIBAPI SENDPAD
; _send_pad: writes .patch's four words at ChangeClearPAD's B0 entry + $3d8 and + $4e0, and keeps and
; returns its entry + $7a0, which _SendPAD calls.
	opt	c+,at+,m+
#include <psyq/kernel_call.h>

	xref	EnterCriticalSection
	xref	ExitCriticalSection
	xref	FlushCache
	xdef	_send_pad
	xdef	_SendPAD

	section	.text

_SendPAD:
	addiu	sp,sp,-24
	sw	ra,20(sp)
	lw	t1,send_pad
	nop
	jalr	ra,t1
	nop
	lw	ra,20(sp)
	addiu	sp,sp,24
	jr	ra
	nop
_send_pad:
	sw	ra,saved_ra
	jal	EnterCriticalSection
	nop
	addiu	t1,zero,GetB0Table
	addiu	t2,zero,$b0
	jalr	ra,t2
	nop
	la	t2,.patch
	la	t1,.patch_end
	lw	v0,B0TBL_CHANGECLEARPAD(v0)
	nop
	addi	v1,v0,$7a0
	sw	v1,send_pad
.copy:
	lw	v1,0(t2)
	nop
	sw	v1,$3d8(v0)
	sw	v1,$4e0(v0)
	addiu	v0,v0,4
	addiu	t2,t2,4
	bne	t2,t1,.copy
	nop
	jal	FlushCache
	nop
	jal	ExitCriticalSection
	nop
	lw	ra,saved_ra
	lw	v0,send_pad
	jr	ra
	nop
.patch:
	and	v0,v0,s5
	nop
	nop
	nop
.patch_end:
	nop
	nop

bss	group	bss
	section	.bss,bss
saved_ra:
	dsw	1
send_pad:
	dsw	1
unused:			; 8 bytes: nothing reads them
	dsw	2
