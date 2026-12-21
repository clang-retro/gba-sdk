/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * A program for devkitPro libgba (cfg/gba-libgba.cfg): the libgba
 * interrupts, console, keys and BIOS calls. Press A to stop.
 */
#include <gba.h>
#include <stdio.h>
#include <stdlib.h>

static volatile int frames;

/** The VBLANK interrupt handler: count the frames. */
static void on_vblank(void)
{
  frames++;
}

/** Show some text with the libgba console, then wait for A. */
int main(void)
{
  irqInit();
  irqSet(IRQ_VBLANK, on_vblank);
  irqEnable(IRQ_VBLANK);
  consoleDemoInit();

  iprintf("\x1b[2;1Hlibgba with clang\n");
  iprintf(" Div(100, 7) = %d\n", Div(100, 7));
  iprintf(" Sqrt(144) = %d\n", Sqrt(144));
  for (int i = 0; i < 10; i++)
    VBlankIntrWait();
  iprintf(" frames >= 10: %s\n", frames >= 10 ? "yes" : "no");
  iprintf(" Press A");
  fflush(stdout);
  for (;;) {
    VBlankIntrWait();
    scanKeys();
    if (keysDown() & KEY_A)
      break;
  }
  iprintf("\n A pressed\n");
  return 0;
}
