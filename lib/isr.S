/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * The interrupt handler of the SDK. The BIOS calls it in IRQ mode, ARM
 * state, through the pointer at 0x03007FFC (irq_init() sets it).
 *
 * The handler takes the lowest interrupt that is both enabled (REG_IE)
 * and requested (REG_IF), acknowledges it in REG_IF and in the BIOS copy
 * (for IntrWait), then calls the C function of __irq_table for it in
 * system mode, on the program stack, with interrupts off. It runs from
 * IWRAM because ROM is slow.
 */
	.syntax unified
	.arm
	.section .iwram.isr, "ax", %progbits
	.global __gba_isr
	.type __gba_isr, %function
	.balign 4
__gba_isr:
	mov	r3, #0x04000000
	ldr	r2, [r3, #0x200]!	/* r2 = IE | IF << 16, r3 = &REG_IE */
	and	r1, r2, r2, lsr #16	/* r1 = IE & IF */
	mov	r1, r1, lsl #18	/* keep bits 0 to 13 */
	movs	r1, r1, lsr #18
	bxeq	lr			/* a spurious interrupt */

	/* r0 = the index of the lowest bit of r1, r1 = that bit. */
	rsb	r2, r1, #0
	and	r1, r1, r2
	mov	r0, #0
1:	movs	r2, r1, lsr r0
	cmp	r2, #1
	addne	r0, r0, #1
	bne	1b

	/* Acknowledge it: REG_IF and the BIOS copy at 0x03007FF8. */
	strh	r1, [r3, #2]
	ldr	r2, =0x03007FF8
	ldrh	r12, [r2]
	orr	r12, r12, r1
	strh	r12, [r2]

	/* The C function, or nothing. */
	ldr	r2, =__irq_table
	ldr	r2, [r2, r0, lsl #2]
	cmp	r2, #0
	bxeq	lr

	/* Call it in system mode with interrupts off: save the IRQ mode
	 * state on the IRQ stack, then the system mode lr on the program
	 * stack. */
	mrs	r12, spsr
	stmfd	sp!, {r12, lr}
	mov	r12, #0x9F		/* system mode, IRQ off */
	msr	cpsr_c, r12
	stmfd	sp!, {r4, lr}		/* r4 keeps 8-byte stack alignment */
	mov	lr, pc
	bx	r2
	ldmfd	sp!, {r4, lr}
	mov	r12, #0x92		/* back to IRQ mode, IRQ off */
	msr	cpsr_c, r12
	ldmfd	sp!, {r12, lr}
	msr	spsr_cxsf, r12
	bx	lr
	.size __gba_isr, . - __gba_isr
	.ltorg
