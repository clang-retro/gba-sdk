/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/timer.h: the four 16-bit timers. The system clock is 16.78 MHz.
 */
#ifndef GBA_TIMER_H
#define GBA_TIMER_H

#include <gba/base.h>

/** The registers of one timer. */
typedef struct TimerRegs {
  vu16 data; /**< read: the count; write: the reload value */
  vu16 cnt;  /**< control */
} TimerRegs;

/** Give the registers of timer @p n (0 to 3). */
#define REG_TM(n) (((volatile TimerRegs *)(MEM_IO + 0x100))[n])
#define REG_TM0D   REG16(0x100)
#define REG_TM0CNT REG16(0x102)
#define REG_TM1D   REG16(0x104)
#define REG_TM1CNT REG16(0x106)
#define REG_TM2D   REG16(0x108)
#define REG_TM2CNT REG16(0x10A)
#define REG_TM3D   REG16(0x10C)
#define REG_TM3CNT REG16(0x10E)

/** @name Timer control bits. */
/**@{*/
#define TM_FREQ_1    0       /**< 16.78 MHz */
#define TM_FREQ_64   1       /**< 262.2 kHz */
#define TM_FREQ_256  2       /**< 65.5 kHz */
#define TM_FREQ_1024 3       /**< 16.4 kHz */
#define TM_CASCADE   BIT(2)  /**< count overflows of the timer before this one */
#define TM_IRQ       BIT(6)
#define TM_ENABLE    BIT(7)
/**@}*/

/** The system clock in Hz. */
#define GBA_CLOCK 16777216u

GBA_EXTERN_C_BEGIN

/** Start timers 2 and 3 as one 32-bit counter of system clock cycles,
 * for benchmarks. Read it with profile_stop(). */
void profile_start(void);

/** Stop the counter of profile_start() and give the cycles since then. */
u32 profile_stop(void);

GBA_EXTERN_C_END

#endif
