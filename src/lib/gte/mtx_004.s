	opt	c+,at-,m-
#include <gtereg.h>
	include	"psyq/gte_word.inc"

	xdef	ApplyMatrixLV

	section	.text

; ApplyMatrixLV(m, v, r): r = m * v for a 32-bit vector. Each component is split
; into its high part (v >> 15) and its low 15 bits; MVMVA multiplies the high
; parts unshifted and the low parts shifted by 12, and the high products, scaled
; by 2^15 / 2^12 = 8, are added back in. Negatives are split by magnitude.
ApplyMatrixLV:
	lw	t0,0(a0)
	lw	t1,4(a0)
	lw	t2,8(a0)
	lw	t3,12(a0)
	lw	t4,16(a0)
	ctc2	t0,C2_R11R12
	ctc2	t1,C2_R13R21
	ctc2	t2,C2_R22R23
	ctc2	t3,C2_R31R32
	ctc2	t4,C2_R33
	lw	t0,0(a1)
	lw	t1,4(a1)
	lw	t2,8(a1)
	bgez	t0,.Llow_x
	nop
	subu	t0,zero,t0
	sra	t3,t0,15
	subu	t3,zero,t3
	andi	t0,t0,$7fff
	beq	zero,zero,.Lsplit_y
	subu	t0,zero,t0
.Llow_x:
	sra	t3,t0,15
	andi	t0,t0,$7fff
.Lsplit_y:
	bgez	t1,.Llow_y
	nop
	subu	t1,zero,t1
	sra	t4,t1,15
	subu	t4,zero,t4
	andi	t1,t1,$7fff
	beq	zero,zero,.Lsplit_z
	subu	t1,zero,t1
.Llow_y:
	sra	t4,t1,15
	andi	t1,t1,$7fff
.Lsplit_z:
	bgez	t2,.Llow_z
	nop
	subu	t2,zero,t2
	sra	t5,t2,15
	subu	t5,zero,t5
	andi	t2,t2,$7fff
	beq	zero,zero,.Lmultiply
	subu	t2,zero,t2
.Llow_z:
	sra	t5,t2,15
	andi	t2,t2,$7fff
.Lmultiply:
	mtc2	t3,C2_IR1
	mtc2	t4,C2_IR2
	mtc2	t5,C2_IR3
	nop
	wMVMVA	0,0,3,3,0
	mfc2	t3,C2_MAC1
	mfc2	t4,C2_MAC2
	mfc2	t5,C2_MAC3
	mtc2	t0,C2_IR1
	mtc2	t1,C2_IR2
	mtc2	t2,C2_IR3
	nop
	wMVMVA	1,0,3,3,0
	bgez	t3,.Lhigh_x
	nop
	subu	t3,zero,t3
	sll	t3,t3,3
	beq	zero,zero,.Lscale_y
	subu	t3,zero,t3
.Lhigh_x:
	sll	t3,t3,3
.Lscale_y:
	bgez	t4,.Lhigh_y
	nop
	subu	t4,zero,t4
	sll	t4,t4,3
	beq	zero,zero,.Lscale_z
	subu	t4,zero,t4
.Lhigh_y:
	sll	t4,t4,3
.Lscale_z:
	bgez	t5,.Lhigh_z
	nop
	subu	t5,zero,t5
	sll	t5,t5,3
	beq	zero,zero,.Lsum
	subu	t5,zero,t5
.Lhigh_z:
	sll	t5,t5,3
.Lsum:
	mfc2	t0,C2_MAC1
	mfc2	t1,C2_MAC2
	mfc2	t2,C2_MAC3
	addu	t0,t0,t3
	addu	t1,t1,t4
	addu	t2,t2,t5
	sw	t0,0(a2)
	sw	t1,4(a2)
	sw	t2,8(a2)
	jr	ra
	addu	v0,a2,zero
