	.file	"init.c"
	.option pic
	.option norelax
	.text
	.section	.text.startup,"ax",@progbits
	.align	1
	.globl	main
	.type	main, @function
main:
	addi	sp,sp,-64
	li	a2,0
	li	a1,1
	li	a0,2
	sd	ra,56(sp)
	sd	s0,48(sp)
	sd	s1,40(sp)
	sd	s2,32(sp)
	sd	s3,24(sp)
	call	dev@plt
	li	a0,0
	call	dup@plt
	li	a0,0
	call	dup@plt
	lla	s0,.LANCHOR0
	lla	s1,.LANCHOR0+64
	lla	s3,.LANCHOR1
	addi	s2,sp,12
.L3:
	call	fork@plt
	bne	a0,zero,.L2
	ld	a0,0(s0)
	mv	a1,s3
	call	exec@plt
.L2:
	mv	a0,s2
	addi	s0,s0,8
	call	wait@plt
	bne	s0,s1,.L3
	call	shutdown@plt
	li	a0,0
	call	exit@plt
	.size	main, .-main
	.globl	name
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align	3
.LC0:
	.string	"getpid"
	.align	3
.LC1:
	.string	"getcwd"
	.align	3
.LC2:
	.string	"write"
	.align	3
.LC3:
	.string	"times"
	.align	3
.LC4:
	.string	"uname"
	.align	3
.LC5:
	.string	"brk"
	.align	3
.LC6:
	.string	"munmap"
	.align	3
.LC7:
	.string	"mmap"
	.globl	argv
	.bss
	.align	3
	.set	.LANCHOR1,. + 0
	.type	argv, @object
	.size	argv, 8
argv:
	.zero	8
	.section	.data.rel.local,"aw"
	.align	3
	.set	.LANCHOR0,. + 0
	.type	name, @object
	.size	name, 64
name:
	.dword	.LC0
	.dword	.LC1
	.dword	.LC2
	.dword	.LC3
	.dword	.LC4
	.dword	.LC5
	.dword	.LC6
	.dword	.LC7
	.ident	"GCC: (Ubuntu 11.4.0-1ubuntu1~22.04) 11.4.0"
	.section	.note.GNU-stack,"",@progbits
