	.section .entry,"ax"
	.globl _start
_start:
	move.l 4.w,%a6
	move.l %a6,execBase
	jsr main
	rts
	.text
