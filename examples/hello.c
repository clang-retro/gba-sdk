/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Hello world on the GBA screen and in the debug log of mGBA.
 */
#include <gba.h>
#include <stdio.h>

/** Show a greeting on the text console, then wait for frames. */
int main(void)
{
  console_init(0, 0, 31, CLR_WHITE, RGB15(0, 0, 12));
  printf("Hello from clang on the GBA!\n\n");
  printf("ARM7TDMI, %s code\n", __thumb__ ? "Thumb" : "ARM");
  printf("picolibc printf: %d %x %.3f\n", 42, 0xbeefu, 3.14159);
  for (int i = 0; i < 3; i++)
    vid_vsync();
  puts("hello done");
  return 0;
}
