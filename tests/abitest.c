/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * ABI and run-time test of the GBA SDK: ARM and Thumb interworking,
 * the RAM sections of the start code, 64-bit and floating-point helper
 * functions, the heap, setjmp, constructors, the BIOS calls, interrupts,
 * DMA and the fast memcpy and memset. Each check prints a line; the
 * program prints "PASS" and returns 0, or "FAIL" and returns 1.
 */
#include <gba.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;

/** Print the result of one check and count the failures. */
static void check(const char *name, bool ok)
{
  printf("%-28s %s\n", name, ok ? "ok" : "WRONG");
  if (!ok)
    failures++;
}

/* Data in each RAM section. */
static int iwram_value IWRAM_DATA = 0x1234;
static int ewram_value EWRAM_DATA = 0x5678;
static int bss_value;
static int ewram_bss_value[4] EWRAM_BSS;
static int ctor_ran;

/** A constructor: the start code must call it before main(). */
__attribute__((constructor)) static void ctor(void)
{
  ctor_ran = 0x600D;
}

/** ARM code in IWRAM, called from Thumb code. */
IWRAM_CODE int arm_mul_add(int a, int b, int c)
{
  return a * b + c;
}

/** A Thumb function that ARM code calls through a pointer. */
__attribute__((noinline)) static int thumb_twice(int x)
{
  return 2 * x;
}

/** ARM code in IWRAM that calls Thumb code in ROM through a pointer. */
IWRAM_CODE int arm_call_thumb(int (*fn)(int), int x)
{
  return fn(x) + 1;
}

/** Thumb code in EWRAM. */
EWRAM_CODE int ewram_sub(int a, int b)
{
  return a - b;
}

/** A structure returned in memory. */
struct Big {
  int a, b, c, d;
};

/** Return a structure in memory. */
__attribute__((noinline)) static struct Big make_big(int x)
{
  struct Big r = {x, x + 1, x + 2, x + 3};
  return r;
}

/** Sum @p n int arguments. */
static int sum_ints(int n, ...)
{
  va_list ap;
  va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; i++)
    s += va_arg(ap, int);
  va_end(ap);
  return s;
}

/** Give a double and long long through varargs. */
static double mix_args(int n, ...)
{
  va_list ap;
  va_start(ap, n);
  double d = va_arg(ap, double);
  long long l = va_arg(ap, long long);
  va_end(ap);
  return d + (double)l + n;
}

static volatile int timer_ticks;

/** The timer 0 interrupt: count it. */
static void timer_isr(void)
{
  timer_ticks++;
}

/** Check memcpy and memset on all alignments and sizes 0 to 80 against
 * a byte loop. */
static bool check_mem(void)
{
  static u8 src[128], dst[128], ref[128];
  for (int i = 0; i < 128; i++)
    src[i] = (u8)(i * 7 + 3);
  for (int so = 0; so < 4; so++)
    for (int dof = 0; dof < 4; dof++)
      for (int n = 0; n <= 80; n++) {
        memset(dst, 0xAA, sizeof dst);
        memset(ref, 0xAA, sizeof ref);
        for (int i = 0; i < n; i++)
          ref[dof + i] = src[so + i];
        if (memcpy(dst + dof, src + so, n) != dst + dof)
          return false;
        if (memcmp(dst, ref, sizeof dst))
          return false;
        memset(ref + dof, 0x5C, n);
        memset(dst + dof, 0x5C, n);
        if (memcmp(dst, ref, sizeof dst))
          return false;
      }
  return true;
}

SAVE_TYPE_SRAM;

static jmp_buf jb;

/** Jump back to main() with longjmp. */
__attribute__((noinline)) static void jump_back(int v)
{
  longjmp(jb, v);
}

/** Run the checks. */
int main(void)
{
  check("constructor", ctor_ran == 0x600D);
  check("IWRAM data", iwram_value == 0x1234 && (uintptr_t)&iwram_value >> 24 == 3);
  check("EWRAM data", ewram_value == 0x5678 && (uintptr_t)&ewram_value >> 24 == 2);
  check("BSS zero", bss_value == 0 && ewram_bss_value[0] == 0 && ewram_bss_value[3] == 0);
  check("ARM code in IWRAM", arm_mul_add(6, 7, 3) == 45 &&
                                 ((uintptr_t)arm_mul_add >> 24) == 3 &&
                                 !((uintptr_t)arm_mul_add & 1));
  check("ARM calls Thumb", arm_call_thumb(thumb_twice, 20) == 41);
  check("Thumb code in EWRAM", ewram_sub(50, 8) == 42);
  struct Big b = make_big(10);
  check("struct return", b.a == 10 && b.d == 13);
  check("varargs", sum_ints(5, 1, 2, 3, 4, 5) == 15);
  check("varargs double and long long", mix_args(1, 2.5, 40LL) == 43.5);

  volatile long long x = 0x123456789LL, y = 1000;
  check("64-bit division", x / y == 4886718 && x % y == 345);
  volatile unsigned long long ux = 0xFFFFFFFFFFFFFFFFull;
  check("64-bit unsigned", ux / 3 == 0x5555555555555555ull);
  volatile double d = 2.0;
  volatile float f = 3.0f;
  char buf[64];
  double root = __builtin_sqrt(d), huge = d * 1e308;
  snprintf(buf, sizeof buf, "%.6f %.3f %g", root, (double)(f / 4), huge);
  check("soft float", !strcmp(buf, "1.414214 0.750 inf"));
  check("strtod", strtod("6.02214076e23", NULL) == 6.02214076e23);

  void *p = malloc(200 * 1024);
  check("malloc 200 KiB in EWRAM", p && (uintptr_t)p >> 24 == 2);
  free(p);
  char *s = strdup("clang-retro");
  check("strdup", s && !strcmp(s, "clang-retro"));
  free(s);

  int jv = setjmp(jb);
  if (jv == 0)
    jump_back(7);
  check("setjmp and longjmp", jv == 7);

  check("BIOS Div", Div(-100, 7) == -14 && DivMod(-100, 7) == -2);
  check("BIOS Sqrt", Sqrt(1000000) == 1000);

  irq_init();
  irq_set(II_TIMER0, timer_isr);
  REG_TM0D = 65536 - 1024;
  REG_TM0CNT = TM_ENABLE | TM_FREQ_1;
  irq_enable(IRQ_TIMER0);
  for (int i = 0; i < 4; i++)
    vid_vsync();
  irq_disable(IRQ_TIMER0);
  REG_TM0CNT = 0;
  check("timer interrupts", timer_ticks > 100);

  static u32 dsrc[64], ddst[64];
  for (int i = 0; i < 64; i++)
    dsrc[i] = i * 0x01010101u;
  dma3_cpy32(ddst, dsrc, 64);
  check("DMA copy", !memcmp(ddst, dsrc, sizeof ddst));
  dma3_fill32(ddst, 0xCAFEF00D, 64);
  check("DMA fill", ddst[0] == 0xCAFEF00D && ddst[63] == 0xCAFEF00D);
  check("memcpy and memset", check_mem());
  static const char save_text[] = "saved by clang";
  char save_back[sizeof save_text];
  sram_write(16, save_text, sizeof save_text);
  sram_read(save_back, 16, sizeof save_back);
  check("SRAM", !memcmp(save_back, save_text, sizeof save_text));

  puts(failures ? "FAIL" : "PASS");
  return failures ? 1 : 0;
}
