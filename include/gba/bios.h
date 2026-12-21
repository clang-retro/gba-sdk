/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/bios.h: the BIOS functions (software interrupts). The names and
 * the arguments follow the BIOS. The replacement BIOS of mGBA and the
 * open-source Cult-of-GBA BIOS have the same functions.
 */
#ifndef GBA_BIOS_H
#define GBA_BIOS_H

#include <gba/base.h>

GBA_EXTERN_C_BEGIN

/** @name RegisterRamReset() flags. */
/**@{*/
#define RESET_EWRAM   BIT(0)
#define RESET_IWRAM   BIT(1) /**< all but the last 0x200 bytes */
#define RESET_PALETTE BIT(2)
#define RESET_VRAM    BIT(3)
#define RESET_OAM     BIT(4)
#define RESET_SIO     BIT(5)
#define RESET_SOUND   BIT(6)
#define RESET_REG     BIT(7)
#define RESET_ALL     0xFFu
/**@}*/

/** @name CpuSet() and CpuFastSet() mode bits (the count is bits 0 to 20). */
/**@{*/
#define CS_CPY      0
#define CS_FILL     BIT(24)
#define CS_CPY16    0
#define CS_CPY32    BIT(26)
#define CS_FILL32   (BIT(24) | BIT(26))
/**@}*/

/** Source data of BgAffineSet(). */
typedef struct BgAffineSource {
  s32 tex_x, tex_y;  /**< texture point, 24.8 fixed point */
  s16 scr_x, scr_y;  /**< screen point */
  s16 sx, sy;        /**< scale, 8.8 fixed point */
  u16 alpha;         /**< angle, 0 to 0xFFFF for a full turn */
} BgAffineSource;

/** Result of BgAffineSet(): the values of REG_BGxPA to REG_BGxY. */
typedef struct BgAffineDest {
  s16 pa, pb, pc, pd;
  s32 x, y;
} BgAffineDest;

/** Source data of ObjAffineSet(). */
typedef struct ObjAffineSource {
  s16 sx, sy;   /**< scale, 8.8 fixed point */
  u16 alpha;    /**< angle, 0 to 0xFFFF for a full turn */
} ObjAffineSource;

/** Header of a BitUnPack() operation. */
typedef struct BitUnPackInfo {
  u16 src_len;    /**< source length in bytes */
  u8 src_bpp;     /**< source bits per unit: 1, 2, 4 or 8 */
  u8 dst_bpp;     /**< destination bits per unit: 1, 2, 4, 8, 16 or 32 */
  u32 dst_offset; /**< bits 0 to 30: value to add; bit 31: add to zero too */
} BitUnPackInfo;

/** Restart the program from ROM (or from EWRAM if 0x03007FFA is not 0). */
void SoftReset(void) __attribute__((noreturn));
/** Clear the memory areas and registers of @p flags (RESET_ bits). */
void RegisterRamReset(u32 flags);
/** Halt the CPU until the next interrupt. */
void Halt(void);
/** Stop the CPU and the display until a key, cartridge or serial
 * interrupt. */
void Stop(void);
/** Wait for an interrupt of @p flags. If @p discard is not 0, an
 * interrupt that was already flagged does not count. The SDK interrupt
 * handler updates REG_IFBIOS. */
void IntrWait(u32 discard, u32 flags);
/** Wait for the next vertical blank interrupt. */
void VBlankIntrWait(void);
/** Give @p num / @p den (rounded toward zero). */
s32 Div(s32 num, s32 den);
/** Give @p num % @p den. */
s32 DivMod(s32 num, s32 den);
/** Give the square root of @p num, rounded down. */
u16 Sqrt(u32 num);
/** Give the angle of (@p x, @p y), 0 to 0xFFFF for a full turn. The
 * values are 1.14 fixed point. */
u16 ArcTan2(s16 x, s16 y);
/** Copy or fill @p mode & 0x1FFFFF units of 16 or 32 bits (CS_ bits). */
void CpuSet(const void *src, void *dst, u32 mode);
/** Copy or fill 32-bit words in blocks of 8 (CS_ bits; CS_CPY32 is not
 * needed). The count must be a multiple of 8. */
void CpuFastSet(const void *src, void *dst, u32 mode);
/** Give the checksum of the BIOS (0xBAAE187F for the GBA BIOS). */
u32 BiosCheckSum(void);
/** Calculate @p count background affine matrices. */
void BgAffineSet(const BgAffineSource *src, BgAffineDest *dst, u32 count);
/** Calculate @p count object affine matrices. @p offset is the distance
 * in bytes between two results (2 for a packed array, 8 for OAM). */
void ObjAffineSet(const ObjAffineSource *src, void *dst, u32 count, u32 offset);
/** Expand data of a small bit depth to a larger one. */
void BitUnPack(const void *src, void *dst, const BitUnPackInfo *info);
/** Expand LZ77 data to work RAM (8-bit writes). */
void LZ77UnCompWram(const void *src, void *dst);
/** Expand LZ77 data to video RAM (16-bit writes). */
void LZ77UnCompVram(const void *src, void *dst);
/** Expand Huffman data (32-bit writes). */
void HuffUnComp(const void *src, void *dst);
/** Expand run-length data to work RAM (8-bit writes). */
void RLUnCompWram(const void *src, void *dst);
/** Expand run-length data to video RAM (16-bit writes). */
void RLUnCompVram(const void *src, void *dst);
/** Undo an 8-bit difference filter (8-bit writes). */
void Diff8bitUnFilterWram(const void *src, void *dst);
/** Undo an 8-bit difference filter (16-bit writes). */
void Diff8bitUnFilterVram(const void *src, void *dst);
/** Undo a 16-bit difference filter. */
void Diff16bitUnFilter(const void *src, void *dst);
/** Move the sound bias to 0x200 (@p level not 0) or to 0 (@p level 0). */
void SoundBias(u32 level);
/** Send a program to other GBAs with the link cable. */
int MultiBoot(void *param, u32 mode);

GBA_EXTERN_C_END

#endif
