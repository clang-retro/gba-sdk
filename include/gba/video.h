/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/video.h: the display registers, the backgrounds, the objects
 * (sprites), the palettes and the colors.
 */
#ifndef GBA_VIDEO_H
#define GBA_VIDEO_H

#include <gba/base.h>

/** @name Screen size in pixels. */
/**@{*/
#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 160
/**@}*/

/** @name Display registers. */
/**@{*/
#define REG_DISPCNT   REG16(0x000) /**< display control */
#define REG_GREENSWAP REG16(0x002) /**< green swap (not documented) */
#define REG_DISPSTAT  REG16(0x004) /**< display status and interrupt control */
#define REG_VCOUNT    REG16(0x006) /**< current scanline, 0 to 227 */
#define REG_BG0CNT    REG16(0x008)
#define REG_BG1CNT    REG16(0x00A)
#define REG_BG2CNT    REG16(0x00C)
#define REG_BG3CNT    REG16(0x00E)
#define REG_BGCNT(n)  REG16(0x008 + 2 * (n)) /**< control of background n */
#define REG_BG0HOFS   REG16(0x010)
#define REG_BG0VOFS   REG16(0x012)
#define REG_BG1HOFS   REG16(0x014)
#define REG_BG1VOFS   REG16(0x016)
#define REG_BG2HOFS   REG16(0x018)
#define REG_BG2VOFS   REG16(0x01A)
#define REG_BG3HOFS   REG16(0x01C)
#define REG_BG3VOFS   REG16(0x01E)
#define REG_BGHOFS(n) REG16(0x010 + 4 * (n)) /**< X scroll of background n (write only) */
#define REG_BGVOFS(n) REG16(0x012 + 4 * (n)) /**< Y scroll of background n (write only) */
#define REG_BG2PA     REG16(0x020) /**< affine matrix, 8.8 fixed point */
#define REG_BG2PB     REG16(0x022)
#define REG_BG2PC     REG16(0x024)
#define REG_BG2PD     REG16(0x026)
#define REG_BG2X      REG32(0x028) /**< reference point, 20.8 fixed point */
#define REG_BG2Y      REG32(0x02C)
#define REG_BG3PA     REG16(0x030)
#define REG_BG3PB     REG16(0x032)
#define REG_BG3PC     REG16(0x034)
#define REG_BG3PD     REG16(0x036)
#define REG_BG3X      REG32(0x038)
#define REG_BG3Y      REG32(0x03C)
#define REG_WIN0H     REG16(0x040) /**< window 0: left << 8 | right */
#define REG_WIN1H     REG16(0x042)
#define REG_WIN0V     REG16(0x044) /**< window 0: top << 8 | bottom */
#define REG_WIN1V     REG16(0x046)
#define REG_WININ     REG16(0x048)
#define REG_WINOUT    REG16(0x04A)
#define REG_MOSAIC    REG16(0x04C)
#define REG_BLDCNT    REG16(0x050) /**< color special effects */
#define REG_BLDALPHA  REG16(0x052) /**< alpha blend weights, 0 to 16 */
#define REG_BLDY      REG16(0x054) /**< brightness weight, 0 to 16 */
/**@}*/

/** @name REG_DISPCNT bits. */
/**@{*/
#define DCNT_MODE(n)  (n)      /**< video mode 0 to 5 */
#define DCNT_MODE0    0        /**< four tiled backgrounds */
#define DCNT_MODE1    1        /**< BG0, BG1 tiled; BG2 affine */
#define DCNT_MODE2    2        /**< BG2, BG3 affine */
#define DCNT_MODE3    3        /**< 240x160 bitmap, 15-bit color */
#define DCNT_MODE4    4        /**< 240x160 bitmap, 8-bit palette, two pages */
#define DCNT_MODE5    5        /**< 160x128 bitmap, 15-bit color, two pages */
#define DCNT_GB       BIT(3)   /**< Game Boy Color mode (read only) */
#define DCNT_PAGE     BIT(4)   /**< show the second page in modes 4 and 5 */
#define DCNT_OAM_HBL  BIT(5)   /**< permit OAM access in horizontal blank */
#define DCNT_OBJ_1D   BIT(6)   /**< one-dimensional object tile mapping */
#define DCNT_BLANK    BIT(7)   /**< forced blank */
#define DCNT_BG0      BIT(8)
#define DCNT_BG1      BIT(9)
#define DCNT_BG2      BIT(10)
#define DCNT_BG3      BIT(11)
#define DCNT_BG(n)    BIT(8 + (n))
#define DCNT_OBJ      BIT(12)
#define DCNT_WIN0     BIT(13)
#define DCNT_WIN1     BIT(14)
#define DCNT_WINOBJ   BIT(15)
/**@}*/

/** @name REG_DISPSTAT bits. */
/**@{*/
#define DSTAT_IN_VBL   BIT(0) /**< in vertical blank (read only) */
#define DSTAT_IN_HBL   BIT(1) /**< in horizontal blank (read only) */
#define DSTAT_IN_VCT   BIT(2) /**< VCOUNT matches the trigger (read only) */
#define DSTAT_VBL_IRQ  BIT(3) /**< request an interrupt at vertical blank */
#define DSTAT_HBL_IRQ  BIT(4) /**< request an interrupt at horizontal blank */
#define DSTAT_VCT_IRQ  BIT(5) /**< request an interrupt at the VCOUNT trigger */
#define DSTAT_VCT(n)   ((n) << 8) /**< the VCOUNT trigger line */
/**@}*/

/** @name REG_BGxCNT bits. */
/**@{*/
#define BG_PRIO(n)    (n)          /**< priority 0 (top) to 3 */
#define BG_CBB(n)     ((n) << 2)   /**< tile (character) base block, 16 KiB each */
#define BG_MOSAIC     BIT(6)
#define BG_4BPP       0            /**< 16 palettes of 16 colors */
#define BG_8BPP       BIT(7)       /**< one palette of 256 colors */
#define BG_SBB(n)     ((n) << 8)   /**< screen (map) base block, 2 KiB each */
#define BG_WRAP       BIT(13)      /**< wrap an affine background */
#define BG_REG_32x32  (0 << 14)    /**< 256x256 pixels */
#define BG_REG_64x32  (1 << 14)    /**< 512x256 pixels */
#define BG_REG_32x64  (2 << 14)    /**< 256x512 pixels */
#define BG_REG_64x64  (3 << 14)    /**< 512x512 pixels */
#define BG_AFF_16x16  (0 << 14)    /**< 128x128 pixels */
#define BG_AFF_32x32  (1 << 14)    /**< 256x256 pixels */
#define BG_AFF_64x64  (2 << 14)    /**< 512x512 pixels */
#define BG_AFF_128x128 (3 << 14)   /**< 1024x1024 pixels */
/**@}*/

/** @name Screen entries (tile map entries of a regular background). */
/**@{*/
#define SE_TILE(n)   ((n) & 0x3FF)
#define SE_HFLIP     BIT(10)
#define SE_VFLIP     BIT(11)
#define SE_PALBANK(n) ((n) << 12)
/**@}*/

/** @name REG_BLDCNT bits. */
/**@{*/
#define BLD_TOP(m)    (m)           /**< first target layers (BLD_BG0... bits) */
#define BLD_BOT(m)    ((m) << 8)    /**< second target layers */
#define BLD_BG0       BIT(0)
#define BLD_BG1       BIT(1)
#define BLD_BG2       BIT(2)
#define BLD_BG3       BIT(3)
#define BLD_OBJ       BIT(4)
#define BLD_BACKDROP  BIT(5)
#define BLD_OFF       (0 << 6)
#define BLD_ALPHA     (1 << 6)
#define BLD_WHITE     (2 << 6)
#define BLD_BLACK     (3 << 6)
/**@}*/

/** A 15-bit BGR color. */
typedef u16 COLOR;

/** Make a color from red, green and blue values of 0 to 31. */
#define RGB15(r, g, b) ((COLOR)((r) | ((g) << 5) | ((b) << 10)))
/** Make a color from red, green and blue values of 0 to 255. */
#define RGB8(r, g, b) RGB15((r) >> 3, (g) >> 3, (b) >> 3)

#define CLR_BLACK   RGB15(0, 0, 0)
#define CLR_RED     RGB15(31, 0, 0)
#define CLR_GREEN   RGB15(0, 31, 0)
#define CLR_BLUE    RGB15(0, 0, 31)
#define CLR_YELLOW  RGB15(31, 31, 0)
#define CLR_CYAN    RGB15(0, 31, 31)
#define CLR_MAGENTA RGB15(31, 0, 31)
#define CLR_WHITE   RGB15(31, 31, 31)

/** @name Palette, video and object memory. */
/**@{*/
#define pal_bg_mem   ((COLOR *)MEM_PAL)            /**< 256 background colors */
#define pal_obj_mem  ((COLOR *)(MEM_PAL + 0x200))  /**< 256 object colors */
#define pal_bg_bank(n)  (pal_bg_mem + 16 * (n))    /**< 16-color background palette n */
#define pal_obj_bank(n) (pal_obj_mem + 16 * (n))   /**< 16-color object palette n */
#define vid_mem      ((COLOR *)MEM_VRAM)           /**< the mode 3 frame buffer */
#define vid_page0    ((u16 *)MEM_VRAM)             /**< first page, modes 4 and 5 */
#define vid_page1    ((u16 *)(MEM_VRAM + 0xA000))  /**< second page, modes 4 and 5 */
/** Give the address of tile base block @p n (16 KiB each, 0 to 3). */
#define tile_mem(n)  ((u32 *)(MEM_VRAM + 0x4000 * (n)))
/** Give the address of the object tiles (in tile modes). */
#define tile_obj_mem ((u32 *)(MEM_VRAM + 0x10000))
/** Give the address of screen base block @p n (2 KiB each, 0 to 31). */
#define se_mem(n)    ((u16 *)(MEM_VRAM + 0x800 * (n)))
/**@}*/

/** One object (sprite) entry of OAM. */
typedef struct GBA_ALIGN(4) ObjAttr {
  u16 attr0; /**< Y, mode, shape */
  u16 attr1; /**< X, flip or affine index, size */
  u16 attr2; /**< tile, priority, palette */
  s16 fill;  /**< part of an affine matrix */
} ObjAttr;

/** One affine matrix of OAM (it shares the memory of four objects). */
typedef struct GBA_ALIGN(4) ObjAffine {
  u16 fill0[3];
  s16 pa;
  u16 fill1[3];
  s16 pb;
  u16 fill2[3];
  s16 pc;
  u16 fill3[3];
  s16 pd;
} ObjAffine;

#define oam_mem     ((ObjAttr *)MEM_OAM)   /**< the 128 objects */
#define obj_aff_mem ((ObjAffine *)MEM_OAM) /**< the 32 affine matrices */

/** @name Object attribute 0 bits. */
/**@{*/
#define ATTR0_Y(n)      ((n) & 0xFF)
#define ATTR0_REG       (0 << 8)
#define ATTR0_AFF       (1 << 8)
#define ATTR0_HIDE      (2 << 8)
#define ATTR0_AFF_DBL   (3 << 8)
#define ATTR0_BLEND     (1 << 10)
#define ATTR0_WINDOW    (2 << 10)
#define ATTR0_MOSAIC    BIT(12)
#define ATTR0_4BPP      0
#define ATTR0_8BPP      BIT(13)
#define ATTR0_SQUARE    (0 << 14)
#define ATTR0_WIDE      (1 << 14)
#define ATTR0_TALL      (2 << 14)
/**@}*/

/** @name Object attribute 1 bits. */
/**@{*/
#define ATTR1_X(n)      ((n) & 0x1FF)
#define ATTR1_AFF_ID(n) (((n) & 31) << 9)
#define ATTR1_HFLIP     BIT(12)
#define ATTR1_VFLIP     BIT(13)
#define ATTR1_SIZE(n)   ((n) << 14) /**< with the shape: 8 to 64 pixels */
/**@}*/

/** @name Object attribute 2 bits. */
/**@{*/
#define ATTR2_ID(n)      ((n) & 0x3FF)
#define ATTR2_PRIO(n)    ((n) << 10)
#define ATTR2_PALBANK(n) ((n) << 12)
/**@}*/

GBA_EXTERN_C_BEGIN

/** Wait for the start of the next vertical blank. Interrupts must be
 * on for the VBLANK interrupt (irq_init() does that). */
void vid_vsync(void);

/** Busy-wait for the start of the next vertical blank. This needs no
 * interrupts. */
GBA_INLINE void vid_vsync_poll(void)
{
  while (REG_VCOUNT >= SCREEN_HEIGHT)
    ;
  while (REG_VCOUNT < SCREEN_HEIGHT)
    ;
}

/** Set pixel (@p x, @p y) of the mode 3 frame buffer to @p clr. */
GBA_INLINE void m3_plot(int x, int y, COLOR clr)
{
  vid_mem[y * SCREEN_WIDTH + x] = clr;
}

/** Fill a rectangle of the mode 3 frame buffer: left @p x, top @p y,
 * @p w by @p h pixels. */
void m3_rect(int x, int y, int w, int h, COLOR clr);

/** Hide all 128 objects. */
void oam_init(void);

GBA_EXTERN_C_END

#endif
