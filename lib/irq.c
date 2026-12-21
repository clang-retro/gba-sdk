/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * The interrupt functions of gba/irq.h.
 */
#include <gba/irq.h>
#include <gba/video.h>
#include <gba/timer.h>
#include <gba/bios.h>

/** The interrupt handler in isr.S. */
extern void __gba_isr(void);

IrqHandler __irq_table[II_MAX];

/** Install the SDK interrupt handler and turn on the master enable. */
void irq_init(void)
{
  REG_IME = 0;
  for (int i = 0; i < II_MAX; i++)
    __irq_table[i] = 0;
  REG_ISR_MAIN = __gba_isr;
  REG_IME = 1;
}

/** Set the C function of one interrupt and give the old one. */
IrqHandler irq_set(enum IrqIndex index, IrqHandler fn)
{
  u16 ime = irq_lock();
  IrqHandler old = __irq_table[index];
  __irq_table[index] = fn;
  irq_unlock(ime);
  return old;
}

/** Set or clear the device bits that request interrupts of @p mask. */
static void irq_device(u32 mask, bool on)
{
  static const u16 dstat[3] = {DSTAT_VBL_IRQ, DSTAT_HBL_IRQ, DSTAT_VCT_IRQ};
  for (int i = 0; i < 3; i++)
    if (mask & BIT(i))
      REG_DISPSTAT = on ? (REG_DISPSTAT | dstat[i]) : (REG_DISPSTAT & ~dstat[i]);
  for (int t = 0; t < 4; t++)
    if (mask & BIT(II_TIMER0 + t))
      REG_TM(t).cnt = on ? (REG_TM(t).cnt | TM_IRQ) : (REG_TM(t).cnt & ~TM_IRQ);
}

/** Turn on interrupts in REG_IE and in their devices. */
void irq_enable(u32 mask)
{
  u16 ime = irq_lock();
  irq_device(mask, true);
  REG_IE |= mask;
  irq_unlock(ime);
}

/** Turn off interrupts in REG_IE and in their devices. */
void irq_disable(u32 mask)
{
  u16 ime = irq_lock();
  irq_device(mask, false);
  REG_IE &= ~mask;
  irq_unlock(ime);
}

/** Wait for the next vertical blank with the BIOS. If the VBLANK
 * interrupt is off, the function turns it on. */
void vid_vsync(void)
{
  if (REG_ISR_MAIN != __gba_isr)
    irq_init();
  if (!(REG_IE & IRQ_VBLANK))
    irq_enable(IRQ_VBLANK);
  VBlankIntrWait();
}
