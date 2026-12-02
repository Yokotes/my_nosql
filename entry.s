	.file	"entry.c"
	.text
	.globl	entry_table
	.bss
	.align 32
	.type	entry_table, @object
	.size	entry_table, 2480000
entry_table:
	.zero	2480000
	.text
	.globl	find_bucket
	.type	find_bucket, @function
find_bucket:
.LFB0:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$160, %rsp
	movq	%rdi, -152(%rbp)
	movq	%fs:40, %rax
	movq	%rax, -8(%rbp)
	xorl	%eax, %eax
	movq	-152(%rbp), %rax
	movq	%rax, %rdi
	call	strlen@PLT
	movl	%eax, %esi
	leaq	-144(%rbp), %rdx
	movq	-152(%rbp), %rax
	movq	%rdx, %rcx
	movl	$1, %edx
	movq	%rax, %rdi
	call	MurmurHash3_x64_128@PLT
	movzbl	-144(%rbp), %eax
	movsbl	%al, %eax
	movslq	%eax, %rdx
	imulq	$1759218605, %rdx, %rdx
	shrq	$32, %rdx
	movl	%edx, %ecx
	sarl	$12, %ecx
	cltd
	subl	%edx, %ecx
	movl	%ecx, %edx
	imull	$10000, %edx, %edx
	subl	%edx, %eax
	movl	%eax, %edx
	movslq	%edx, %rdx
	movq	%rdx, %rax
	salq	$5, %rax
	subq	%rdx, %rax
	salq	$3, %rax
	leaq	entry_table(%rip), %rdx
	addq	%rdx, %rax
	movq	-8(%rbp), %rsi
	xorq	%fs:40, %rsi
	je	.L3
	call	__stack_chk_fail@PLT
.L3:
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	find_bucket, .-find_bucket
	.globl	bucket_find_entry
	.type	bucket_find_entry, @function
bucket_find_entry:
.LFB1:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$32, %rsp
	movq	%rdi, -24(%rbp)
	movq	%rsi, -32(%rbp)
	movl	$0, -4(%rbp)
	jmp	.L5
.L8:
	movq	-24(%rbp), %rcx
	movl	-4(%rbp), %edx
	movq	%rdx, %rax
	addq	%rax, %rax
	addq	%rdx, %rax
	salq	$3, %rax
	addq	%rcx, %rax
	movq	(%rax), %rax
	movq	-32(%rbp), %rdx
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	strcmp@PLT
	testl	%eax, %eax
	jne	.L6
	movl	-4(%rbp), %edx
	movq	%rdx, %rax
	addq	%rax, %rax
	addq	%rdx, %rax
	salq	$3, %rax
	movq	-24(%rbp), %rdx
	addq	%rdx, %rax
	jmp	.L7
.L6:
	addl	$1, -4(%rbp)
.L5:
	movq	-24(%rbp), %rax
	movl	240(%rax), %eax
	cmpl	%eax, -4(%rbp)
	jb	.L8
	movl	$0, %eax
.L7:
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE1:
	.size	bucket_find_entry, .-bucket_find_entry
	.globl	bucket_insert
	.type	bucket_insert, @function
bucket_insert:
.LFB2:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$48, %rsp
	movq	%rdi, -24(%rbp)
	movq	%rsi, -32(%rbp)
	movq	%rdx, -40(%rbp)
	movl	%ecx, -44(%rbp)
	movq	-24(%rbp), %rax
	movl	240(%rax), %eax
	cmpl	$10, %eax
	jne	.L10
	movl	$-1, %eax
	jmp	.L11
.L10:
	movq	-32(%rbp), %rdx
	movq	-24(%rbp), %rax
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	bucket_find_entry
	movq	%rax, -8(%rbp)
	cmpq	$0, -8(%rbp)
	je	.L12
	movq	-8(%rbp), %rax
	movq	-40(%rbp), %rdx
	movq	%rdx, 8(%rax)
	movq	-8(%rbp), %rax
	movl	-44(%rbp), %edx
	movl	%edx, 16(%rax)
	movl	$0, %eax
	jmp	.L11
.L12:
	movq	-24(%rbp), %rax
	movl	240(%rax), %eax
	movq	-24(%rbp), %rdx
	movl	%eax, %ecx
	movq	%rcx, %rax
	addq	%rax, %rax
	addq	%rcx, %rax
	salq	$3, %rax
	addq	%rax, %rdx
	movq	-32(%rbp), %rax
	movq	%rax, (%rdx)
	movq	-24(%rbp), %rax
	movl	240(%rax), %eax
	movq	-24(%rbp), %rdx
	movl	%eax, %ecx
	movq	%rcx, %rax
	addq	%rax, %rax
	addq	%rcx, %rax
	salq	$3, %rax
	addq	%rdx, %rax
	leaq	8(%rax), %rdx
	movq	-40(%rbp), %rax
	movq	%rax, (%rdx)
	movq	-24(%rbp), %rax
	movl	240(%rax), %eax
	movq	-24(%rbp), %rdx
	movl	%eax, %ecx
	movq	%rcx, %rax
	addq	%rax, %rax
	addq	%rcx, %rax
	salq	$3, %rax
	addq	%rdx, %rax
	leaq	16(%rax), %rdx
	movl	-44(%rbp), %eax
	movl	%eax, (%rdx)
	movq	-24(%rbp), %rax
	movl	240(%rax), %eax
	leal	1(%rax), %edx
	movq	-24(%rbp), %rax
	movl	%edx, 240(%rax)
	movl	$0, %eax
.L11:
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE2:
	.size	bucket_insert, .-bucket_insert
	.globl	entry_table_set
	.type	entry_table_set, @function
entry_table_set:
.LFB3:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$48, %rsp
	movq	%rdi, -24(%rbp)
	movq	%rsi, -32(%rbp)
	movl	%edx, -36(%rbp)
	movq	-24(%rbp), %rax
	movq	%rax, %rdi
	call	find_bucket
	movq	%rax, -8(%rbp)
	movl	-36(%rbp), %ecx
	movq	-32(%rbp), %rdx
	movq	-24(%rbp), %rsi
	movq	-8(%rbp), %rax
	movq	%rax, %rdi
	call	bucket_insert
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE3:
	.size	entry_table_set, .-entry_table_set
	.globl	entry_table_get
	.type	entry_table_get, @function
entry_table_get:
.LFB4:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$32, %rsp
	movq	%rdi, -24(%rbp)
	movq	-24(%rbp), %rax
	movq	%rax, %rdi
	call	find_bucket
	movq	%rax, -8(%rbp)
	movq	-24(%rbp), %rdx
	movq	-8(%rbp), %rax
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	bucket_find_entry
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE4:
	.size	entry_table_get, .-entry_table_get
	.section	.rodata
.LC0:
	.string	"Bucket %d: ["
.LC1:
	.string	"%s, "
.LC2:
	.string	"]"
	.text
	.globl	entry_table_dump
	.type	entry_table_dump, @function
entry_table_dump:
.LFB5:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$16, %rsp
	movl	$0, -16(%rbp)
	jmp	.L18
.L23:
	movl	-16(%rbp), %edx
	movq	%rdx, %rax
	salq	$5, %rax
	subq	%rdx, %rax
	salq	$3, %rax
	leaq	entry_table(%rip), %rdx
	addq	%rdx, %rax
	movq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	movl	240(%rax), %eax
	testl	%eax, %eax
	je	.L24
	movl	-16(%rbp), %eax
	movl	%eax, %esi
	leaq	.LC0(%rip), %rdi
	movl	$0, %eax
	call	printf@PLT
	movl	$0, -12(%rbp)
	jmp	.L21
.L22:
	movq	-8(%rbp), %rcx
	movl	-12(%rbp), %edx
	movq	%rdx, %rax
	addq	%rax, %rax
	addq	%rdx, %rax
	salq	$3, %rax
	addq	%rcx, %rax
	movq	(%rax), %rax
	movq	%rax, %rsi
	leaq	.LC1(%rip), %rdi
	movl	$0, %eax
	call	printf@PLT
	addl	$1, -12(%rbp)
.L21:
	movq	-8(%rbp), %rax
	movl	240(%rax), %eax
	cmpl	%eax, -12(%rbp)
	jb	.L22
	leaq	.LC2(%rip), %rdi
	call	puts@PLT
	jmp	.L20
.L24:
	nop
.L20:
	addl	$1, -16(%rbp)
.L18:
	cmpl	$9999, -16(%rbp)
	jbe	.L23
	nop
	nop
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE5:
	.size	entry_table_dump, .-entry_table_dump
	.ident	"GCC: (Ubuntu 9.4.0-1ubuntu1~20.04.2) 9.4.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	 1f - 0f
	.long	 4f - 1f
	.long	 5
0:
	.string	 "GNU"
1:
	.align 8
	.long	 0xc0000002
	.long	 3f - 2f
2:
	.long	 0x3
3:
	.align 8
4:
