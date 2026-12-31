; LIBAPI C113
	opt	c+,at-,m-
	include	"psyq/kernel.inc"

	xdef	_96_init

	section	.text

_96_init:
	bios	$a0,$71
