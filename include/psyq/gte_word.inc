; PlayStation GTE (COP2) command encodings and invocation macros.

GTE_RTPS	equ	$0180001
GTE_RTPT	equ	$0280030
GTE_DCPL	equ	$0680029
GTE_DPCS	equ	$0780010
GTE_DPCT	equ	$0f8002a
GTE_INTPL	equ	$0980011
GTE_NCS		equ	$0c8041e
GTE_NCT		equ	$0d80420
GTE_NCDS	equ	$0e80413
GTE_NCDT	equ	$0f80416
GTE_NCCS	equ	$108041b
GTE_NCCT	equ	$118043f
GTE_CDP		equ	$1280414
GTE_CC		equ	$138041c
GTE_NCLIP	equ	$1400006
GTE_AVSZ3	equ	$158002d
GTE_AVSZ4	equ	$168002e
GTE_MVMVA	equ	$0400012
GTE_SQR		equ	$0a00428
GTE_OP		equ	$170000c
GTE_GPF		equ	$190003d
GTE_GPL		equ	$1a0003e

wRTPS		macro
		cop2	GTE_RTPS
		endm

wRTPT		macro
		cop2	GTE_RTPT
		endm

wDCPL		macro
		cop2	GTE_DCPL
		endm

wDPCS		macro
		cop2	GTE_DPCS
		endm

wDPCT		macro
		cop2	GTE_DPCT
		endm

wINTPL		macro
		cop2	GTE_INTPL
		endm

wNCS		macro
		cop2	GTE_NCS
		endm

wNCT		macro
		cop2	GTE_NCT
		endm

wNCDS		macro
		cop2	GTE_NCDS
		endm

wNCDT		macro
		cop2	GTE_NCDT
		endm

wNCCS		macro
		cop2	GTE_NCCS
		endm

wNCCT		macro
		cop2	GTE_NCCT
		endm

wCDP		macro
		cop2	GTE_CDP
		endm

wCC		macro
		cop2	GTE_CC
		endm

wAVSZ3		macro
		cop2	GTE_AVSZ3
		endm

wAVSZ4		macro
		cop2	GTE_AVSZ4
		endm

wMVMVA		macro	shift,matrix,vector,addend,clamp
		cop2	GTE_MVMVA|shift<<19|matrix<<17|vector<<15|addend<<13|clamp<<10
		endm

wSQR		macro	shift
		cop2	GTE_SQR|shift<<19
		endm

wOP		macro	shift
		cop2	GTE_OP|shift<<19
		endm

wGPF		macro	shift
		cop2	GTE_GPF|shift<<19
		endm

wGPL		macro	shift
		cop2	GTE_GPL|shift<<19
		endm
