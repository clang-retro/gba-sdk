/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Bitmap graphics in mode 3: a color gradient, three rectangles and a
 * sprite-free bouncing square. Press A to stop. The test runs it for a
 * fixed number of frames and checks pixels of the screenshot.
 */
#include <gba.h>
#include <stdio.h>

/** Draw the gradient and the rectangles, then move a square until A. */
int main(void)
{
  REG_DISPCNT = DCNT_MODE3 | DCNT_BG2;
  for (int y = 0; y < SCREEN_HEIGHT; y++)
    for (int x = 0; x < SCREEN_WIDTH; x++)
      m3_plot(x, y, RGB15(x * 31 / (SCREEN_WIDTH - 1), y * 31 / (SCREEN_HEIGHT - 1), 12));
  m3_rect(20, 20, 40, 30, CLR_RED);
  m3_rect(100, 60, 40, 30, CLR_GREEN);
  m3_rect(180, 100, 40, 30, CLR_BLUE);

  int x = 10, dx = 2;
  for (;;) {
    vid_vsync();
    key_poll();
    if (key_hit(KEY_A))
      break;
    m3_rect(x, 140, 8, 8, RGB15(0, 0, 0));
    x += dx;
    if (x <= 0 || x >= SCREEN_WIDTH - 8)
      dx = -dx;
    m3_rect(x, 140, 8, 8, CLR_WHITE);
  }
  puts("mode3: A pressed");
  return 0;
}
