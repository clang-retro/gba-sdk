/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Fast memcpy and memset for the ARM7TDMI, in ARM code in IWRAM. They
 * replace the byte loops of picolibc (libgba.a comes before libc.a in
 * the link). They move 32 bytes for each LDM/STM pair when the source
 * and the destination have the same word alignment, and halfwords when
 * they have the same halfword alignment. Thus a copy to VRAM, which
 * cannot take byte writes, works when the addresses are even.
 *
 * tests/bench.c measures them against the picolibc functions.
 */
	.syntax unified
	.arm
	.section .iwram.mem, "ax", %progbits
	.balign 4

/* void *memcpy(void *dst, const void *src, size_t n) */
	.global memcpy, __aeabi_memcpy, __aeabi_memcpy4, __aeabi_memcpy8
	.type memcpy, %function
	.type __aeabi_memcpy, %function
	.type __aeabi_memcpy4, %function
	.type __aeabi_memcpy8, %function
memcpy:
__aeabi_memcpy:
__aeabi_memcpy4:
__aeabi_memcpy8:
	mov	r12, r0
	cmp	r2, #8
	blo	.Lcpy_bytes
	eor	r3, r0, r1
	tst	r3, #1
	bne	.Lcpy_bytes		/* odd distance: bytes only */
	tst	r3, #2
	bne	.Lcpy_half		/* halfword distance */
	/* Same word alignment: align the destination to a word. */
	tst	r0, #1
	ldrbne	r3, [r1], #1
	strbne	r3, [r0], #1
	subne	r2, r2, #1
	tst	r0, #2
	ldrhne	r3, [r1], #2
	strhne	r3, [r0], #2
	subne	r2, r2, #2
	subs	r2, r2, #32
	blo	2f
	push	{r4-r10}
1:	ldmia	r1!, {r3-r10}
	stmia	r0!, {r3-r10}
	subs	r2, r2, #32
	bhs	1b
	pop	{r4-r10}
2:	adds	r2, r2, #32 - 4
	blo	4f
3:	ldr	r3, [r1], #4
	str	r3, [r0], #4
	subs	r2, r2, #4
	bhs	3b
4:	adds	r2, r2, #4
	b	.Lcpy_tail

.Lcpy_half:
	/* Same halfword alignment: align to a halfword, then halfwords. */
	tst	r0, #1
	ldrbne	r3, [r1], #1
	strbne	r3, [r0], #1
	subne	r2, r2, #1
	subs	r2, r2, #2
	blo	6f
5:	ldrh	r3, [r1], #2
	strh	r3, [r0], #2
	subs	r2, r2, #2
	bhs	5b
6:	adds	r2, r2, #2
	/* fall through */
.Lcpy_tail:
	/* Copy the last 0 to 3 bytes: a halfword if aligned, then a byte. */
	cmp	r2, #2
	blo	.Lcpy_bytes
	tst	r0, #1
	bne	.Lcpy_bytes
	ldrh	r3, [r1], #2
	strh	r3, [r0], #2
	sub	r2, r2, #2
.Lcpy_bytes:
	subs	r2, r2, #1
	ldrbhs	r3, [r1], #1
	strbhs	r3, [r0], #1
	bhs	.Lcpy_bytes
	mov	r0, r12
	bx	lr
	.size memcpy, . - memcpy
	.size __aeabi_memcpy, . - __aeabi_memcpy
	.size __aeabi_memcpy4, . - __aeabi_memcpy4
	.size __aeabi_memcpy8, . - __aeabi_memcpy8

/* void __aeabi_memclr(void *dst, size_t n) */
	.global __aeabi_memclr, __aeabi_memclr4, __aeabi_memclr8
	.type __aeabi_memclr, %function
	.type __aeabi_memclr4, %function
	.type __aeabi_memclr8, %function
__aeabi_memclr:
__aeabi_memclr4:
__aeabi_memclr8:
	mov	r2, r1
	mov	r1, #0
	b	memset
	.size __aeabi_memclr, . - __aeabi_memclr
	.size __aeabi_memclr4, . - __aeabi_memclr4
	.size __aeabi_memclr8, . - __aeabi_memclr8

/* void __aeabi_memset(void *dst, size_t n, int c) */
	.global __aeabi_memset, __aeabi_memset4, __aeabi_memset8
	.type __aeabi_memset, %function
	.type __aeabi_memset4, %function
	.type __aeabi_memset8, %function
__aeabi_memset:
__aeabi_memset4:
__aeabi_memset8:
	mov	r3, r1
	mov	r1, r2
	mov	r2, r3
	/* fall through */
	.size __aeabi_memset, . - __aeabi_memset
	.size __aeabi_memset4, . - __aeabi_memset4
	.size __aeabi_memset8, . - __aeabi_memset8

/* void *memset(void *dst, int c, size_t n) */
	.global memset
	.type memset, %function
memset:
	mov	r12, r0
	and	r1, r1, #0xFF
	orr	r1, r1, r1, lsl #8
	orr	r1, r1, r1, lsl #16
	cmp	r2, #8
	blo	.Lset_bytes
	tst	r0, #1
	strbne	r1, [r0], #1
	subne	r2, r2, #1
	tst	r0, #2
	strhne	r1, [r0], #2
	subne	r2, r2, #2
	subs	r2, r2, #32
	blo	2f
	push	{r4-r9}
	mov	r3, r1
	mov	r4, r1
	mov	r5, r1
	mov	r6, r1
	mov	r7, r1
	mov	r8, r1
	mov	r9, r1
1:	stmia	r0!, {r1, r3-r9}
	subs	r2, r2, #32
	bhs	1b
	pop	{r4-r9}
2:	adds	r2, r2, #32 - 4
	blo	4f
3:	str	r1, [r0], #4
	subs	r2, r2, #4
	bhs	3b
4:	adds	r2, r2, #4
	cmp	r2, #2
	strhhs	r1, [r0], #2
	subhs	r2, r2, #2
.Lset_bytes:
	subs	r2, r2, #1
	strbhs	r1, [r0], #1
	bhs	.Lset_bytes
	mov	r0, r12
	bx	lr
	.size memset, . - memset
