/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/debug.h: debug output to the log of the emulator.
 *
 * The SDK sends stdout and stderr (printf(), puts(), write() to
 * descriptors 1 and 2) to the debug log of mGBA. On a real GBA, and in
 * an emulator without the debug log, the output goes nowhere. Use
 * gba/console.h to show text on the screen.
 */
#ifndef GBA_DEBUG_H
#define GBA_DEBUG_H

#include <gba/base.h>

/** @name mGBA debug registers. */
/**@{*/
#define REG_MGBA_DEBUG_ENABLE REG16(0xFFF780) /**< write 0xC0DE; reads 0x1DEA when on */
#define REG_MGBA_DEBUG_FLAGS  REG16(0xFFF700) /**< write level | 0x100 to send */
#define MGBA_DEBUG_STRING     ((char *)(MEM_IO + 0xFFF600)) /**< 256-byte message buffer */
/**@}*/

/** The log levels of mGBA. */
enum MgbaLogLevel {
  MGBA_LOG_FATAL = 0, /**< mGBA stops the program after this message */
  MGBA_LOG_ERROR = 1,
  MGBA_LOG_WARN = 2,
  MGBA_LOG_INFO = 3,
  MGBA_LOG_DEBUG = 4
};

GBA_EXTERN_C_BEGIN

/** Turn on the debug log and give true if the emulator has one. The
 * output functions call it for you. */
bool mgba_open(void);

/** Send one message of up to 255 bytes at @p level. */
void mgba_log(enum MgbaLogLevel level, const char *msg);

/** Format a message like printf() and send it at @p level. */
void mgba_printf(enum MgbaLogLevel level, const char *fmt, ...)
    __attribute__((format(printf, 2, 3)));

GBA_EXTERN_C_END

#endif
