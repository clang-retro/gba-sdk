/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Benchmark of the SDK memcpy and memset against the byte loop of
 * picolibc (the same C code, built here), a word loop in Thumb, the BIOS
 * (CpuFastSet) and DMA. It prints the CPU cycles of each method for
 * 4 KiB in IWRAM and in EWRAM. It is not a pass/fail test: it always
 * returns 0. Run it in mGBA, which counts cycles like the hardware.
 */
#include <gba.h>
#include <stdio.h>
#include <string.h>

#define N 4096

static u32 iw_src[N / 4 + 1], iw_dst[N / 4 + 1];
static u32 ew_src[N / 4 + 1] EWRAM_BSS, ew_dst[N / 4 + 1] EWRAM_BSS;

/** The memcpy of picolibc for small code size: one byte for each step. */
__attribute__((noinline, no_builtin)) static void *byte_copy(void *d, const void *s, size_t n)
{
  u8 *dp = d;
  const u8 *sp = s;
  while (n--)
    *dp++ = *sp++;
  return d;
}

/** A Thumb loop that copies words: the code of a simple C memcpy. */
__attribute__((noinline)) static void word_copy(u32 *d, const u32 *s, size_t n)
{
  for (n /= 4; n; n--)
    *d++ = *s++;
}

typedef void (*CopyFn)(void *, const void *, size_t);

/** Call memcpy (through a pointer, so the compiler keeps the call). */
static void sdk_memcpy(void *d, const void *s, size_t n) { memcpy(d, s, n); }
/** Call the byte loop. */
static void pico_memcpy(void *d, const void *s, size_t n) { byte_copy(d, s, n); }
/** Call the word loop. */
static void thumb_words(void *d, const void *s, size_t n) { word_copy(d, s, n); }
/** Copy with the BIOS CpuFastSet. */
static void bios_fast(void *d, const void *s, size_t n) { CpuFastSet(s, d, n / 4); }
/** Copy with DMA channel 3. */
static void dma_copy(void *d, const void *s, size_t n) { dma3_cpy32(d, s, n / 4); }

/** Give the cycles of one call of @p fn. */
static u32 time_copy(CopyFn fn, void *d, const void *s, size_t n)
{
  u16 ime = irq_lock();
  profile_start();
  fn(d, s, n);
  u32 t = profile_stop();
  irq_unlock(ime);
  return t;
}

/** Print one row of the table: cycles in IWRAM and EWRAM, with the
 * destination @p doff and the source @p soff bytes past a word. */
static void row(const char *name, CopyFn fn, int doff, int soff)
{
  u32 a = time_copy(fn, (u8 *)iw_dst + doff, (const u8 *)iw_src + soff, N);
  u32 b = time_copy(fn, (u8 *)ew_dst + doff, (const u8 *)ew_src + soff, N);
  printf("%-24s %8lu %8lu\n", name, (unsigned long)a, (unsigned long)b);
}

/** Print the tables. */
int main(void)
{
  printf("copy 4 KiB (cycles)          IWRAM    EWRAM\n");
  row("SDK memcpy, aligned", sdk_memcpy, 0, 0);
  row("SDK memcpy, both +1", sdk_memcpy, 1, 1);
  row("SDK memcpy, dst +2", sdk_memcpy, 2, 0);
  row("SDK memcpy, dst +1", sdk_memcpy, 1, 0);
  row("picolibc byte loop", pico_memcpy, 0, 0);
  row("Thumb word loop", thumb_words, 0, 0);
  row("BIOS CpuFastSet", bios_fast, 0, 0);
  row("DMA3 32-bit", dma_copy, 0, 0);

  u16 ime = irq_lock();
  profile_start();
  memset(iw_dst, 0x55, N);
  u32 t1 = profile_stop();
  profile_start();
  for (volatile u8 *p = (u8 *)iw_dst; p < (u8 *)iw_dst + N; p++)
    *p = 0x55;
  u32 t2 = profile_stop();
  irq_unlock(ime);
  printf("memset 4 KiB IWRAM: SDK %lu, byte loop %lu\n", (unsigned long)t1, (unsigned long)t2);
  puts("bench done");
  return 0;
}
