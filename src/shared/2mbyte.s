; SN Systems PsyQ 4.1 2-megabyte startup entry (2MBYTE.OBJ: __main, __SN_ENTRY_POINT, stup2..stup0).
; Clears .sbss through .bss, places the stack at the top of 2 MiB RAM ($80200000),
; initializes the C heap via InitHeap between _bss_end+4 and sp-_stacksize, loads $gp
; for small-data addressing, and transfers control to main() (halting on break 1 if main returns).
	opt	c+

	xdef	__main
	xdef	__SN_ENTRY_POINT
	xdef	stup2
	xdef	stup1
	xdef	stup0

	xref	InitHeap
	xref	_stacksize
	xref	main

	section	.rdata
	section	.text
	section	.data
	section	.sdata
bss	group	bss
	section	.sbss,bss
	section	.bss,bss

	section	.text

; C++ static-constructor hook stub emitted by GCC 2.7.2 at main() entry (no-op in C builds).
; In: none
; Out: none
; Clobbers: none
__main:
	jr	ra
	nop

; Program entry point: zero .sbss through end of .bss, then fall through into stup1.
__SN_ENTRY_POINT:
stup2:
	la	v0,sect(.sbss)
	la	v1,sectend(.bss)
.Lclear_bss:
	sw	zero,0(v0)
	addiu	v0,v0,4
	bltu	v0,v1,.Lclear_bss
	nop

; Set stack/frame pointer to $80200000, load $gp, initialize heap via InitHeap(bss_end+4, ram_size-_stacksize-bss_end), and fall through into stup0.
; In: none
; Out: fp
; Clobbers: at, v0, v1, a0, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, gp, sp, ra, hi, lo
stup1:
	addiu	v0,zero,4
	nop
	nop
	nop
	nop
	la	a0,.Lramsize_table
	addu	a0,a0,v0
	lw	v0,0(a0)
	lui	t0,$8000
	or	sp,v0,t0

	la	a0,sectend(.bss)
	sll	a0,a0,3
	srl	a0,a0,3
	lw	v1,_stacksize
	nop
	subu	a1,v0,v1
	subu	a1,a1,a0
	or	a0,a0,t0

	sw	ra,saved_ra
	la	gp,sect(.sdata)
	move	fp,sp
	jal	InitHeap
	addi	a0,a0,4
	lw	ra,saved_ra
	nop

; Transfer control to main(); trap with break 1 if main() ever returns.
; In: none
; Out: none
; Clobbers: at, v0, v1, a0, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, ra, hi, lo
stup0:
	jal	main
	nop
	break	1

.Lramsize_table:
	dw	$00200000
	dw	$00200000
	dw	$00200000
	dw	$00200000

	section	.sbss,bss
saved_ra:
	dsb	4
