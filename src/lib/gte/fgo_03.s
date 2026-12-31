	opt	c+,at-,m-
#include <psyq/kernel_call.h>

; RotMatrixZYX(r, m): the rotation matrix m for the angles r->vx, r->vy, r->vz
; (4096 per turn), read as packed sin/cos pairs from rcossin_tbl. A negative
; angle looks up its magnitude and negates the sine.

	xref	rcossin_tbl
	xdef	RotMatrixZYX

	section	.text

RotMatrixZYX:
	lh	t7,0(a0)
	addu	v0,a1,zero
	bgez	t7,.L044
	andi	t9,t7,$fff
	subu	t7,zero,t7
	bgez	t7,.L01c
	andi	t7,t7,$fff
.L01c:
	sll	t8,t7,2
	lui	t9,HI(rcossin_tbl)
	addu	t9,t9,t8
	lw	t9,LO(rcossin_tbl)(t9)
	nop
	sll	t6,t9,16
	sra	t6,t6,16
	subu	t3,zero,t6
	j	.L064
	sra	t0,t9,16
.L044:
	sll	t8,t9,2
	lui	t9,HI(rcossin_tbl)
	addu	t9,t9,t8
	lw	t9,LO(rcossin_tbl)(t9)
	nop
	sll	t8,t9,16
	sra	t3,t8,16
	sra	t0,t9,16
.L064:
	lh	t7,2(a0)
	nop
	bgez	t7,.L0a8
	andi	t9,t7,$fff
	subu	t7,zero,t7
	bgez	t7,.L080
	andi	t7,t7,$fff
.L080:
	sll	t8,t7,2
	lui	t9,HI(rcossin_tbl)
	addu	t9,t9,t8
	lw	t9,LO(rcossin_tbl)(t9)
	nop
	sll	t6,t9,16
	sra	t6,t6,16
	subu	t4,zero,t6
	j	.L0cc
	sra	t1,t9,16
.L0a8:
	sll	t8,t9,2
	lui	t9,HI(rcossin_tbl)
	addu	t9,t9,t8
	lw	t9,LO(rcossin_tbl)(t9)
	nop
	sll	t6,t9,16
	sra	t4,t6,16
	subu	t6,zero,t4
	sra	t1,t9,16
.L0cc:
	multu	t3,t1
	lh	t7,4(a0)
	sh	t6,12(a1)
	mflo	t8
	sra	t6,t8,12
	nop
	multu	t0,t1
	sh	t6,14(a1)
	bgez	t7,.L134
	andi	t9,t7,$fff
	mflo	t8
	sra	t6,t8,12
	sh	t6,16(a1)
	subu	t7,zero,t7
	bgez	t7,.L10c
	andi	t7,t7,$fff
.L10c:
	sll	t8,t7,2
	lui	t9,HI(rcossin_tbl)
	addu	t9,t9,t8
	lw	t9,LO(rcossin_tbl)(t9)
	nop
	sll	t8,t9,16
	sra	t8,t8,16
	subu	t5,zero,t8
	j	.L160
	sra	t2,t9,16
.L134:
	mflo	t7
	sra	t6,t7,12
	sh	t6,16(a1)
	sll	t8,t9,2
	lui	t9,HI(rcossin_tbl)
	addu	t9,t9,t8
	lw	t9,LO(rcossin_tbl)(t9)
	nop
	sll	t8,t9,16
	sra	t5,t8,16
	sra	t2,t9,16
.L160:
	multu	t1,t2
	nop
	nop
	mflo	t7
	sra	t6,t7,12
	sh	t6,0(a1)
	multu	t5,t1
	nop
	nop
	mflo	t7
	sra	t6,t7,12
	nop
	multu	t3,t4
	sh	t6,6(a1)
	nop
	mflo	t7
	sra	t8,t7,12
	nop
	multu	t8,t2
	nop
	nop
	mflo	t7
	sra	t6,t7,12
	nop
	multu	t5,t0
	nop
	nop
	mflo	t7
	sra	t9,t7,12
	subu	t7,t6,t9
	multu	t0,t2
	sh	t7,2(a1)
	nop
	mflo	t6
	sra	t7,t6,12
	nop
	multu	t8,t5
	nop
	nop
	mflo	t6
	sra	t9,t6,12
	addu	t6,t9,t7
	multu	t4,t0
	sh	t6,8(a1)
	nop
	mflo	t7
	sra	t8,t7,12
	nop
	multu	t8,t2
	nop
	nop
	mflo	t7
	sra	t6,t7,12
	nop
	multu	t3,t5
	nop
	nop
	mflo	t7
	sra	t9,t7,12
	addu	t7,t6,t9
	multu	t3,t2
	sh	t7,4(a1)
	nop
	mflo	t6
	sra	t7,t6,12
	nop
	multu	t8,t5
	nop
	nop
	mflo	t6
	sra	t9,t6,12
	subu	t6,t9,t7
	sh	t6,10(a1)
	jr	ra
	nop
	nop
