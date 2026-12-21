/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * The BIOS functions of gba/bios.h. Each one is a Thumb function that
 * calls the BIOS with "swi": the arguments are already in r0 to r3.
 *
 * The symbols are weak. devkitPro libgba has functions with the same
 * names; when a program links it, its functions replace these.
 */
	.syntax unified
	.thumb

/* SWI name, number: a Thumb function that calls BIOS function number. */
.macro SWI name, num
	.section .text.\name, "ax", %progbits
	.weak \name
	.type \name, %function
	.thumb_func
	.balign 2
\name:
	swi	\num
	bx	lr
	.size \name, . - \name
.endm

SWI SoftReset, 0x00
SWI RegisterRamReset, 0x01
SWI Halt, 0x02
SWI Stop, 0x03
SWI IntrWait, 0x04
SWI VBlankIntrWait, 0x05
SWI Div, 0x06
SWI Sqrt, 0x08
SWI ArcTan2, 0x0A
SWI CpuSet, 0x0B
SWI CpuFastSet, 0x0C
SWI BiosCheckSum, 0x0D
SWI BgAffineSet, 0x0E
SWI ObjAffineSet, 0x0F
SWI BitUnPack, 0x10
SWI LZ77UnCompWram, 0x11
SWI LZ77UnCompVram, 0x12
SWI HuffUnComp, 0x13
SWI RLUnCompWram, 0x14
SWI RLUnCompVram, 0x15
SWI Diff8bitUnFilterWram, 0x16
SWI Diff8bitUnFilterVram, 0x17
SWI Diff16bitUnFilter, 0x18
SWI SoundBias, 0x19
SWI MultiBoot, 0x25

/* DivMod: Div gives the remainder in r1. */
	.section .text.DivMod, "ax", %progbits
	.weak DivMod
	.type DivMod, %function
	.thumb_func
	.balign 2
DivMod:
	swi	0x06
	movs	r0, r1
	bx	lr
	.size DivMod, . - DivMod

