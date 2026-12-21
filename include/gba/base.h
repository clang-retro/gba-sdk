/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/base.h: the basic types, the memory map and the section macros of
 * the Game Boy Advance SDK.
 */
#ifndef GBA_BASE_H
#define GBA_BASE_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
#define GBA_EXTERN_C_BEGIN extern "C" {
#define GBA_EXTERN_C_END }
#else
#define GBA_EXTERN_C_BEGIN
#define GBA_EXTERN_C_END
#endif

/** @name Short integer types. */
/**@{*/
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef volatile uint8_t vu8;
typedef volatile uint16_t vu16;
typedef volatile uint32_t vu32;
/**@}*/

/** @name The memory map. */
/**@{*/
#define MEM_BIOS    0x00000000u /**< BIOS ROM, 16 KiB */
#define MEM_EWRAM   0x02000000u /**< external work RAM, 256 KiB, 16-bit bus */
#define MEM_IWRAM   0x03000000u /**< internal work RAM, 32 KiB, 32-bit bus */
#define MEM_IO      0x04000000u /**< I/O registers */
#define MEM_PAL     0x05000000u /**< palette RAM, 1 KiB */
#define MEM_VRAM    0x06000000u /**< video RAM, 96 KiB */
#define MEM_OAM     0x07000000u /**< object attribute memory, 1 KiB */
#define MEM_ROM     0x08000000u /**< cartridge ROM, wait state 0 */
#define MEM_SRAM    0x0E000000u /**< cartridge SRAM or flash, 8-bit bus */

#define EWRAM_SIZE  0x40000u
#define IWRAM_SIZE  0x08000u
#define PAL_SIZE    0x00400u
#define VRAM_SIZE   0x18000u
#define OAM_SIZE    0x00400u
/**@}*/

/** Give a 16-bit I/O register at offset @p off from MEM_IO. */
#define REG16(off) (*(vu16 *)(MEM_IO + (off)))
/** Give a 32-bit I/O register at offset @p off from MEM_IO. */
#define REG32(off) (*(vu32 *)(MEM_IO + (off)))
/** Give a value with only bit @p n set. */
#define BIT(n) (1u << (n))

/** @name Section macros.
 * IWRAM_CODE puts a function in IWRAM as ARM code: it is the fastest
 * place for code. EWRAM_DATA and IWRAM_DATA put initialized data in a
 * RAM. EWRAM_BSS puts zeroed data in EWRAM. The start code copies and
 * clears these sections.
 */
/**@{*/
#define IWRAM_CODE __attribute__((section(".iwram.text"), target("arm"), noinline))
#define EWRAM_CODE __attribute__((section(".ewram.text"), noinline))
#define IWRAM_DATA __attribute__((section(".iwram.data")))
#define EWRAM_DATA __attribute__((section(".ewram.data")))
#define EWRAM_BSS  __attribute__((section(".sbss")))
#define ARM_CODE   __attribute__((target("arm")))
#define THUMB_CODE __attribute__((target("thumb")))
#define GBA_ALIGN(n) __attribute__((aligned(n)))
#define GBA_PACKED __attribute__((packed))
#define GBA_INLINE static inline __attribute__((always_inline))
/**@}*/

#endif
