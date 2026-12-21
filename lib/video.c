/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Video helpers of gba/video.h, the key state of gba/input.h and the
 * cycle counter of gba/timer.h.
 */
#include <gba/video.h>
#include <gba/input.h>
#include <gba/timer.h>

u16 __key_curr, __key_prev;

/** Fill a rectangle of the mode 3 frame buffer. Two pixels at a time
 * where the row is aligned to 32 bits. */
void m3_rect(int x, int y, int w, int h, COLOR clr)
{
  u32 pair = clr | (u32)clr << 16;
  for (int row = 0; row < h; row++) {
    COLOR *p = &vid_mem[(y + row) * SCREEN_WIDTH + x];
    int n = w;
    if (((uintptr_t)p & 2) && n) {
      *p++ = clr;
      n--;
    }
    u32 *q = (u32 *)p;
    for (; n >= 2; n -= 2)
      *q++ = pair;
    if (n)
      *(COLOR *)q = clr;
  }
}

/** Hide all objects: set the "hide" mode in attribute 0 of each. */
void oam_init(void)
{
  for (int i = 0; i < 128; i++) {
    oam_mem[i].attr0 = ATTR0_HIDE;
    oam_mem[i].attr1 = 0;
    oam_mem[i].attr2 = 0;
  }
}

/** Start timers 2 and 3 as a 32-bit cycle counter. */
void profile_start(void)
{
  REG_TM2CNT = 0;
  REG_TM3CNT = 0;
  REG_TM2D = 0;
  REG_TM3D = 0;
  REG_TM3CNT = TM_ENABLE | TM_CASCADE;
  REG_TM2CNT = TM_ENABLE | TM_FREQ_1;
}

/** Stop the cycle counter and give its value. */
u32 profile_stop(void)
{
  REG_TM2CNT = 0;
  return REG_TM2D | (u32)REG_TM3D << 16;
}
