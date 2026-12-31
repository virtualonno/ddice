; LIBAPI C81
	opt	c+,at-,m-
	include	"psyq/kernel.inc"

	xdef	LoadExec

	section	.text

LoadExec:
	bios	$a0,$51
