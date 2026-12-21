/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/save.h: battery-backed SRAM of the cartridge.
 *
 * SRAM is at MEM_SRAM, 32 KiB, with an 8-bit bus: use 8-bit reads and
 * writes only. Emulators find the save type from an ID text in the ROM.
 * Put SAVE_TYPE_SRAM in one file of the program to get SRAM.
 */
#ifndef GBA_SAVE_H
#define GBA_SAVE_H

#include <gba/base.h>

#define sram_mem ((vu8 *)MEM_SRAM) /**< the 32 KiB of SRAM */
#define SRAM_SIZE 0x8000u

/** Put the SRAM ID text in the ROM, so that emulators give the program
 * SRAM. Use it one time, at file scope. */
#define SAVE_TYPE_SRAM \
  __attribute__((used, aligned(4), section(".rodata.saveid"))) \
  static const char __gba_save_id[] = "SRAM_Vnnn"

GBA_EXTERN_C_BEGIN

/** Copy @p len bytes from SRAM offset @p off to @p dst. The function
 * runs from work RAM, because SRAM reads from ROM code are not safe. */
void sram_read(void *dst, u32 off, size_t len);

/** Copy @p len bytes from @p src to SRAM offset @p off. */
void sram_write(u32 off, const void *src, size_t len);

GBA_EXTERN_C_END

#endif
