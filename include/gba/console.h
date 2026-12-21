/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/console.h: a text console on a tiled background, 30 columns by
 * 20 rows of 8x8 cells. The font is the public domain X11 "5x8" font
 * (ISO 8859-1). After console_init(), stdout goes to the screen and to
 * the debug log of the emulator.
 */
#ifndef GBA_CONSOLE_H
#define GBA_CONSOLE_H

#include <gba/base.h>
#include <gba/video.h>

#define CONSOLE_COLS 30
#define CONSOLE_ROWS 20

GBA_EXTERN_C_BEGIN

/** Set up the console on background @p bg (0 to 3) in mode 0: the font
 * goes in tile base block @p cbb and the map in screen base block
 * @p sbb. The function sets REG_DISPCNT to mode 0 with only this
 * background on, and palette 15 to the colors @p fg and @p bg_color. */
void console_init(int bg, int cbb, int sbb, COLOR fg, COLOR bg_color);

/** Clear the console and move the cursor to the top left. */
void console_clear(void);

/** Move the cursor to column @p col and row @p row. */
void console_goto(int col, int row);

/** Write @p len bytes of @p s at the cursor. "\n" goes to the next row,
 * "\r" to column 0, "\f" clears the console. The text scrolls at the
 * bottom. */
void console_write(const char *s, size_t len);

/** Give true when console_init() was called. */
bool console_active(void);

GBA_EXTERN_C_END

#endif
