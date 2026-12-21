/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * The mGBA debug log of gba/debug.h.
 */
#include <gba/debug.h>
#include <stdarg.h>
#include <stdio.h>

/** Turn on the debug log and give true if the emulator has one. */
bool mgba_open(void)
{
  REG_MGBA_DEBUG_ENABLE = 0xC0DE;
  return REG_MGBA_DEBUG_ENABLE == 0x1DEA;
}

/** Copy up to 255 bytes of @p msg to the buffer and send them. */
void mgba_log(enum MgbaLogLevel level, const char *msg)
{
  volatile char *buf = MGBA_DEBUG_STRING;
  int i = 0;
  while (i < 255 && msg[i]) {
    buf[i] = msg[i];
    i++;
  }
  buf[i] = 0;
  REG_MGBA_DEBUG_FLAGS = (u16)level | 0x100;
}

/** Format a message and send it. */
void mgba_printf(enum MgbaLogLevel level, const char *fmt, ...)
{
  char msg[256];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(msg, sizeof msg, fmt, ap);
  va_end(ap);
  mgba_log(level, msg);
}
