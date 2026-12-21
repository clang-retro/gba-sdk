# Using the SDK

## Compile and link

`gba.cfg` gives clang all of the options for the GBA:

```sh
clang --config=gba.cfg -O2 -c game.c
clang --config=gba.cfg game.o -o game.elf
clang++ --config=gba.cfg -std=c++26 -O2 game.cpp -o game.elf
```

The configuration file sets these options:

| Option | Why |
| --- | --- |
| `--target=armv4t-none-eabi -mcpu=arm7tdmi` | The CPU of the GBA. |
| `-mthumb` | Thumb code. It is smaller and faster than ARM code in ROM, because the ROM bus has 16 bits. |
| `-mfloat-abi=soft` | There is no FPU. |
| `--sysroot=<CFGDIR>/../armv4t-gba` | The sysroot next to the `bin` directory. |
| `-D__GBA__` | Lets portable code find the GBA. |
| `-T gba.ld`, `-lgba` | The linker script and the SDK library (start code included). |
| `--gc-sections` | Removes the functions that the program does not use. |

Then make the ROM with `gbafix.py` ([Making a ROM](rom.md)).

## A first program

```c
#include <gba.h>
#include <stdio.h>

int main(void)
{
  console_init(0, 0, 31, CLR_WHITE, CLR_BLACK);
  printf("Hello, GBA!\n");
  for (;;)
    vid_vsync();
}
```

`console_init()` shows `stdout` on the screen. Without it, `stdout`
and `stderr` go only to the debug log of mGBA.

## ARM and Thumb code

The C library, libc++ and your code are Thumb code by default. Use
`IWRAM_CODE` for a function that must be fast: the function becomes ARM
code in IWRAM, which has a 32-bit bus and no wait states. Calls between
ARM and Thumb code work in the two directions: the linker adds the
ARMv4T interworking stubs. Refer to [Memory and sections](memory.md).

## The C library

picolibc has the usual C library: `printf`, `malloc`, `string.h`,
`math.h`, `setjmp`, and the others. `malloc()` uses the part of EWRAM
that the program does not use (about 256 KiB). There are no files:
`fopen()` fails. `read()` from `stdin` gives end of file.

`main()` gets `argc` 0 and `argv` NULL. When `main()` returns, `exit()`
runs the destructors, sends `[gba-exit N]` to the debug log and halts
the CPU.

## C++

`clang++` with the configuration file links libc++, libc++abi and
libunwind. C++26 works, with exceptions and RTTI. There are no threads,
no `std::filesystem`, no clocks and no `std::random_device`.
`examples/cxx26.cpp` shows what works.

## Interrupts

Call `irq_init()` one time. Then give a C function for an interrupt
with `irq_set()`, and turn it on with `irq_enable()`:

```c
static void on_vblank(void) { frame++; }

irq_init();
irq_set(II_VBLANK, on_vblank);
irq_enable(IRQ_VBLANK);
```

`vid_vsync()` waits for the next vertical blank with the BIOS
(`VBlankIntrWait`). It calls `irq_init()` and turns on the VBLANK
interrupt if necessary.
