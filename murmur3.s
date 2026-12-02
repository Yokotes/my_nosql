	.file	"murmur3.c"
	.text
	.globl	MurmurHash3_x64_128
	.type	MurmurHash3_x64_128, @function
MurmurHash3_x64_128:
.LFB4:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$80, %rsp
	movq	%rdi, -184(%rbp)
	movl	%esi, -188(%rbp)
	movl	%edx, -192(%rbp)
	movq	%rcx, -200(%rbp)
	movq	-184(%rbp), %rax
	movq	%rax, -136(%rbp)
	movl	-188(%rbp), %eax
	leal	15(%rax), %edx
	testl	%eax, %eax
	cmovs	%edx, %eax
	sarl	$4, %eax
	movl	%eax, -156(%rbp)
	movl	-192(%rbp), %eax
	movq	%rax, -152(%rbp)
	movl	-192(%rbp), %eax
	movq	%rax, -144(%rbp)
	movabsq	$-8663945395140668459, %rax
	movq	%rax, -128(%rbp)
	movabsq	$5545529020109919103, %rax
	movq	%rax, -120(%rbp)
	movq	-136(%rbp), %rax
	movq	%rax, -112(%rbp)
	movl	$0, -160(%rbp)
	jmp	.L2
.L7:
	movl	-160(%rbp), %eax
	addl	%eax, %eax
	cltq
	leaq	0(,%rax,8), %rdx
	movq	-112(%rbp), %rax
	addq	%rdx, %rax
	movq	(%rax), %rax
	movq	%rax, -80(%rbp)
	movl	-160(%rbp), %eax
	addl	%eax, %eax
	cltq
	addq	$1, %rax
	leaq	0(,%rax,8), %rdx
	movq	-112(%rbp), %rax
	addq	%rdx, %rax
	movq	(%rax), %rax
	movq	%rax, -72(%rbp)
	movq	-80(%rbp), %rax
	imulq	-128(%rbp), %rax
	movq	%rax, -80(%rbp)
	movq	-80(%rbp), %rax
	movq	%rax, -40(%rbp)
	movb	$31, -163(%rbp)
	movsbl	-163(%rbp), %eax
	movq	-40(%rbp), %rdx
	movl	%eax, %ecx
	rolq	%cl, %rdx
	movq	%rdx, %rax
	movq	%rax, -80(%rbp)
	movq	-80(%rbp), %rax
	imulq	-120(%rbp), %rax
	movq	%rax, -80(%rbp)
	movq	-80(%rbp), %rax
	xorq	%rax, -152(%rbp)
	movq	-152(%rbp), %rax
	movq	%rax, -48(%rbp)
	movb	$27, -164(%rbp)
	movsbl	-164(%rbp), %eax
	movq	-48(%rbp), %rdx
	movl	%eax, %ecx
	rolq	%cl, %rdx
	movq	%rdx, %rax
	movq	%rax, -152(%rbp)
	movq	-144(%rbp), %rax
	addq	%rax, -152(%rbp)
	movq	-152(%rbp), %rdx
	movq	%rdx, %rax
	salq	$2, %rax
	addq	%rdx, %rax
	addq	$1390208809, %rax
	movq	%rax, -152(%rbp)
	movq	-72(%rbp), %rax
	imulq	-120(%rbp), %rax
	movq	%rax, -72(%rbp)
	movq	-72(%rbp), %rax
	movq	%rax, -56(%rbp)
	movb	$33, -165(%rbp)
	movsbl	-165(%rbp), %eax
	movq	-56(%rbp), %rdx
	movl	%eax, %ecx
	rolq	%cl, %rdx
	movq	%rdx, %rax
	movq	%rax, -72(%rbp)
	movq	-72(%rbp), %rax
	imulq	-128(%rbp), %rax
	movq	%rax, -72(%rbp)
	movq	-72(%rbp), %rax
	xorq	%rax, -144(%rbp)
	movq	-144(%rbp), %rax
	movq	%rax, -64(%rbp)
	movb	$31, -166(%rbp)
	movsbl	-166(%rbp), %eax
	movq	-64(%rbp), %rdx
	movl	%eax, %ecx
	rolq	%cl, %rdx
	movq	%rdx, %rax
	movq	%rax, -144(%rbp)
	movq	-152(%rbp), %rax
	addq	%rax, -144(%rbp)
	movq	-144(%rbp), %rdx
	movq	%rdx, %rax
	salq	$2, %rax
	addq	%rdx, %rax
	addq	$944331445, %rax
	movq	%rax, -144(%rbp)
	addl	$1, -160(%rbp)
.L2:
	movl	-160(%rbp), %eax
	cmpl	-156(%rbp), %eax
	jl	.L7
	movl	-156(%rbp), %eax
	sall	$4, %eax
	movslq	%eax, %rdx
	movq	-136(%rbp), %rax
	addq	%rdx, %rax
	movq	%rax, -104(%rbp)
	movq	$0, -96(%rbp)
	movq	$0, -88(%rbp)
	movl	-188(%rbp), %eax
	andl	$15, %eax
	cmpl	$15, %eax
	ja	.L8
	movl	%eax, %eax
	leaq	0(,%rax,4), %rdx
	leaq	.L10(%rip), %rax
	movl	(%rdx,%rax), %eax
	cltq
	leaq	.L10(%rip), %rdx
	addq	%rdx, %rax
	notrack jmp	*%rax
	.section	.rodata
	.align 4
	.align 4
.L10:
	.long	.L8-.L10
	.long	.L24-.L10
	.long	.L23-.L10
	.long	.L22-.L10
	.long	.L21-.L10
	.long	.L20-.L10
	.long	.L19-.L10
	.long	.L18-.L10
	.long	.L17-.L10
	.long	.L16-.L10
	.long	.L15-.L10
	.long	.L14-.L10
	.long	.L13-.L10
	.long	.L12-.L10
	.long	.L11-.L10
	.long	.L9-.L10
	.text
.L9:
	movq	-104(%rbp), %rax
	addq	$14, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$48, %rax
	xorq	%rax, -88(%rbp)
	jmp	.L8
.L11:
	movq	-104(%rbp), %rax
	addq	$13, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$40, %rax
	xorq	%rax, -88(%rbp)
	jmp	.L8
.L12:
	movq	-104(%rbp), %rax
	addq	$12, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$32, %rax
	xorq	%rax, -88(%rbp)
	jmp	.L8
.L13:
	movq	-104(%rbp), %rax
	addq	$11, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$24, %rax
	xorq	%rax, -88(%rbp)
	jmp	.L8
.L14:
	movq	-104(%rbp), %rax
	addq	$10, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$16, %rax
	xorq	%rax, -88(%rbp)
	jmp	.L8
.L15:
	movq	-104(%rbp), %rax
	addq	$9, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$8, %rax
	xorq	%rax, -88(%rbp)
	jmp	.L8
.L16:
	movq	-104(%rbp), %rax
	addq	$8, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	xorq	%rax, -88(%rbp)
	movq	-88(%rbp), %rax
	imulq	-120(%rbp), %rax
	movq	%rax, -88(%rbp)
	movq	-88(%rbp), %rax
	movq	%rax, -32(%rbp)
	movb	$33, -162(%rbp)
	movsbl	-162(%rbp), %eax
	movq	-32(%rbp), %rdx
	movl	%eax, %ecx
	rolq	%cl, %rdx
	movq	%rdx, %rax
	movq	%rax, -88(%rbp)
	movq	-88(%rbp), %rax
	imulq	-128(%rbp), %rax
	movq	%rax, -88(%rbp)
	movq	-88(%rbp), %rax
	xorq	%rax, -144(%rbp)
	jmp	.L8
.L17:
	movq	-104(%rbp), %rax
	addq	$7, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$56, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L18:
	movq	-104(%rbp), %rax
	addq	$6, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$48, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L19:
	movq	-104(%rbp), %rax
	addq	$5, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$40, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L20:
	movq	-104(%rbp), %rax
	addq	$4, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$32, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L21:
	movq	-104(%rbp), %rax
	addq	$3, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$24, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L22:
	movq	-104(%rbp), %rax
	addq	$2, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$16, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L23:
	movq	-104(%rbp), %rax
	addq	$1, %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	salq	$8, %rax
	xorq	%rax, -96(%rbp)
	jmp	.L8
.L24:
	movq	-104(%rbp), %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	xorq	%rax, -96(%rbp)
	movq	-96(%rbp), %rax
	imulq	-128(%rbp), %rax
	movq	%rax, -96(%rbp)
	movq	-96(%rbp), %rax
	movq	%rax, -24(%rbp)
	movb	$31, -161(%rbp)
	movsbl	-161(%rbp), %eax
	movq	-24(%rbp), %rdx
	movl	%eax, %ecx
	rolq	%cl, %rdx
	movq	%rdx, %rax
	movq	%rax, -96(%rbp)
	movq	-96(%rbp), %rax
	imulq	-120(%rbp), %rax
	movq	%rax, -96(%rbp)
	movq	-96(%rbp), %rax
	xorq	%rax, -152(%rbp)
	nop
.L8:
	movl	-188(%rbp), %eax
	cltq
	xorq	%rax, -152(%rbp)
	movl	-188(%rbp), %eax
	cltq
	xorq	%rax, -144(%rbp)
	movq	-144(%rbp), %rax
	addq	%rax, -152(%rbp)
	movq	-152(%rbp), %rax
	addq	%rax, -144(%rbp)
	movq	-152(%rbp), %rax
	movq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	shrq	$33, %rax
	xorq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	movabsq	$-49064778989728563, %rdx
	imulq	%rdx, %rax
	movq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	shrq	$33, %rax
	xorq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	movabsq	$-4265267296055464877, %rdx
	imulq	%rdx, %rax
	movq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	shrq	$33, %rax
	xorq	%rax, -8(%rbp)
	movq	-8(%rbp), %rax
	movq	%rax, -152(%rbp)
	movq	-144(%rbp), %rax
	movq	%rax, -16(%rbp)
	movq	-16(%rbp), %rax
	shrq	$33, %rax
	xorq	%rax, -16(%rbp)
	movq	-16(%rbp), %rax
	movabsq	$-49064778989728563, %rdx
	imulq	%rdx, %rax
	movq	%rax, -16(%rbp)
	movq	-16(%rbp), %rax
	shrq	$33, %rax
	xorq	%rax, -16(%rbp)
	movq	-16(%rbp), %rax
	movabsq	$-4265267296055464877, %rdx
	imulq	%rdx, %rax
	movq	%rax, -16(%rbp)
	movq	-16(%rbp), %rax
	shrq	$33, %rax
	xorq	%rax, -16(%rbp)
	movq	-16(%rbp), %rax
	movq	%rax, -144(%rbp)
	movq	-144(%rbp), %rax
	addq	%rax, -152(%rbp)
	movq	-152(%rbp), %rax
	addq	%rax, -144(%rbp)
	movq	-200(%rbp), %rax
	movq	-152(%rbp), %rdx
	movq	%rdx, (%rax)
	movq	-200(%rbp), %rax
	leaq	8(%rax), %rdx
	movq	-144(%rbp), %rax
	movq	%rax, (%rdx)
	nop
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE4:
	.size	MurmurHash3_x64_128, .-MurmurHash3_x64_128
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
