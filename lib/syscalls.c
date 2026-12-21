/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * The system calls that picolibc needs on the GBA. There is no file
 * system: descriptors 1 and 2 go to the screen console (when it is on)
 * and to the debug log of mGBA, one log message for each line.
 * Descriptor 0 has no input.
 */
#include <gba/base.h>
#include <gba/bios.h>
#include <gba/console.h>
#include <gba/debug.h>
#include <gba/irq.h>
#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

/** A line of output that is not yet sent to the debug log. */
struct LogLine {
  char text[256];
  int len;
};

static struct LogLine log_lines[2] EWRAM_BSS;
/** 0: not tested, 1: the log is there, -1: no log. */
static signed char log_state;

/** Send the text of @p line to the debug log at @p level. */
static void log_flush(struct LogLine *line, enum MgbaLogLevel level)
{
  line->text[line->len] = 0;
  mgba_log(level, line->text);
  line->len = 0;
}

/** Send @p len bytes of @p buf to the debug log, a message each line. */
static void log_write(int fd, const char *buf, size_t len)
{
  if (log_state == 0)
    log_state = mgba_open() ? 1 : -1;
  if (log_state < 0)
    return;
  struct LogLine *line = &log_lines[fd - 1];
  enum MgbaLogLevel level = fd == 2 ? MGBA_LOG_ERROR : MGBA_LOG_INFO;
  for (size_t i = 0; i < len; i++) {
    if (buf[i] == '\n') {
      log_flush(line, level);
      continue;
    }
    line->text[line->len++] = buf[i];
    if (line->len == 255)
      log_flush(line, level);
  }
}

/** A console of another library (the devkitPro libgba console) that
 * takes stdout and stderr in place of the SDK console, or NULL. */
ssize_t (*__gba_stdout_hook)(const char *buf, size_t len);

/** Write to the console and the debug log. */
ssize_t write(int fd, const void *buf, size_t len)
{
  if (fd != 1 && fd != 2) {
    errno = EBADF;
    return -1;
  }
  if (__gba_stdout_hook)
    __gba_stdout_hook(buf, len);
  else if (console_active())
    console_write(buf, len);
  log_write(fd, buf, len);
  return (ssize_t)len;
}

/** There is no input: give end of file. */
ssize_t read(int fd, void *buf, size_t len)
{
  (void)buf;
  (void)len;
  if (fd != 0) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

/** The console cannot seek. */
off_t lseek(int fd, off_t off, int whence)
{
  (void)fd;
  (void)off;
  (void)whence;
  errno = ESPIPE;
  return -1;
}

/** The three standard descriptors cannot close. */
int close(int fd)
{
  (void)fd;
  errno = EBADF;
  return -1;
}

/** The standard descriptors are character devices. */
int fstat(int fd, struct stat *st)
{
  if (fd < 0 || fd > 2) {
    errno = EBADF;
    return -1;
  }
  st->st_mode = S_IFCHR;
  return 0;
}

/** The standard descriptors are terminals. */
int isatty(int fd)
{
  return fd >= 0 && fd <= 2;
}

/** Send the rest of the output, write the exit marker that the test
 * runner looks for, then halt the CPU for ever. */
void _exit(int code)
{
  if (log_state == 0)
    log_state = mgba_open() ? 1 : -1;
  if (log_state > 0) {
    if (log_lines[0].len)
      log_flush(&log_lines[0], MGBA_LOG_INFO);
    if (log_lines[1].len)
      log_flush(&log_lines[1], MGBA_LOG_ERROR);
    mgba_printf(MGBA_LOG_INFO, "[gba-exit %d]", code);
  }
  REG_IME = 0;
  REG_IE = 0;
  for (;;)
    Halt();
}
