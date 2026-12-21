/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/irq.h: the interrupts.
 *
 * The SDK has one interrupt handler (in IWRAM, ARM code). It acknowledges
 * the interrupt, then calls the C function that irq_set() gave for it.
 * The C function runs in system mode on the program stack, with
 * interrupts off. It can be Thumb or ARM code.
 */
#ifndef GBA_IRQ_H
#define GBA_IRQ_H

#include <gba/base.h>

#define REG_IE      REG16(0x200) /**< interrupt enable */
#define REG_IF      REG16(0x202) /**< interrupt request; write 1 to acknowledge */
#define REG_WAITCNT REG16(0x204) /**< wait state control */
#define REG_IME     REG16(0x208) /**< interrupt master enable */
#define REG_POSTFLG (*(vu8 *)(MEM_IO + 0x300))
#define REG_HALTCNT (*(vu8 *)(MEM_IO + 0x301))
/** The BIOS copy of REG_IF, for IntrWait() and VBlankIntrWait(). */
#define REG_IFBIOS  (*(vu16 *)(MEM_IWRAM + 0x7FF8))
/** The address of the interrupt handler that the BIOS calls. */
#define REG_ISR_MAIN (*(void (*volatile *)(void))(MEM_IWRAM + 0x7FFC))

/** The interrupt sources, in the bit order of REG_IE and REG_IF. */
enum IrqIndex {
  II_VBLANK = 0,
  II_HBLANK,
  II_VCOUNT,
  II_TIMER0,
  II_TIMER1,
  II_TIMER2,
  II_TIMER3,
  II_SERIAL,
  II_DMA0,
  II_DMA1,
  II_DMA2,
  II_DMA3,
  II_KEYPAD,
  II_GAMEPAK,
  II_MAX
};

/** @name Interrupt bits. */
/**@{*/
#define IRQ_VBLANK  BIT(II_VBLANK)
#define IRQ_HBLANK  BIT(II_HBLANK)
#define IRQ_VCOUNT  BIT(II_VCOUNT)
#define IRQ_TIMER0  BIT(II_TIMER0)
#define IRQ_TIMER1  BIT(II_TIMER1)
#define IRQ_TIMER2  BIT(II_TIMER2)
#define IRQ_TIMER3  BIT(II_TIMER3)
#define IRQ_SERIAL  BIT(II_SERIAL)
#define IRQ_DMA0    BIT(II_DMA0)
#define IRQ_DMA1    BIT(II_DMA1)
#define IRQ_DMA2    BIT(II_DMA2)
#define IRQ_DMA3    BIT(II_DMA3)
#define IRQ_KEYPAD  BIT(II_KEYPAD)
#define IRQ_GAMEPAK BIT(II_GAMEPAK)
/**@}*/

/** @name REG_WAITCNT values. */
/**@{*/
#define WS_SRAM_8     (3 << 0)
#define WS_ROM0_N3    (1 << 2)
#define WS_ROM0_S1    (1 << 4)
#define WS_PREFETCH   BIT(14)
/** The fast ROM timing that all cartridges support (3/1 and prefetch). */
#define WS_STANDARD   (WS_SRAM_8 | WS_ROM0_N3 | WS_ROM0_S1 | WS_PREFETCH)
/**@}*/

GBA_EXTERN_C_BEGIN

/** A C interrupt function. */
typedef void (*IrqHandler)(void);

/** The table of C interrupt functions, one for each IrqIndex. */
extern IrqHandler __irq_table[II_MAX];

/** Install the SDK interrupt handler, clear the table and turn on
 * REG_IME. Call it before the other irq functions. The start code does
 * not call it. */
void irq_init(void);

/** Set the C function of interrupt @p index to @p fn (or NULL for none)
 * and give the old function. */
IrqHandler irq_set(enum IrqIndex index, IrqHandler fn);

/** Turn on the interrupts of @p mask (IRQ_ bits) in REG_IE and in the
 * register of the device (REG_DISPSTAT for VBLANK, HBLANK and VCOUNT;
 * REG_TMxCNT; REG_DMAxCNT is not changed). */
void irq_enable(u32 mask);

/** Turn off the interrupts of @p mask in REG_IE and in the register of
 * the device. */
void irq_disable(u32 mask);

/** Turn off all interrupts (REG_IME = 0) and give the old REG_IME. */
GBA_INLINE u16 irq_lock(void)
{
  u16 old = REG_IME;
  REG_IME = 0;
  return old;
}

/** Set REG_IME back to @p old, from irq_lock(). */
GBA_INLINE void irq_unlock(u16 old) { REG_IME = old; }

GBA_EXTERN_C_END

#endif
