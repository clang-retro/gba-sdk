/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/dma.h: the four DMA channels.
 */
#ifndef GBA_DMA_H
#define GBA_DMA_H

#include <gba/base.h>

/** The registers of one DMA channel. */
typedef struct DmaRegs {
  const volatile void *src; /**< source address */
  volatile void *dst;       /**< destination address */
  vu32 cnt;                 /**< count (bits 0 to 15) and control (bits 16 to 31) */
} DmaRegs;

/** Give the registers of DMA channel @p n (0 to 3). */
#define REG_DMA(n) (((volatile DmaRegs *)(MEM_IO + 0x0B0))[n])

/** @name DMA control bits (the high half of DmaRegs::cnt). */
/**@{*/
#define DMA_DST_INC     (0 << 21)
#define DMA_DST_DEC     (1 << 21)
#define DMA_DST_FIXED   (2 << 21)
#define DMA_DST_RELOAD  (3 << 21)
#define DMA_SRC_INC     (0 << 23)
#define DMA_SRC_DEC     (1 << 23)
#define DMA_SRC_FIXED   (2 << 23)
#define DMA_REPEAT      BIT(25)
#define DMA_16          0
#define DMA_32          BIT(26)
#define DMA_GAMEPAK_DRQ BIT(27)
#define DMA_NOW         (0 << 28)
#define DMA_AT_VBLANK   (1 << 28)
#define DMA_AT_HBLANK   (2 << 28)
#define DMA_AT_SPECIAL  (3 << 28) /**< sound FIFO (DMA1, DMA2) or video capture (DMA3) */
#define DMA_IRQ         BIT(30)
#define DMA_ENABLE      BIT(31)
#define DMA_CPY16       (DMA_ENABLE | DMA_NOW | DMA_16)
#define DMA_CPY32       (DMA_ENABLE | DMA_NOW | DMA_32)
#define DMA_FILL16      (DMA_ENABLE | DMA_NOW | DMA_16 | DMA_SRC_FIXED)
#define DMA_FILL32      (DMA_ENABLE | DMA_NOW | DMA_32 | DMA_SRC_FIXED)
/**@}*/

/** Start a transfer on DMA channel @p ch: @p count units from @p src to
 * @p dst with control bits @p mode. An immediate transfer (DMA_NOW) is
 * complete when this function returns.
 *
 * The DMA unit starts two cycles after the write of the control
 * register, so the CPU can read the destination before the transfer.
 * For an immediate transfer the function waits until the enable bit
 * clears. The compiler barriers keep the stores to the source before the
 * transfer and the loads of the destination after it. */
GBA_INLINE void dma_transfer(int ch, void *dst, const void *src, u32 count, u32 mode)
{
  __asm__ volatile("" ::: "memory");
  REG_DMA(ch).cnt = 0;
  REG_DMA(ch).src = src;
  REG_DMA(ch).dst = dst;
  REG_DMA(ch).cnt = mode | count;
  if ((mode & (DMA_AT_SPECIAL | DMA_REPEAT)) == DMA_NOW)
    while (REG_DMA(ch).cnt & DMA_ENABLE)
      ;
  __asm__ volatile("" ::: "memory");
}

/** Copy @p words 32-bit words from @p src to @p dst with DMA channel 3. */
GBA_INLINE void dma3_cpy32(void *dst, const void *src, u32 words)
{
  dma_transfer(3, dst, src, words, DMA_CPY32);
}

/** Copy @p halfwords 16-bit units from @p src to @p dst with DMA channel 3. */
GBA_INLINE void dma3_cpy16(void *dst, const void *src, u32 halfwords)
{
  dma_transfer(3, dst, src, halfwords, DMA_CPY16);
}

/** Fill @p words 32-bit words at @p dst with @p value, with DMA channel 3. */
GBA_INLINE void dma3_fill32(void *dst, u32 value, u32 words)
{
  volatile u32 v = value;
  dma_transfer(3, dst, (const void *)&v, words, DMA_FILL32);
}

#endif
