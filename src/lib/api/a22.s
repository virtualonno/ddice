; LIBAPI A22
	opt	c+,at-,m-
	include	"psyq/kernel.inc"

	xdef	PAD_dr

	section	.text

PAD_dr:
	bios	$b0,$16
