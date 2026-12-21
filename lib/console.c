/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * The text console of gba/console.h: 4-bit tiles made from the 8x8
 * font, one screen entry for each cell of a 32x32 map.
 */
#include <gba/console.h>
#include <string.h>

extern const uint8_t __console_font[224][8];

/** The state of the console. */
static struct {
  u16 *map;    /**< the screen base block */
  int col, row;
  bool active;
} con;

/** Expand the 1-bit font to 4-bit tiles at @p tiles: color 1 for the
 * pixels of a glyph, color 0 (transparent) for the rest. */
static void console_load_font(u32 *tiles)
{
  for (int c = 0; c < 224; c++) {
    for (int y = 0; y < 8; y++) {
      u32 bits = __console_font[c][y], row = 0;
      for (int x = 0; x < 8; x++)
        if (bits & (1u << x))
          row |= 1u << (4 * x);
      *tiles++ = row;
    }
  }
}

/** Set up the console. */
void console_init(int bg, int cbb, int sbb, COLOR fg, COLOR bg_color)
{
  console_load_font(tile_mem(cbb));
  pal_bg_mem[0] = bg_color;
  pal_bg_bank(15)[1] = fg;
  con.map = se_mem(sbb);
  REG_BGCNT(bg) = BG_CBB(cbb) | BG_SBB(sbb) | BG_4BPP | BG_REG_32x32;
  REG_BGHOFS(bg) = 0;
  REG_BGVOFS(bg) = 0;
  REG_DISPCNT = DCNT_MODE0 | DCNT_BG(bg);
  con.active = true;
  console_clear();
}

/** Give true when the console is set up. */
bool console_active(void)
{
  return con.active;
}

/** Clear the map (tile 0 is the space) and home the cursor. */
void console_clear(void)
{
  u32 blank = SE_PALBANK(15) | (u32)SE_PALBANK(15) << 16;
  u32 *p = (u32 *)con.map;
  for (int i = 0; i < 32 * 32 / 2; i++)
    p[i] = blank;
  con.col = con.row = 0;
}

/** Move the cursor. */
void console_goto(int col, int row)
{
  con.col = col < 0 ? 0 : col >= CONSOLE_COLS ? CONSOLE_COLS - 1 : col;
  con.row = row < 0 ? 0 : row >= CONSOLE_ROWS ? CONSOLE_ROWS - 1 : row;
}

/** Go to the next row; scroll the map up one row at the bottom. */
static void console_newline(void)
{
  con.col = 0;
  if (++con.row < CONSOLE_ROWS)
    return;
  con.row = CONSOLE_ROWS - 1;
  memmove(con.map, con.map + 32, (CONSOLE_ROWS - 1) * 32 * 2);
  u16 *last = con.map + (CONSOLE_ROWS - 1) * 32;
  for (int i = 0; i < 32; i++)
    last[i] = SE_PALBANK(15);
}

/** Write text at the cursor. */
void console_write(const char *s, size_t len)
{
  if (!con.active)
    return;
  for (size_t i = 0; i < len; i++) {
    unsigned char c = (unsigned char)s[i];
    if (c == '\n') {
      console_newline();
    } else if (c == '\r') {
      con.col = 0;
    } else if (c == '\f') {
      console_clear();
    } else if (c == '\t') {
      do
        console_write(" ", 1);
      while (con.col & 3);
    } else {
      if (con.col >= CONSOLE_COLS)
        console_newline();
      u32 tile = c >= 0x20 ? c - 0x20 : '?' - 0x20;
      con.map[con.row * 32 + con.col++] = SE_TILE(tile) | SE_PALBANK(15);
    }
  }
}
