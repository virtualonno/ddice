; LIBGTE MSC05
	opt	c+,at-,m-
#include <gtereg.h>
	include	"INLINE_A.H"

	xdef	gteMIMefunc

	section	.text

gteMIMefunc:
	sll	a2,a2,3
	add	a2,a2,a1
	mtc2	a3,C2_IR0
.loop:
	lw	t0,0(a1)
	lh	t2,4(a1)
	sra	t1,t0,16
	andi	t0,t0,$ffff
	mtc2	t0,C2_IR1
	mtc2	t1,C2_IR2
	mtc2	t2,C2_IR3
	nGPF	1
	lw	v0,0(a0)
	lh	a3,4(a0)
	sra	v1,v0,16
	andi	v0,v0,$ffff
	addi	a1,a1,8
	mfc2	t0,C2_IR1
	mfc2	t1,C2_IR2
	mfc2	t2,C2_IR3
	add	v0,v0,t0
	add	v1,v1,t1
	add	a3,a3,t2
	sh	v0,0(a0)
	sh	v1,2(a0)
	sh	a3,4(a0)
	addi	a0,a0,8
	bne	a1,a2,.loop
	nop
	jr	ra
	nop
