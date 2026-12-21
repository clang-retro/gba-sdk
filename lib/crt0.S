/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Start code of a Game Boy Advance cartridge program.
 *
 * The cartridge header is at the start of the ROM. The BIOS checks the
 * header, then jumps to its first word in ARM state, system mode, with
 * interrupts off. gbafix.py fills in the header fields after the link.
 *
 * The code sets the stacks of the IRQ, supervisor and system modes,
 * copies the IWRAM, data and EWRAM sections from ROM, clears the BSS
 * sections, sets fast ROM wait states, runs the constructors, and calls
 * main(0, NULL). exit() gets the value of main.
 */
	.syntax unified
	.arm
	.section .crt0, "ax", %progbits
	.global _start
	.type _start, %function
_start:
	b	.Lstart
	/* 0x04: the Nintendo logo, 156 bytes. gbafix.py copies it from a
	 * file that the user supplies. The SDK does not have it. */
	.fill	156, 1, 0
	/* 0xA0: the title, 12 bytes. */
	.fill	12, 1, 0
	/* 0xAC: the game code, 4 bytes. */
	.ascii	"CLRE"
	/* 0xB0: the maker code, 2 bytes. */
	.ascii	"00"
	/* 0xB2: fixed value. */
	.byte	0x96
	/* 0xB3: main unit code; 0xB4: device type. */
	.byte	0, 0
	/* 0xB5: reserved, 7 bytes. */
	.fill	7, 1, 0
	/* 0xBC: software version; 0xBD: header checksum (gbafix.py). */
	.byte	0, 0
	/* 0xBE: reserved, 2 bytes. */
	.byte	0, 0
	/* 0xC0: the start code. A cartridge program has no multiboot
	 * entry: mGBA takes a branch at 0xC0 as the mark of a multiboot
	 * image. */
.Lstart:
	/* IRQ mode stack. */
	mov	r0, #0x12
	msr	cpsr_c, r0
	ldr	sp, =__sp_irq
	/* Supervisor mode stack (the BIOS uses it for SWI calls). */
	mov	r0, #0x13
	msr	cpsr_c, r0
	ldr	sp, =__sp_svc
	/* System mode: the program runs here. */
	mov	r0, #0x1F
	msr	cpsr_c, r0
	ldr	sp, =__sp_usr

	/* Fast ROM access: SRAM 8 cycles, ROM 3/1 cycles, prefetch on. */
	ldr	r0, =0x04000204
	ldr	r1, =0x4317
	strh	r1, [r0]

	/* Copy IWRAM code and data, the .data section and EWRAM from ROM. */
	ldr	r0, =__iwram_start
	ldr	r1, =__iwram_lma
	ldr	r2, =__iwram_end
	bl	.Lcopy
	ldr	r0, =__data_start
	ldr	r1, =__data_lma
	ldr	r2, =__data_end
	bl	.Lcopy
	ldr	r0, =__ewram_start
	ldr	r1, =__ewram_lma
	ldr	r2, =__ewram_end
	bl	.Lcopy

	/* Clear the BSS of IWRAM and of EWRAM. */
	mov	r3, #0
	ldr	r0, =__bss_start
	ldr	r2, =__bss_end
	bl	.Lzero
	ldr	r0, =__sbss_start
	ldr	r2, =__sbss_end
	bl	.Lzero

	/* Constructors, then main(0, NULL), then exit(). */
	ldr	r3, =__libc_init_array
	mov	lr, pc
	bx	r3
	mov	r0, #0
	mov	r1, #0
	ldr	r3, =main
	mov	lr, pc
	bx	r3
	ldr	r3, =exit
	bx	r3

	/* Copy words from r1 to r0 until r0 reaches r2. */
.Lcopy:
	cmp	r0, r2
	ldrlo	r3, [r1], #4
	strlo	r3, [r0], #4
	blo	.Lcopy
	bx	lr

	/* Store r3 (zero) at r0 until r0 reaches r2. */
.Lzero:
	cmp	r0, r2
	strlo	r3, [r0], #4
	blo	.Lzero
	bx	lr

	.size _start, . - _start
	.ltorg
