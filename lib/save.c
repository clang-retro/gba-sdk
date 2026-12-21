/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * SRAM access of gba/save.h. The functions run from EWRAM: the
 * cartridge bus cannot read ROM and SRAM at the same time.
 */
#include <gba/save.h>

/** Copy bytes from SRAM, one byte at a time. */
EWRAM_CODE void sram_read(void *dst, u32 off, size_t len)
{
  u8 *d = dst;
  vu8 *s = sram_mem + off;
  while (len--)
    *d++ = *s++;
}

/** Copy bytes to SRAM, one byte at a time. */
EWRAM_CODE void sram_write(u32 off, const void *src, size_t len)
{
  const u8 *s = src;
  vu8 *d = sram_mem + off;
  while (len--)
    *d++ = *s++;
}
