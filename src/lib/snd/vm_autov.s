; LIBSND VM_AUTOV
	opt	c+,at-,m+

	xref	_svm_cur
	xref	_svm_sreg_buf
	xref	_svm_sreg_dirty
	xref	_svm_stereo_mono
	xref	_svm_vh
	xref	_svm_voice
	xdef	SeAutoVol
	xdef	SetAutoVol

	section	.text

SeAutoVol:
	addu	t5,a0,zero
	addu	t2,a1,zero
	addu	t4,a2,zero
	sll	v0,a1,16
	sra	t1,v0,16
	sll	v0,a2,16
	sra	t0,v0,16
	beq	t1,t0,.se_done
	addu	t3,a3,zero
	sll	v1,a0,16
	sra	v1,v1,16
	sll	v0,v1,3
	subu	v0,v0,v1
	sll	v0,v0,2
	subu	v0,v0,v1
	sll	v0,v0,1
	addiu	v1,zero,1
	lui	at,((_svm_voice+$1e)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	v1,((_svm_voice+$1e)-((((_svm_voice+$1e)+$8000)>>16)<<16))(at)
	opt	m+
	lui	at,((_svm_voice+$26)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	a1,((_svm_voice+$26)-((((_svm_voice+$26)+$8000)>>16)<<16))(at)
	opt	m+
	lui	at,((_svm_voice+$28)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	a2,((_svm_voice+$28)-((((_svm_voice+$28)+$8000)>>16)<<16))(at)
	opt	m+
	slt	v0,t0,t1
	beq	v0,zero,.se_fade_up
	sll	v0,a3,16
	sra	v1,v0,16
	subu	v0,t1,t0
	bltz	v0,.se_fade_down_neg_delta
	slt	v0,v0,v1
	bne	v0,zero,.se_down_compute_interval
	sll	a0,t3,16
	j	.se_fast_step_divide
	sll	a0,t2,16
.se_fade_down_neg_delta:
	subu	v0,t0,t1
	slt	v0,v0,v1
	beq	v0,zero,.se_fast_step_start
	sll	a0,t3,16
.se_down_compute_interval:
	sra	a0,a0,16
	sll	v1,t2,16
	sra	v1,v1,16
	sll	v0,t4,16
	sra	v0,v0,16
	subu	v1,v1,v0
	div	a0,v1
	bne	v1,zero,.se_down_div_nonzero
	nop
	break	$1c00
.se_down_div_nonzero:
	addiu	at,zero,-1
	bne	v1,at,.se_down_div_ok
	lui	at,$8000
	bne	a0,at,.se_down_div_ok
	nop
	break	$1800
.se_down_div_ok:
	mflo	a0
	sll	v1,t5,16
	sra	v1,v1,16
	sll	v0,v1,3
	subu	v0,v0,v1
	sll	v0,v0,2
	subu	v0,v0,v1
	sll	v0,v0,1
	addiu	v1,zero,-1
	lui	at,((_svm_voice+$20)+$8000)>>16
	addu	at,at,v0
	opt	m-
	j	.se_store_wait_interval
	sh	v1,((_svm_voice+$20)-((((_svm_voice+$20)+$8000)>>16)<<16))(at)
	opt	m+
.se_fade_up:
	sra	v1,v0,16
	subu	v0,t1,t0
	bltz	v0,.se_fade_up_neg_delta
	slt	v0,v0,v1
	bne	v0,zero,.se_up_compute_interval
	sll	a0,t3,16
	j	.se_fast_step_divide
	sll	a0,t2,16
.se_fade_up_neg_delta:
	subu	v0,t0,t1
	slt	v0,v0,v1
	beq	v0,zero,.se_fast_step_start
	sll	a0,t3,16
.se_up_compute_interval:
	sra	a0,a0,16
	sll	v1,t2,16
	sra	v1,v1,16
	sll	v0,t4,16
	sra	v0,v0,16
	subu	v1,v1,v0
	div	a0,v1
	bne	v1,zero,.se_up_div_nonzero
	nop
	break	$1c00
.se_up_div_nonzero:
	addiu	at,zero,-1
	bne	v1,at,.se_up_div_ok
	lui	at,$8000
	bne	a0,at,.se_up_div_ok
	nop
	break	$1800
.se_up_div_ok:
	mflo	a0
	sll	v1,t5,16
	sra	v1,v1,16
	sll	v0,v1,3
	subu	v0,v0,v1
	sll	v0,v0,2
	subu	v0,v0,v1
	sll	v0,v0,1
	addiu	v1,zero,1
	lui	at,((_svm_voice+$20)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	v1,((_svm_voice+$20)-((((_svm_voice+$20)+$8000)>>16)<<16))(at)
	opt	m+
	subu	a0,zero,a0
.se_store_wait_interval:
	lui	at,((_svm_voice+$22)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	a0,((_svm_voice+$22)-((((_svm_voice+$22)+$8000)>>16)<<16))(at)
	opt	m+
	lui	at,((_svm_voice+$24)+$8000)>>16
	addu	at,at,v0
	opt	m-
	j	.se_done
	sh	a0,((_svm_voice+$24)-((((_svm_voice+$24)+$8000)>>16)<<16))(at)
	opt	m+
.se_fast_step_start:
	sll	a0,t2,16
.se_fast_step_divide:
	sra	a0,a0,16
	sll	v0,t4,16
	sra	v0,v0,16
	subu	a0,a0,v0
	sll	v0,t3,16
	sra	v0,v0,16
	div	a0,v0
	bne	v0,zero,.se_fast_div_nonzero
	nop
	break	$1c00
.se_fast_div_nonzero:
	addiu	at,zero,-1
	bne	v0,at,.se_store_per_tick_step
	lui	at,$8000
	bne	a0,at,.se_store_per_tick_step
	nop
	break	$1800
.se_store_per_tick_step:
	mflo	a0
	sll	v1,t5,16
	sra	v1,v1,16
	sll	v0,v1,3
	subu	v0,v0,v1
	sll	v0,v0,2
	subu	v0,v0,v1
	sll	v0,v0,1
	lui	at,((_svm_voice+$22)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	zero,((_svm_voice+$22)-((((_svm_voice+$22)+$8000)>>16)<<16))(at)
	opt	m+
	lui	at,((_svm_voice+$24)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	zero,((_svm_voice+$24)-((((_svm_voice+$24)+$8000)>>16)<<16))(at)
	opt	m+
	subu	a0,zero,a0
	lui	at,((_svm_voice+$20)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	a0,((_svm_voice+$20)-((((_svm_voice+$20)+$8000)>>16)<<16))(at)
	opt	m+
.se_done:
	jr	ra
	nop

SetAutoVol:
	sll	v1,a0,16
	sra	v1,v1,16
	sll	a1,v1,3
	subu	v0,a1,v1
	sll	v0,v0,2
	subu	v0,v0,v1
	sll	a2,v0,1
	addu	a3,a0,zero
	lui	v1,((_svm_voice+$24)+$8000)>>16
	addu	v1,v1,a2
	opt	m-
	lhu	v1,((_svm_voice+$24)-((((_svm_voice+$24)+$8000)>>16)<<16))(v1)
	opt	m+
	nop
	addiu	v0,v1,-1
	sll	v1,v1,16
	lui	at,((_svm_voice+$24)+$8000)>>16
	addu	at,at,a2
	opt	m-
	sh	v0,((_svm_voice+$24)-((((_svm_voice+$24)+$8000)>>16)<<16))(at)
	opt	m+
	bgtz	v1,.set_done
	addu	t0,a1,zero
	lui	v1,((_svm_voice+$26)+$8000)>>16
	addu	v1,v1,a2
	opt	m-
	lhu	v1,((_svm_voice+$26)-((((_svm_voice+$26)+$8000)>>16)<<16))(v1)
	opt	m+
	lui	v0,((_svm_voice+$20)+$8000)>>16
	addu	v0,v0,a2
	opt	m-
	lhu	v0,((_svm_voice+$20)-((((_svm_voice+$20)+$8000)>>16)<<16))(v0)
	opt	m+
	nop
	addu	v0,v1,v0
	lui	at,((_svm_voice+$26)+$8000)>>16
	addu	at,at,a2
	opt	m-
	sh	v0,((_svm_voice+$26)-((((_svm_voice+$26)+$8000)>>16)<<16))(at)
	opt	m+
	lui	a0,((_svm_voice+$20)+$8000)>>16
	addu	a0,a0,a2
	opt	m-
	lh	a0,((_svm_voice+$20)-((((_svm_voice+$20)+$8000)>>16)<<16))(a0)
	opt	m+
	nop
	blez	a0,.set_check_fade_down
	nop
	sll	v0,v0,16
	lui	v1,((_svm_voice+$28)+$8000)>>16
	addu	v1,v1,a2
	opt	m-
	lh	v1,((_svm_voice+$28)-((((_svm_voice+$28)+$8000)>>16)<<16))(v1)
	opt	m+
	sra	v0,v0,16
	slt	v0,v0,v1
	lui	v1,((_svm_voice+$28)+$8000)>>16
	addu	v1,v1,a2
	opt	m-
	lhu	v1,((_svm_voice+$28)-((((_svm_voice+$28)+$8000)>>16)<<16))(v1)
	opt	m+
	bne	v0,zero,.set_reload_voice
	nop
	lui	at,((_svm_voice+$26)+$8000)>>16
	addu	at,at,a2
	opt	m-
	j	.set_stop_fade
	sh	v1,((_svm_voice+$26)-((((_svm_voice+$26)+$8000)>>16)<<16))(at)
	opt	m+
.set_check_fade_down:
	bgez	a0,.set_compute_spu_vol
	sll	v1,a3,16
	sll	v0,v0,16
	lui	v1,((_svm_voice+$28)+$8000)>>16
	addu	v1,v1,a2
	opt	m-
	lh	v1,((_svm_voice+$28)-((((_svm_voice+$28)+$8000)>>16)<<16))(v1)
	opt	m+
	sra	v0,v0,16
	slt	v1,v1,v0
	lui	v0,((_svm_voice+$28)+$8000)>>16
	addu	v0,v0,a2
	opt	m-
	lhu	v0,((_svm_voice+$28)-((((_svm_voice+$28)+$8000)>>16)<<16))(v0)
	opt	m+
	bne	v1,zero,.set_compute_spu_vol
	sll	v1,a3,16
	lui	at,((_svm_voice+$26)+$8000)>>16
	addu	at,at,a2
	opt	m-
	sh	v0,((_svm_voice+$26)-((((_svm_voice+$26)+$8000)>>16)<<16))(at)
	opt	m+
.set_stop_fade:
	lui	at,((_svm_voice+$1e)+$8000)>>16
	addu	at,at,a2
	opt	m-
	sh	zero,((_svm_voice+$1e)-((((_svm_voice+$1e)+$8000)>>16)<<16))(at)
	opt	m+
.set_reload_voice:
	sll	v1,a3,16
.set_compute_spu_vol:
	sra	v1,v1,16
	sll	v0,v1,3
	subu	v0,v0,v1
	sll	v0,v0,2
	subu	v0,v0,v1
	sll	v0,v0,1
	lui	v1,((_svm_voice+$26)+$8000)>>16
	addu	v1,v1,v0
	opt	m-
	lhu	v1,((_svm_voice+$26)-((((_svm_voice+$26)+$8000)>>16)<<16))(v1)
	opt	m+
	la	a1,_svm_cur+$4
	sb	v1,0(a1)
	lw	v0,_svm_vh
	sll	v1,v1,16
	lbu	a0,24(v0)
	sra	v1,v1,16
	sll	v0,a0,14
	subu	v0,v0,a0
	mult	v1,v0
	mflo	v1
	li	v0,$82061029
	mult	v1,v0
	lb	a0,6(a1)
	mfhi	v0
	addu	v0,v0,v1
	sra	v0,v0,13
	sra	v1,v1,31
	subu	v1,v0,v1
	mult	v1,a0
	mflo	v1
	lb	v0,9(a1)
	nop
	mult	v1,v0
	mflo	v0
	li	v1,$040c2051
	multu	v0,v1
	lbu	a0,10(a1)
	mfhi	v1
	subu	v0,v0,v1
	srl	v0,v0,1
	addu	v1,v1,v0
	srl	v1,v1,13
	sltiu	v0,a0,64
	beq	v0,zero,.set_prog_pan_right
	addu	a1,v1,zero
	mult	v1,a0
	addu	a1,v1,zero
	mflo	t1
	j	.set_apply_seq_pan
	srl	a2,t1,6
.set_prog_pan_right:
	addiu	v0,zero,127
	subu	v0,v0,a0
	mult	a1,v0
	addu	a2,a1,zero
	mflo	t1
	srl	a1,t1,6
.set_apply_seq_pan:
	lbu	a0,_svm_cur+$b
	nop
	sltiu	v0,a0,64
	beq	v0,zero,.set_seq_pan_right
	andi	v0,a2,$ffff
	mult	v0,a0
	mflo	v0
	bgez	v0,.set_apply_voice_pan
	srl	a2,v0,6
	addiu	v0,v0,63
	j	.set_apply_voice_pan
	srl	a2,v0,6
.set_seq_pan_right:
	andi	v1,a1,$ffff
	addiu	v0,zero,127
	subu	v0,v0,a0
	mult	v1,v0
	mflo	v1
	bgez	v1,.set_apply_voice_pan
	srl	a1,v1,6
	addiu	v1,v1,63
	srl	a1,v1,6
.set_apply_voice_pan:
	lbu	a0,_svm_cur+$5
	nop
	sltiu	v0,a0,64
	beq	v0,zero,.set_voice_pan_right
	andi	v0,a2,$ffff
	mult	v0,a0
	mflo	v0
	bgez	v0,.set_check_mono
	srl	a2,v0,6
	addiu	v0,v0,63
	j	.set_check_mono
	srl	a2,v0,6
.set_voice_pan_right:
	andi	v1,a1,$ffff
	addiu	v0,zero,127
	subu	v0,v0,a0
	mult	v1,v0
	mflo	v1
	bgez	v1,.set_check_mono
	srl	a1,v1,6
	addiu	v1,v1,63
	srl	a1,v1,6
.set_check_mono:
	lh	v1,_svm_stereo_mono
	addiu	v0,zero,1
	bne	v1,v0,.set_write_spu_vol
	sll	a0,a3,16
	andi	v1,a2,$ffff
	andi	v0,a1,$ffff
	sltu	v0,v0,v1
	beq	v0,zero,.set_mono_use_left
	nop
	j	.set_write_spu_vol
	addu	a1,a2,zero
.set_mono_use_left:
	addu	a2,a1,zero
.set_write_spu_vol:
	sra	a0,a0,16
	sll	v0,a0,3
	subu	v0,v0,a0
	sll	v0,v0,2
	subu	v0,v0,a0
	sll	v0,v0,1
	lui	v1,((_svm_voice+$22)+$8000)>>16
	addu	v1,v1,v0
	opt	m-
	lhu	v1,((_svm_voice+$22)-((((_svm_voice+$22)+$8000)>>16)<<16))(v1)
	opt	m+
	lui	at,((_svm_voice+$24)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	v1,((_svm_voice+$24)-((((_svm_voice+$24)+$8000)>>16)<<16))(at)
	opt	m+
	sll	v0,t0,16
	sra	v0,v0,15
	lui	at,((_svm_sreg_buf+$2)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	a2,((_svm_sreg_buf+$2)-((((_svm_sreg_buf+$2)+$8000)>>16)<<16))(at)
	opt	m+
	lui	v1,((_svm_sreg_dirty)+$8000)>>16
	addu	v1,v1,a0
	opt	m-
	lbu	v1,((_svm_sreg_dirty)-((((_svm_sreg_dirty)+$8000)>>16)<<16))(v1)
	opt	m+
	lui	at,((_svm_sreg_buf)+$8000)>>16
	addu	at,at,v0
	opt	m-
	sh	a1,((_svm_sreg_buf)-((((_svm_sreg_buf)+$8000)>>16)<<16))(at)
	opt	m+
	ori	v1,v1,$3
	lui	at,((_svm_sreg_dirty)+$8000)>>16
	addu	at,at,a0
	opt	m-
	sb	v1,((_svm_sreg_dirty)-((((_svm_sreg_dirty)+$8000)>>16)<<16))(at)
	opt	m+
.set_done:
	jr	ra
	nop
	nop
